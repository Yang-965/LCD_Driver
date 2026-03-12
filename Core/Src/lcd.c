#include "lcd.h"
#include "image.h"

//LCD被映射的首地址为 0x64000 000
//写入命令和数据由RS线进行控制 A0
//640 0000  -> 0000 0000       A0为0，所以写入命令
//640 0002  -> 0000 0010       A0为1，所以写入数据
#define LCD_SendCmd(val)    *((volatile uint16_t *)(0x64000000)) = val
#define LCD_SendData(val)   *((volatile uint16_t *)(0x64000002)) = val




void LCD_Init(void) 
{
    //select RGB mode 
    LCD_SendCmd(0x3A);
    LCD_SendData(0x55);
    
    //Open the door
    LCD_SendCmd(0x11);
    LCD_SendCmd(0x13);
    LCD_SendCmd(0x29);
    
    //RGB-BGR order choose
    LCD_SendCmd(0x36); 
    LCD_SendData(0x08);
    
    
    //start the BL
    HAL_GPIO_WritePin(GPIOA,GPIO_PIN_1,GPIO_PIN_SET);
    
}

void LCD_Image(void)
{
    LCD_SendCmd(0x2C);
    for(uint32_t i = 0; i < 153600; i++)
    {
        LCD_SendData(((uint16_t *)gImage_image)[i]);
    } 
}





void LCD_WritePixels(uint16_t color)
{
    LCD_SendCmd(0x2C);
    int i = 0;
    //全屏幕设置
    for(i = 0; i < 153600; i++)
    {
        
        LCD_SendData(color);
    } 
}


