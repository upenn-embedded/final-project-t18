#ifndef ESP_LINK_H
#define ESP_LINK_H

#include <stdbool.h>
#include <stdint.h>

/* Values match the original STM_UART LED demo. */
typedef enum {
    ESP_STOP = 0,
    ESP_FORWARD,
    ESP_REVERSE,
    ESP_LEFT,
    ESP_RIGHT
} esp_command_t;

typedef struct {
    esp_command_t command;
    uint32_t received_ms;
} esp_message_t;

void esp_link_init(void);
bool esp_link_take(esp_message_t *message);
void esp_link_reply(char status);

#endif
