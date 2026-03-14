#include "lcd.h"
#include "image.h"
//{    //RGB颜色反转、
//   // LCD_SendCmd(0x21);
//}
//LCD被映射的首地址为 0x64000 000，因为使用的是bank1内存块中，NE2第二块内存
//写入命令和数据由RS线进行控制 A0
//640 0000  -> 0000 0000       A0为0，所以写入命令
//640 0002  -> 0000 0010       A0为1，所以写入数据
#define LCD_SendCmd(val)    *((volatile uint16_t *)(0x64000000)) = val
#define LCD_SendData(val)   *((volatile uint16_t *)(0x64000002)) = val
/*--------------------------------------------------------------------------*/

void LCD_Init(void) 
{
    //select RGB mode 
    //interface pixel gormat 接口像素模式Page 200
    LCD_SendCmd(0x3A);
    LCD_SendData(0x55);
    
    //Open the door
    //退出睡眠模式
    LCD_SendCmd(0x11);
    //开启正常显示模式
    LCD_SendCmd(0x13);   
    //开启显示
    LCD_SendCmd(0x29);
    

    
    //RGB-BGR order choose
    //BGR--->RGB 改变内存读取扫描方向
    LCD_SendCmd(0x36); 
    LCD_SendData(0x48);//左上为（0，0）
    
    //start the BL 背光灯
    HAL_GPIO_WritePin(GPIOA,GPIO_PIN_1,GPIO_PIN_SET);  
}
/*--------------------------------------------------------------------------*/
//刷屏
void LCD_Image(void)
{
    //内存写入
    LCD_SendCmd(0x2C);
    for(uint32_t i = 0; i < 153600; i++)
    {
        LCD_SendData(((uint16_t *)gImage_image)[i]);
    } 
}


/*--------------------------------------------------------------------------*/
void LCD_SetColumnADD( uint16_t StartColumn,uint16_t width )
{
        //Column:2A
    LCD_SendCmd(0x2A);
    LCD_SendData( ( (StartColumn >> 8) &0xFF ) );
    LCD_SendData( ( StartColumn >> 0 ) &0xFF );
    LCD_SendData( ( (StartColumn + width - 1) >> 8) &0xFF );
    LCD_SendData( ( (StartColumn + width - 1) >> 0) &0xFF );
    
}

void LCD_SetRowADD( uint16_t StartRow,uint16_t height )
{
    //page:2B
    LCD_SendCmd(0x2B);
    LCD_SendData( ( (StartRow >> 8) & 0xFF) );
    LCD_SendData( ( (StartRow >> 0) & 0xFF));
    LCD_SendData( ( (StartRow  + height -1 )>> 8) & 0xFF);
    LCD_SendData( ( (StartRow  + height -1 )>> 0 & 0xFF) );
    
}
void LCD_WriteColor( uint16_t color )
{
    //page:2B
    LCD_SendCmd(0x2C);
    LCD_SendData( color );  
}

void LCD_SetArea( uint16_t x,uint16_t y,uint16_t width,uint16_t height )
{
    LCD_SetColumnADD(y,width);
    LCD_SetRowADD(x,height);
    
}
/*--------------------------------------------------------------------------*/


//LCD_12X24
/*--------------------------------------------------------------------------*/
void LCD_DrawPoint( uint16_t x,uint16_t y,uint16_t color )
{
    LCD_SetColumnADD(y,1);
    LCD_SetRowADD(x,1);
    
    LCD_WriteColor(color);   
}


//void LCD_DrawRowLine( uint16_t x,uint16_t y,uint16_t len,uint16_t color )
//{
//    //横线，column在变化，不断++
//    uint16_t s_len = len, i = 0,s_x = x,s_y = y;
//    for(i=0;i<s_len;i++)
//    {   
//         LCD_DrawPoint(s_x,s_y++,color);      
//    }   
//}
void LCD_DrawRowLine( uint16_t x,uint16_t y,uint16_t height,uint16_t color )
{
    //横线，column在变化，不断++
    uint16_t s_len = height, i = 0,s_x = x,s_y = y;
    LCD_SetArea( x, y,0, height );
    LCD_SendCmd(0x2C);
    for(i=0;i<height;i++)
    {     
        LCD_SendData(color);    
    }   
}
void LCD_DrawColumnLine( uint16_t x,uint16_t y,uint16_t width,uint16_t color )
{
    //横线，column在变化，不断++
    uint16_t s_len = width, i = 0,s_x = x,s_y = y;
    LCD_SetArea( x, y,width, 0 );
    LCD_SendCmd(0x2C);
    for(i=0;i<width;i++)
    {    
        LCD_SendData(color);    
    }   
}

//void LCD_DrawColumnLine( uint16_t x,uint16_t y,uint16_t len,uint16_t color )
//{
//    //竖线，Row在变化，不断++
//    uint16_t s_len = len, i = 0,s_x = x,s_y = y;
//    for(i=0;i<s_len;i++)
//    {   
//         LCD_DrawPoint(s_x++,s_y,color);      
//    }  
//}
//斜率线

/*
x代表page
 float  k =  (y2 - y1) /(x2 - x1) ===== float  k =  (x2 - x1)/(y2 - y1);

   (0,0) ------------------------------------> X
    |               
    |
    |
    |
    |                       (0x40,0x20);
    |
    |
    |
    |
    |
    |
    |
   ---
    -
    Y
*/ 


