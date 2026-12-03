/* NEXI smartphone-to-STM32 bridge. Fill in your Blynk and Wi-Fi settings. */
#define BLYNK_TEMPLATE_ID   "TMPL22DBNhHMR"
#define BLYNK_TEMPLATE_NAME "NEXI"
#define BLYNK_AUTH_TOKEN    "jSkqMOYh0ZBopV9ONoFAGucKgnPcK0ms"
#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32_SSL.h>

static const char WIFI_SSID[] = "HUAWEI Mate90 ProMax";
static const char WIFI_PASS[] = "11111111";
static constexpr uint32_t LINK_BAUD = 115200;
static constexpr uint32_t CLOUD_RETRY_MS = 3000;
static constexpr uint32_t DRIVE_REFRESH_MS = 100;

enum DriveCommand : uint8_t {
    STOP = 0, FORWARD, REVERSE, LEFT, RIGHT,
    SPEED_LOW = 0x05, SPEED_HIGH = 0x06,
    MODE_MANUAL = 0x07, MODE_AUTO = 0x08, KEEPALIVE = 0x09
};
static DriveCommand activeButton = STOP;
static uint32_t lastDriveFrameMs;

static void sendCommand(DriveCommand command)
{
    /* A5 5A command (command XOR FF). Match nexi/Src/esp_link.c. */
    const uint8_t frame[] = {0xA5, 0x5A, command, static_cast<uint8_t>(command ^ 0xFFU)};
    Serial1.write(frame, sizeof frame);
    if (command != KEEPALIVE) {
        Serial.printf("ESP,TX,cmd=%u\n", static_cast<unsigned>(command));
    }
}

static void stopMotion()
{
    activeButton = STOP;
    sendCommand(STOP);
}

static void directionButton(DriveCommand command, int value)
{
    if (value == 1 && activeButton != command) {
        activeButton = command;
        sendCommand(command);
        lastDriveFrameMs = millis();
    } else if (value == 0 && activeButton == command) {
        stopMotion();
    }
}

BLYNK_WRITE(V0) { directionButton(FORWARD, param.asInt()); }
BLYNK_WRITE(V1) { directionButton(REVERSE, param.asInt()); }
BLYNK_WRITE(V2) { directionButton(LEFT, param.asInt()); }
BLYNK_WRITE(V3) { directionButton(RIGHT, param.asInt()); }
BLYNK_WRITE(V4) { if (param.asInt() == 1) stopMotion(); }

BLYNK_WRITE(V5)
{
    const int value = param.asInt();
    if (value == 0) sendCommand(SPEED_LOW);
    else if (value == 1) sendCommand(SPEED_HIGH);
}

BLYNK_WRITE(V6)
{
    const int value = param.asInt();
    if (value != 0 && value != 1) return;

    /* A held key cannot carry over into a new mode. */
    activeButton = STOP;
    sendCommand(value == 0 ? MODE_MANUAL : MODE_AUTO);
}

BLYNK_CONNECTED()
{
    /* Do not sync stored direction values. A fresh press is required. */
    activeButton = STOP;
    Serial.println("ESP,BLYNK,online");
}

void setup()
{
    Serial.begin(115200); /* Feather USB serial monitor */
    /* Drop log output instead of blocking when no host is reading the USB
     * port. Blocking here delayed Blynk events and starved the keepalive,
     * so a held button stopped after the STM32's 500 ms timeout. */
    Serial.setTxTimeoutMs(0);
    Serial1.begin(LINK_BAUD, SERIAL_8N1, RX, TX); /* Feather header RX/TX */

    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    Blynk.config(BLYNK_AUTH_TOKEN);
}

void loop()
{
    static uint32_t lastConnectAttempt = 0;
    static bool wasOnline = false;

    if (WiFi.status() == WL_CONNECTED) {
        if (Blynk.connected()) {
            Blynk.run();
        } else if (millis() - lastConnectAttempt >= CLOUD_RETRY_MS) {
            Blynk.connect(2000);
            lastConnectAttempt = millis();
        }
    } else if (Blynk.connected()) {
        Blynk.disconnect();
    }

    const bool online = WiFi.status() == WL_CONNECTED && Blynk.connected();
    if (wasOnline && !online) {
        if (activeButton != STOP) stopMotion();
        Serial.println("ESP,BLYNK,offline");
    }
    wasOnline = online;

    while (Serial1.available()) {
        const int reply = Serial1.read();
        Serial.printf("ESP,STM32,status=%c\n", reply);
        if ((reply == 'B' || reply == 'T') && activeButton != STOP) {
            stopMotion();
        }
        if (reply == 'U' && online) {
            /* The STM32 rejected Auto and is still in Manual. */
            Blynk.virtualWrite(V6, 0);
        }
    }

    const uint32_t now = millis();
    if (online && activeButton != STOP && now - lastDriveFrameMs >= DRIVE_REFRESH_MS) {
        sendCommand(KEEPALIVE);
        lastDriveFrameMs = now;
    }
}
