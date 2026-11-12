/**
 ******************************************************************************
 * @file           : LCD_GFX.h
 * @author         : ESE5190 Lab 4 (template created 9/20/2021, functions completed in Lab 4); STM32 port by NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : LCD graphics library (pixels, lines, circles, blocks, text)
 ******************************************************************************
 * @attention
 *
 * Original: ESE5190 Lab 4 lib/LCD_GFX.h.
 *
 ******************************************************************************
 */

/* NEXI: copied from ESE5190 Lab 4 (lib/LCD_GFX.h). Changes for the STM32 port:
 * <avr/io.h> -> <stdint.h>; ASCII_LUT.h is now included only in LCD_GFX.c, so the
 * font table is not copied into every file; and the NEXI additions at the end. */
#include <stdint.h>

#ifndef LCD_GFX_H_
#define LCD_GFX_H_

// colors
#define	BLACK     0x0000
#define WHITE     0xFFFF
#define	BLUE      0x001F
#define	RED       0xF800
#define	GREEN     0x07E0
#define CYAN      0x07FF
#define MAGENTA   0xF81F
#define YELLOW    0xFFE0
#define GRAY      0x7BEF	// NEXI: same value as Lab 4 main.c
#define ORANGE    0xFC60	// NEXI
#define PINK      0xFB96	// NEXI

uint16_t rgb565(uint8_t red, uint8_t green, uint8_t blue);
void LCD_drawPixel(uint8_t x, uint8_t y, uint16_t color);
void LCD_drawChar(uint8_t x, uint8_t y, uint16_t character, uint16_t fColor, uint16_t bColor);
void LCD_drawCircle(uint8_t x0, uint8_t y0, uint8_t radius,uint16_t color);
void LCD_drawLine(short x0,short y0,short x1,short y1,uint16_t c);
void LCD_drawBlock(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1,uint16_t color);
void LCD_setScreen(uint16_t color);
void LCD_drawString(uint8_t x, uint8_t y, char* str, uint16_t fg, uint16_t bg);

/* ---- NEXI additions ---- */
/* Rectangle by position + size, clipped to the screen (negative x/y allowed) */
void LCD_fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
void LCD_fillCircle(int16_t x0, int16_t y0, int16_t radius, uint16_t color);
/* Text scaled by an integer factor; each character cell is 6*scale x 8*scale */
void LCD_drawStringScaled(int16_t x, int16_t y, const char *str, uint16_t fg, uint16_t bg, uint8_t scale);

#endif /* LCD_GFX_H_ */