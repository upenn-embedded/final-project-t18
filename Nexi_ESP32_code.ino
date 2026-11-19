/*************************************************************
  Download latest Blynk library here:
    https://github.com/blynkkk/blynk-library/releases/latest

  Blynk is a platform with iOS and Android apps to control
  Arduino, Raspberry Pi and the likes over the Internet.
  You can easily build graphic interfaces for all your
  projects by simply dragging and dropping widgets.

    Downloads, docs, tutorials: http://www.blynk.cc
    Sketch generator:           http://examples.blynk.cc
    Blynk community:            http://community.blynk.cc
    Follow us:                  http://www.fb.com/blynkapp
                                http://twitter.com/blynk_app

  Blynk library is licensed under MIT license
  This example code is in public domain.

 *************************************************************

  You’ll need:
   - Blynk IoT app (download from App Store or Google Play)
   - ESP32 board
   - Decide how to connect to Blynk
     (USB, Ethernet, Wi-Fi, Bluetooth, ...)

  There is a bunch of great example sketches included to show you how to get
  started. Think of them as LEGO bricks  and combine them as you wish.
  For example, take the Ethernet Shield sketch and combine it with the
  Servo example, or choose a USB sketch and add a code from SendData
  example.
 *************************************************************/

/**
 * FILL OUT THE FOLLOWING BASED ON YOUR TEMPLATE INFORMATION
 * 1. BLYNK_TEMPLATE_ID 
 * 2. BLYNK_TEMPLATE_NAME 
 * 3. BLYNK_AUTH_TOKEN 
 * 4. MY_SSID 
 * 5. MY_PASSWORD 
 */

/* Comment this out to disable prints and save space */
#define BLYNK_PRINT Serial

#define BLYNK_TEMPLATE_ID "......"
#define BLYNK_TEMPLATE_NAME "...."
#define BLYNK_AUTH_TOKEN "......"

#define MY_SSID                     "......"
#define MY_PASSWORD                 "......"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

#define STM32_RX_PIN 38  // Connect to STM32 PA9 (TX)
#define STM32_TX_PIN 39  // Connect to STM32 PA10 (RX)

char auth[] = BLYNK_AUTH_TOKEN;

// V0: FORWARD
BLYNK_WRITE(V0) {
  if (param.asInt() == 1) {
    Serial1.write((uint8_t)1); // Command 1: Forward
    Serial.println("Move: FORWARD");
  } else {
    Serial1.write((uint8_t)0); // Command 0: Stop
    Serial.println("Move: STOP");
  }
}

// V1: BACKWARD
BLYNK_WRITE(V1) {
  if (param.asInt() == 1) {
    Serial1.write((uint8_t)2); // Command 2: Backward
    Serial.println("Move: BACKWARD");
  } else {
    Serial1.write((uint8_t)0); // Command 0: Stop
    Serial.println("Move: STOP");
  }
}

// V2: LEFT
BLYNK_WRITE(V2) {
  if (param.asInt() == 1) {
    Serial1.write((uint8_t)3); // Command 3: Left
    Serial.println("Move: LEFT");
  } else {
    Serial1.write((uint8_t)0); // Command 0: Stop
    Serial.println("Move: STOP");
  }
}

// V3: RIGHT
BLYNK_WRITE(V3) {
  if (param.asInt() == 1) {
    Serial1.write((uint8_t)4); // Command 4: Right
    Serial.println("Move: RIGHT");
  } else {
    Serial1.write((uint8_t)0); // Command 0: Stop
    Serial.println("Move: STOP");
  }
}


void setup() {
  // Debug console (USB)
  Serial.begin(115200);

  // Initialize Serial1 on safe GPIO pins at 115200 baud to match STM32
  Serial1.begin(115200, SERIAL_8N1, STM32_RX_PIN, STM32_TX_PIN);

  Blynk.begin(auth, MY_SSID, MY_PASSWORD);
}

void loop() {
  Blynk.run();
}
