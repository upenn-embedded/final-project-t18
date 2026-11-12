/**
 ******************************************************************************
 * @file           : LCD_GFX.c
 * @author         : ESE5190 Lab 4 (template created 9/20/2021, functions completed in Lab 4); STM32 port by NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : LCD graphics library (pixels, lines, circles, blocks, text)
 ******************************************************************************
 * @attention
 *
 * Original: ESE5190 Lab 4 lib/LCD_GFX.c.
 *
 ******************************************************************************
 */

/* NEXI: copied from ESE5190 Lab 4 (lib/LCD_GFX.c). The Lab 4 functions are
 * unchanged. The NEXI additions are at the end of the file. */
#include "LCD_GFX.h"
#include "ST7735.h"
#include "ASCII_LUT.h"

/******************************************************************************
* Local Functions
******************************************************************************/

static void LCD_drawPixelClipped(int16_t x, int16_t y, uint16_t color) // Draw only inside the screen.
{
    if (x >= 0 && x < LCD_WIDTH &&
        y >= 0 && y < LCD_HEIGHT)
    {
        LCD_drawPixel((uint8_t)x, (uint8_t)y, color);
    }
}

/******************************************************************************
* Global Functions
******************************************************************************/

/**************************************************************************//**
* @fn			uint16_t rgb565(uint8_t red, uint8_t green, uint8_t blue)
* @brief		Convert RGB888 value to RGB565 16-bit color data
* @note
*****************************************************************************/
uint16_t rgb565(uint8_t red, uint8_t green, uint8_t blue)
{
	return ((((31*(red+4))/255)<<11) | (((63*(green+2))/255)<<5) | ((31*(blue+4))/255));
}

/**************************************************************************//**
* @fn			void LCD_drawPixel(uint8_t x, uint8_t y, uint16_t color)
* @brief		Draw a single pixel of 16-bit rgb565 color to the x & y coordinate
* @note
*****************************************************************************/
void LCD_drawPixel(uint8_t x, uint8_t y, uint16_t color) {
	LCD_setAddr(x,y,x,y);
	SPI_ControllerTx_16bit(color);
}

/**************************************************************************//**
* @fn			void LCD_drawChar(uint8_t x, uint8_t y, uint16_t character, uint16_t fColor, uint16_t bColor)
* @brief		Draw a character starting at the point with foreground and background colors
* @note
*****************************************************************************/
void LCD_drawChar(uint8_t x, uint8_t y, uint16_t character, uint16_t fColor, uint16_t bColor){
	uint16_t row = character - 0x20;		//Determine row of ASCII table starting at space
	int i, j;
	if ((LCD_WIDTH-x>7)&&(LCD_HEIGHT-y>7)){
		for(i=0;i<5;i++){
			uint8_t pixels = ASCII[row][i]; //Go through the list of pixels
			for(j=0;j<8;j++){
				if (((pixels >> j) & 1) != 0){
					LCD_drawPixel(x+i,y+j,fColor);
				}
				else {
					LCD_drawPixel(x+i,y+j,bColor);
				}
			}
		}
	}
}


/******************************************************************************
* LAB 4 TO DO. COMPLETE THE FUNCTIONS BELOW.
* You are free to create and add any additional files, libraries, and/or
*  helper function. All code must be authentically yours.
******************************************************************************/

