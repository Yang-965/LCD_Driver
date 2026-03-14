#ifndef _LCD_H
#define _LCD_H

#include "stm32f1xx_hal.h"
//RGB565
#define RGB_Blue 0x001F
#define RGB_Red  (RGB_Blue << 11)
#define RGB_Green  (0x7E0)
//#define RGB_Red  0xF800




void LCD_Init(void) ;
void LCD_WritePixels(uint16_t color);
void LCD_Image(void);
void LCD_SetRowColumnAdd(uint16_t StartRow,uint16_t EndRow,uint16_t StartColumn,uint16_t EndColumn,uint16_t data);//起始地址设置（x，y） page:2B  Column:2A
void LCD_SetAreaDisplay(uint16_t StartRow,uint16_t EndRow); //部分区域0x30  初始行、结束行
#endif

