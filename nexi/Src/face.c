/**
 ******************************************************************************
 * @file           : face.c
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : LCD facial expressions and distance status strip
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#include "face.h"
#include "LCD_GFX.h"
#include "ST7735.h"
#include "vl53l0x.h"
#include <stdio.h>

#define EYE_L_X 50
#define EYE_R_X 110
#define EYE_Y   40
#define MOUTH_X 80
#define MOUTH_Y 74

#define EYE_COLOR   CYAN
#define MOUTH_COLOR WHITE
#define BG          BLACK

static const char *const k_names[FACE_COUNT] = {"normal", "happy", "surprised", "sleepy", "dizzy"};

const char *face_name(face_t f)
{
    return (f < FACE_COUNT) ? k_names[f] : "?";
}

/* Thick line made of offset 1-px lines */
static void thick_line(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t t, uint16_t c)
{
    for (int16_t i = 0; i < t; i++) {
        LCD_drawLine(x0, (int16_t)(y0 + i), x1, (int16_t)(y1 + i), c);
    }
}

/* Parabolic arc, ends at (cx +/- w, cy), middle at cy - d:
 * d > 0 bulges up (^ eye), d < 0 bulges down (smile). */
static void arc(int16_t cx, int16_t cy, int16_t w, int16_t d, int16_t t, uint16_t c)
{
    for (int16_t x = -w; x <= w; x++) {
        int16_t y = (int16_t)(cy + (d * (x * x)) / (w * w) - d);
        LCD_fillRect((int16_t)(cx + x), y, 1, t, c);
    }
}

static void eyes_round(int16_t r, bool pupils)
{
    LCD_fillCircle(EYE_L_X, EYE_Y, r, EYE_COLOR);
    LCD_fillCircle(EYE_R_X, EYE_Y, r, EYE_COLOR);
    if (pupils) {
        LCD_fillCircle(EYE_L_X, EYE_Y, r / 3, BG);
        LCD_fillCircle(EYE_R_X, EYE_Y, r / 3, BG);
    }
}

static void eye_x(int16_t cx)
{
    thick_line(cx - 10, EYE_Y - 10, cx + 10, EYE_Y + 10, 3, ORANGE);
    thick_line(cx - 10, EYE_Y + 10, cx + 10, EYE_Y - 10, 3, ORANGE);
}

void face_draw(face_t f)
{
    LCD_fillRect(0, 0, 160, FACE_AREA_H, BG);

    switch (f) {
    case FACE_NORMAL:
        eyes_round(12, false);
        arc(MOUTH_X, MOUTH_Y, 16, -4, 3, MOUTH_COLOR); /* gentle smile */
        break;

    case FACE_HAPPY:
        /* ^ ^ eyes */
        arc(EYE_L_X, EYE_Y + 4, 13, 10, 4, EYE_COLOR);
        arc(EYE_R_X, EYE_Y + 4, 13, 10, 4, EYE_COLOR);
        /* Big open smile: filled half-disc */
        for (int16_t dy = 0; dy <= 14; dy++) {
            int16_t w = 0;
            while ((w + 1) * (w + 1) + dy * dy <= 14 * 14) {
                w++;
            }
            LCD_fillRect((int16_t)(MOUTH_X - w), (int16_t)(MOUTH_Y - 6 + dy), (int16_t)(2 * w + 1), 1,
                             PINK);
        }
        break;

    case FACE_SURPRISED:
        eyes_round(16, true);
        LCD_fillCircle(MOUTH_X, MOUTH_Y + 2, 9, MOUTH_COLOR);
        LCD_fillCircle(MOUTH_X, MOUTH_Y + 2, 5, BG);
        break;

    case FACE_SLEEPY:
        LCD_fillRect(EYE_L_X - 13, EYE_Y, 26, 4, EYE_COLOR);
        LCD_fillRect(EYE_R_X - 13, EYE_Y, 26, 4, EYE_COLOR);
        LCD_fillRect(MOUTH_X - 8, MOUTH_Y, 16, 3, MOUTH_COLOR);
        LCD_drawStringScaled(128, 6, "z", GRAY, BG, 1);
        LCD_drawStringScaled(136, 2, "Z", GRAY, BG, 2);
        break;

    case FACE_DIZZY:
        eye_x(EYE_L_X);
        eye_x(EYE_R_X);
        /* wavy mouth */
        for (int16_t x = -18; x <= 18; x++) {
            int16_t y = (int16_t)(MOUTH_Y + (((x + 18) / 6) % 2 ? 3 : -3));
            LCD_fillRect((int16_t)(MOUTH_X + x), y, 1, 3, MOUTH_COLOR);
        }
        break;

    default:
        break;
    }
}

/* --------------------------------------------------------------- status strip */

#define BAR_X 4
#define BAR_Y (STATUS_Y + 22)
#define BAR_W 152
#define BAR_H 7
#define BAR_FULL_MM 1000U

void status_draw_static(void)
{
    LCD_fillRect(0, STATUS_Y, 160, 128 - STATUS_Y, BG);
    LCD_fillRect(0, STATUS_Y, 160, 1, GRAY);
    LCD_fillRect(BAR_X - 1, BAR_Y - 1, BAR_W + 2, BAR_H + 2, GRAY);
}

void status_draw_distance(uint16_t mm, bool valid)
{
    char buf[16];
    bool far = valid && mm >= VL53L0X_OUT_OF_RANGE; /* nothing ahead */
    if (far) {
        snprintf(buf, sizeof buf, "   far    ");
    } else if (valid) {
        /* fixed width so old digits are always overwritten */
        snprintf(buf, sizeof buf, "%3u.%u cm ", mm / 10U, mm % 10U);
    } else {
        snprintf(buf, sizeof buf, "  -- cm   ");
    }
    LCD_drawStringScaled(4, STATUS_Y + 4, buf, WHITE, BG, 2);

    uint16_t c = GREEN;
    if (valid && mm < 150U) {
        c = RED;
    } else if (valid && mm < 400U) {
        c = YELLOW;
    }
    int16_t filled = 0;
    if (valid) {
        /* closer obstacle -> longer bar */
        uint32_t m = mm > BAR_FULL_MM ? BAR_FULL_MM : mm;
        filled = (int16_t)(((BAR_FULL_MM - m) * BAR_W) / BAR_FULL_MM);
    }
    LCD_fillRect(BAR_X, BAR_Y, filled, BAR_H, c);
    LCD_fillRect((int16_t)(BAR_X + filled), BAR_Y, (int16_t)(BAR_W - filled), BAR_H, BG);
}