/**************************************************************************//**
* @fn			void LCD_drawCircle(uint8_t x0, uint8_t y0, uint8_t radius,uint16_t color)
* @brief		Draw a colored circle of set radius at coordinates
* @note
*****************************************************************************/
void LCD_drawCircle(uint8_t x0, uint8_t y0, uint8_t radius,uint16_t color)
{
	// Fill this out
    int16_t x = 0;
    int16_t y = radius;
    int16_t d = 1 - radius; // Start the midpoint circle algorithm.

    while (x <= y)
    {
        LCD_drawPixelClipped(x0 + x, y0 + y, color); // Draw the eight matching circle points.
        LCD_drawPixelClipped(x0 - x, y0 + y, color);
        LCD_drawPixelClipped(x0 + x, y0 - y, color);
        LCD_drawPixelClipped(x0 - x, y0 - y, color);

        LCD_drawPixelClipped(x0 + y, y0 + x, color);
        LCD_drawPixelClipped(x0 - y, y0 + x, color);
        LCD_drawPixelClipped(x0 + y, y0 - x, color);
        LCD_drawPixelClipped(x0 - y, y0 - x, color);

        if (d < 0)
        {
            d += 2 * x + 3;
        }
        else
        {
            d += 2 * (x - y) + 5;
            y--;
        }

        x++;
    }
}


/**************************************************************************//**
* @fn			void LCD_drawLine(short x0,short y0,short x1,short y1,uint16_t c)
* @brief		Draw a line from and to a point with a color
* @note
*****************************************************************************/
void LCD_drawLine(short x0,short y0,short x1,short y1,uint16_t c)
{
	// Fill this out

    int32_t dx = (x1 > x0) ? // Use Bresenham's line algorithm.
                 ((int32_t)x1 - x0) :
                 ((int32_t)x0 - x1);

    int32_t dy = -((y1 > y0) ?
                  ((int32_t)y1 - y0) :
                  ((int32_t)y0 - y1));

    int8_t sx = (x0 < x1) ? 1 : -1;
    int8_t sy = (y0 < y1) ? 1 : -1;

    int32_t err = dx + dy;

    while (1)
    {
        LCD_drawPixelClipped(x0, y0, c);

        if (x0 == x1 && y0 == y1)
        {
            break;
        }

        int32_t e2 = 2 * err;

        if (e2 >= dy)
        {
            err += dy;
            x0 += sx;
        }

        if (e2 <= dx)
        {
            err += dx;
            y0 += sy;
        }
    }
}



/**************************************************************************//**
* @fn			void LCD_drawBlock(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1,uint16_t color)
* @brief		Draw a colored block at coordinates
* @note
*****************************************************************************/
void LCD_drawBlock(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1,uint16_t color)
{
	// Fill this out
    uint8_t temp;

    if (x0 > x1)
    {
        temp = x0;
        x0 = x1;
        x1 = temp;
    }

    if (y0 > y1)
    {
        temp = y0;
        y0 = y1;
        y1 = temp;
    }

    if (x0 >= LCD_WIDTH || y0 >= LCD_HEIGHT)
    {
        return;
    }

    if (x1 >= LCD_WIDTH)
    {
        x1 = LCD_WIDTH - 1;
    }

    if (y1 >= LCD_HEIGHT)
    {
        y1 = LCD_HEIGHT - 1;
    }

    uint32_t width = (uint32_t)x1 - x0 + 1;
    uint32_t height = (uint32_t)y1 - y0 + 1;
    uint32_t pixels = width * height;

    LCD_setAddr(x0, y0, x1, y1);

    clear(LCD_PORT, LCD_TFT_CS); // CS LOW starts the pixel stream.

    while (pixels--)
    {
        SPI_ControllerTx_16bit_stream(color);
    }

    set(LCD_PORT, LCD_TFT_CS); // CS HIGH ends the pixel stream.
}

/**************************************************************************//**
* @fn			void LCD_setScreen(uint16_t color)
* @brief		Draw the entire screen to a color
* @note
*****************************************************************************/
void LCD_setScreen(uint16_t color) 
{
	// Fill this out
    LCD_drawBlock(0, 0, LCD_WIDTH - 1, LCD_HEIGHT - 1, color);
}

