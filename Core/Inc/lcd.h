#ifndef _LCD_H
#define _LCD_H

#include "stm32f1xx_hal.h"

#define RGB_Blue 0x001F
#define RGB_Red  (RGB_Blue << 11)
#define RGB_Green  (0x7E0)
//#define RGB_Red  0xF800




void LCD_Init(void) ;
void LCD_WritePixels(uint16_t color);
void LCD_Image(void);

#endif

