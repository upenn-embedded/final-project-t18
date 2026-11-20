/* USART6 between the STM32 and Feather. USART2 is the USB debug console. */
#include "esp_link.h"
#include "board.h"
#include "clock.h"
#include "gpio.h"

#define FRAME_START_1 0xA5U
#define FRAME_START_2 0x5AU
#define UART_ERRORS (USART_SR_ORE | USART_SR_FE | USART_SR_NE | USART_SR_PE)

typedef enum { START_1, START_2, COMMAND, CHECK } parser_state_t;

static parser_state_t s_state;
static volatile esp_message_t s_message;
static volatile bool s_pending;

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
        if (byte <= ESP_RIGHT) {
            command = byte;
            s_state = CHECK;
            return;
        }
        break;
    case CHECK:
        if ((byte ^ command) == 0xFFU) {
            /* Keep the latest command, but let a pending STOP run first. */
            if (!s_pending || s_message.command != ESP_STOP || command == ESP_STOP) {
                s_message.command = (esp_command_t)command;
                s_message.received_ms = millis();
                s_pending = true;
            }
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
    bool pending = s_pending;
    if (pending) {
        message->command = s_message.command;
        message->received_ms = s_message.received_ms;
        s_pending = false;
    }
    __set_PRIMASK(primask);
    return pending;
}

void esp_link_reply(char status)
{
    /* Diagnostic response is best effort and must not delay motor control. */
    if (USART6->SR & USART_SR_TXE) USART6->DR = (uint8_t)status;
}