void LCD_DrawLine( uint16_t x1,uint16_t y1,uint16_t x2,uint16_t y2,uint16_t color )
{
    //竖线，Row在变化，不断++
    float  k =  (x2 - x1)/(y2 - y1);
    uint16_t  i = 0;
    
    for(i=0;i<(y2 - y1);i++)
    {   
        y1 ++;
        x1 = y1 * k;
          LCD_DrawPoint(( uint16_t )(x1) ,y1 ,color);       
    } 
//   LCD_DrawPoint(x1,y1,color);   
//    LCD_DrawPoint(( uint16_t )(y1 * k) ,y1 + 1 ,color);    
}

//(x - a)平方 +(y - b)平方 = (radius)平方
void LCD_DrawCircle( uint16_t x1,uint16_t y1,uint16_t radius,uint16_t color )
{
    
    
  
}
/*--------------------------------------------------------------------------*/

//写入字符，需要对字模代表的灯进行点亮和熄灭，单点点亮，我们就可以对一个8位的一列进行分析，
//0x01=====则是仅有第八个灯点亮，其他的点全部熄灭
//如果size为12，则需要处理12组这种数据

/*--------------------------------------------------------------------------*/
//0x2C命令行，直接写数据，自动会按一行来写，

void LCD_ShowChar( uint16_t x,uint16_t y,uint16_t data,uint16_t height,uint16_t color )
{
    uint8_t i = 0,j= 0,x2 = x,y2 = y,temp = 0,*pdata = 0,count = 0;
    uint8_t num = data - ' '; 
    
    switch( height )
    {
        case 16:pdata =(uint8_t *)&LCD_8X16[ num ][0];
            break;
        case 32:pdata =(uint8_t *)&LCD_16X32[ num ][0];
            break;
        default:
            break;
    }
  
    LCD_SetArea(x,y,height /2,height);
    LCD_SendCmd(0x2C);
#if 0
    for(j=0;j< height;j++)
    {//x轴
        temp =  pdata[j];
        for(i=0;i< height /2;i++)
        {//y轴8个灯写入  
            if( temp & ( 0x01 ) )
                LCD_SendData( color ); 
            else
                LCD_SendData( 0x0 ); 
            temp >>=1;
        }
    } 
#endif
    for(j=0;j< height *( height /16 );j++)
    {//x轴
        temp =  pdata[j];
        
        for(i=0;i< 8;i++)
        {//y轴8个灯写入  
            if( temp & ( 0x01 ) )
                LCD_SendData( color ); 
            else
                LCD_SendData( 0x0 ); 
            temp >>=1;
        }
    } 
    
  
}


//void LCD_ShowChar( uint16_t x,uint16_t y,uint8_t data,uint16_t size,uint16_t color )
//{
//    uint8_t i = 0,j= 0,temp = 0,*pdata = 0,count = 0;
//    uint8_t num = data - ' '; 
//    
//    switch( size )
//    {
//        case 16:pdata =(uint8_t *)&LCD_8X16[ num ][0];
//            break;
//        case 32:pdata =(uint8_t *)&LCD_16X32[ num ][0];
//            break;
//        default:
//            break;
//    }
//  
//    
//    for(j=0;j< size*( size/16);j++)
//    {//x轴
//        temp = pdata[j];
//        for(i=0;i<8;i++)
//        {//y轴8个灯写入
//            if( temp & ( 0x01 ) )
//                LCD_DrawPoint(x  ,y++ ,color);
//            else
//                LCD_DrawPoint(x  ,y++ ,0x0);  
//            temp >>=1;
//        }
//        count++;
//        if(  count  == (size/16) )
//        {
//            count = 0;
//            x++;//换行
//            y = 0;
//        }        
//    } 
//}
  
void LCD_ShowStr( uint16_t x,uint16_t y,uint8_t *str,uint16_t height,uint16_t color )
{
  
    while( *str != '\0')
    {
        LCD_ShowChar(x,y,*str++,height,color);
        y += height/2;
        if( y >=320 )
        {
            y = 0;
            x += height;
        }
    }
    
}

    
    




//起始地址设置（x，y） page:2B  Column:2A
void LCD_SetRowColumnAdd(uint16_t StartRow,uint16_t EndRow,uint16_t StartColumn,uint16_t EndColumn,uint16_t data) 
{
    
    //Column:2A
    LCD_SendCmd(0x2A);
    LCD_SendData( ( StartColumn >> 8 ) );
    LCD_SendData( ( StartColumn >> 0 ) );
    LCD_SendData( ( EndColumn >> 8 ) );
    LCD_SendData( ( EndColumn >> 0 ) );
    
    //page:2B
    LCD_SendCmd(0x2B);
    LCD_SendData( ( StartRow >> 8 ) );
    LCD_SendData( ( StartRow >> 0 ) );
    LCD_SendData( ( EndRow >> 8 ) );
    LCD_SendData( ( EndRow >> 0 ) );
    

    
    LCD_SendCmd(0x2C);
    for(uint32_t i = 0; i < ( ( EndRow - StartRow ) *( EndColumn - StartColumn ) ); i++)
    {
        LCD_SendData( data );
    } 
}

//部分区域0x30  初始行、结束行
void LCD_SetAreaDisplay(uint16_t StartRow,uint16_t EndRow) 
{//sr为起始，er为结束行
    LCD_SendCmd(0x30);
    LCD_SendData( ( StartRow >> 8 ) );
    LCD_SendData( ( StartRow >> 0 ) );
    LCD_SendData( ( EndRow >> 8 ) );
    LCD_SendData( ( EndRow >> 0 ) );
    
    
    //部分模式开启显示
    
    LCD_SendCmd(0x12);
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


