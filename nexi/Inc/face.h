/**
 ******************************************************************************
 * @file           : face.h
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : LCD facial expressions and distance status strip
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#ifndef FACE_H
#define FACE_H

#include <stdbool.h>
#include <stdint.h>

/* Face area: top 160x96 of the LCD. Status strip: bottom 160x32. */
#define FACE_AREA_H   96
#define STATUS_Y      FACE_AREA_H

typedef enum {
    FACE_NORMAL = 0,
    FACE_HAPPY,     /* something interesting at 15-40 cm      */
    FACE_SURPRISED, /* obstacle closer than 15 cm             */
    FACE_SLEEPY,    /* ambient light is dark                  */
    FACE_DIZZY,     /* tilted more than 30 degrees            */
    FACE_COUNT
} face_t;

const char *face_name(face_t f);
void face_draw(face_t f);

/* Bottom strip: distance in mm (or out of range) + proximity bar. */
void status_draw_static(void);
void status_draw_distance(uint16_t mm, bool valid);

#endif
