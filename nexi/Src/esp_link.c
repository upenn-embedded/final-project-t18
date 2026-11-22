/* USART6 between the STM32 and Feather. USART2 is the USB debug console. */
#include "esp_link.h"
#include "board.h"
#include "clock.h"
#include "gpio.h"

#define FRAME_START_1 0xA5U
#define FRAME_START_2 0x5AU
#define UART_ERRORS (USART_SR_ORE | USART_SR_FE | USART_SR_NE | USART_SR_PE)

typedef enum { START_1, START_2, COMMAND, CHECK } parser_state_t;
typedef enum { MOTION, SPEED, MODE, SLOT_COUNT } pending_slot_t;

static parser_state_t s_state;
static volatile esp_message_t s_message[SLOT_COUNT];
static volatile bool s_pending[SLOT_COUNT];

static void queue_command(esp_command_t command)
{
    pending_slot_t slot = MOTION;
    bool stop_pending = s_pending[MOTION] && s_message[MOTION].command == ESP_STOP;

    if (command == ESP_KEEPALIVE) {
        /* A refresh may never overwrite an unprocessed direction or STOP. */
        if (s_pending[MOTION] || s_pending[MODE]) return;
    } else if (command == ESP_MODE_MANUAL || command == ESP_MODE_AUTO) {
        /* Require a new direction after the foreground applies the mode. */
        s_pending[MOTION] = stop_pending;
        slot = MODE;
    } else if (command >= ESP_SPEED_LOW) {
        slot = SPEED;
    } else if (command != ESP_STOP && (stop_pending || s_pending[MODE])) {
        return;
    }

    s_message[slot].command = command;
    s_message[slot].received_ms = millis();
    s_pending[slot] = true;
}

static void receive_byte(uint8_t byte)
{
    static uint8_t command;

    switch (s_state) {
    case START_1:
        if (byte == FRAME_START_1) s_state = START_2;
        return;
    case START_2:
        if (byte == FRAME_START_2) s_state = COMMAND;
        else if (byte != FRAME_START_1) s_state = START_1;
        return;
    case COMMAND:
        if (byte <= ESP_KEEPALIVE) {
            command = byte;
            s_state = CHECK;
            return;
        }
        break;
    case CHECK:
        if ((byte ^ command) == 0xFFU) {
            queue_command((esp_command_t)command);
            s_state = START_1;
            return;
        }
        break;
    }
    s_state = (byte == FRAME_START_1) ? START_2 : START_1;
}

void esp_link_init(void)
{
    gpio_config(GPIOC, ESP_UART_TX_PIN, GPIO_MODE_AF, GPIO_PUSHPULL,
                GPIO_NOPULL, GPIO_SPEED_MED, 8);
    gpio_config(GPIOC, ESP_UART_RX_PIN, GPIO_MODE_AF, GPIO_PUSHPULL,
                GPIO_PULLUP, GPIO_SPEED_MED, 8);
    RCC->APB2ENR |= RCC_APB2ENR_USART6EN;
    (void)RCC->APB2ENR;

    USART6->CR1 = 0;
    USART6->CR2 = 0;
    USART6->CR3 = USART_CR3_EIE;
    USART6->BRR = (APB2_HZ + ESP_UART_BAUD / 2U) / ESP_UART_BAUD;
    (void)USART6->SR;
    (void)USART6->DR;

    NVIC_SetPriority(USART6_IRQn, 1);
    NVIC_EnableIRQ(USART6_IRQn);
    USART6->CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE | USART_CR1_RXNEIE;
}

void USART6_IRQHandler(void)
{
    uint32_t status = USART6->SR;
    if (status & (USART_SR_RXNE | UART_ERRORS)) {
        uint8_t byte = (uint8_t)USART6->DR; /* SR then DR clears RX errors. */
        if (status & UART_ERRORS) {
            s_state = START_1;
        } else {
            receive_byte(byte);
        }
    }
}

bool esp_link_take(esp_message_t *message)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    pending_slot_t slot = MOTION;
    if (!(s_pending[MOTION] && s_message[MOTION].command == ESP_STOP)) {
        if (s_pending[MODE]) {
            slot = MODE;
        } else if (s_pending[SPEED]) {
            slot = SPEED;
        }
    }
    bool pending = s_pending[slot];
    if (pending) {
        message->command = s_message[slot].command;
        message->received_ms = s_message[slot].received_ms;
        s_pending[slot] = false;
    }
    __set_PRIMASK(primask);
    return pending;
}

void esp_link_reply(char status)
{
    /* Diagnostic response is best effort and must not delay motor control. */
    if (USART6->SR & USART_SR_TXE) USART6->DR = (uint8_t)status;
}