/**************************************************************************//**
* @fn			void LCD_drawString(uint8_t x, uint8_t y, char* str, uint16_t fg, uint16_t bg)
* @brief		Draw a string starting at the point with foreground and background colors
* @note
*****************************************************************************/
void LCD_drawString(uint8_t x, uint8_t y, char* str, uint16_t fg, uint16_t bg)
{
	// Fill this out
    if (str == 0)
    {
        return;
    }

    uint16_t posX = x;

    if ((uint16_t)y + 7 >= LCD_HEIGHT)
    {
        return;
    }

    while (*str != '\0')
    {
        if (posX + 7 >= LCD_WIDTH)
        {
            break;
        }

        uint8_t character = (uint8_t)*str;

        if (character < 0x20 || character > 0x7E)
        {
            character = '?';
        }

        LCD_drawChar(
            (uint8_t)posX,
            y,
            character,
            fg,
            bg
        );

        posX += 6;
        str++;
    }
}

/******************************************************************************
* NEXI additions (not part of Lab 4)
******************************************************************************/

/**************************************************************************//**
* @fn			void LCD_fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color)
* @brief		Filled rectangle by position and size, clipped to the screen
* @note			Wraps LCD_drawBlock so callers can pass negative or oversize values
*****************************************************************************/
void LCD_fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color)
{
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > LCD_WIDTH)  { w = LCD_WIDTH - x; }
    if (y + h > LCD_HEIGHT) { h = LCD_HEIGHT - y; }
    if (w <= 0 || h <= 0)
    {
        return;
    }
    LCD_drawBlock((uint8_t)x, (uint8_t)y, (uint8_t)(x + w - 1), (uint8_t)(y + h - 1), color);
}

/**************************************************************************//**
* @fn			void LCD_fillCircle(int16_t x0, int16_t y0, int16_t radius, uint16_t color)
* @brief		Filled circle drawn as one horizontal block per row
*****************************************************************************/
void LCD_fillCircle(int16_t x0, int16_t y0, int16_t radius, uint16_t color)
{
    for (int16_t dy = -radius; dy <= radius; dy++)
    {
        int16_t dx = 0;
        while ((dx + 1) * (dx + 1) + dy * dy <= radius * radius)
        {
            dx++;
        }
        LCD_fillRect(x0 - dx, y0 + dy, 2 * dx + 1, 1, color);
    }
}

/**************************************************************************//**
* @fn			void LCD_drawStringScaled(...)
* @brief		Same font as LCD_drawChar, scaled by an integer factor
* @note			Streams each character cell through one address window, so a
*				scaled character costs one LCD_setAddr instead of one per pixel
*****************************************************************************/
void LCD_drawStringScaled(int16_t x, int16_t y, const char *str, uint16_t fg, uint16_t bg, uint8_t scale)
{
    if (str == 0 || scale == 0)
    {
        return;
    }

    const int16_t cw = 6 * scale;
    const int16_t ch = 8 * scale;

    for (; *str != '\0'; str++, x += cw)
    {
        if (x < 0 || y < 0 || x + cw > LCD_WIDTH || y + ch > LCD_HEIGHT)
        {
            break;
        }

        uint8_t character = (uint8_t)*str;
        if (character < 0x20 || character > 0x7E)
        {
            character = '?';
        }
        const char *glyph = ASCII[character - 0x20];

        LCD_setAddr((uint8_t)x, (uint8_t)y, (uint8_t)(x + cw - 1), (uint8_t)(y + ch - 1));
        clear(LCD_PORT, LCD_TFT_CS);
        for (uint8_t row = 0; row < 8; row++)
        {
            for (uint8_t sy = 0; sy < scale; sy++)
            {
                for (uint8_t col = 0; col < 6; col++)
                {
                    uint8_t on = (col < 5) && (((uint8_t)glyph[col] >> row) & 1U);
                    for (uint8_t sx = 0; sx < scale; sx++)
                    {
                        SPI_ControllerTx_16bit_stream(on ? fg : bg);
                    }
                }
            }
        }
        set(LCD_PORT, LCD_TFT_CS);
    }
}
