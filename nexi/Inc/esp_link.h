#ifndef ESP_LINK_H
#define ESP_LINK_H

#include <stdbool.h>
#include <stdint.h>

/* Preserve command IDs 0–4 from the original STM_UART LED demo. */
typedef enum {
    ESP_STOP = 0,
    ESP_FORWARD,
    ESP_REVERSE,
    ESP_LEFT,
    ESP_RIGHT,
    ESP_SPEED_LOW = 0x05,
    ESP_SPEED_HIGH = 0x06,
    ESP_MODE_MANUAL = 0x07,
    ESP_MODE_AUTO = 0x08,
    ESP_KEEPALIVE = 0x09
} esp_command_t;

typedef struct {
    esp_command_t command;
    uint32_t received_ms;
} esp_message_t;

void esp_link_init(void);
bool esp_link_take(esp_message_t *message);
void esp_link_reply(char status);

#endif
