#ifndef __OLED_H
#define __OLED_H

#include "stdlib.h" 
#include "main.h"

//--------------OLED参数定义---------------------
#define PAGE_SIZE    8
#define XLevelL		   0x02
#define XLevelH		   0x10
#define YLevel       0xB0
#define	Brightness	 0xFF 
#define WIDTH 	     128
#define HEIGHT 	     64	

/******************************************************************************************/
/* OLED IIC模式引脚 定义 */
/* 注意:这里仅定义了 OLED 4线IIC模式驱动时的 引脚定义. 4位并口访问, 由于引脚太多,就不单独定义了. */


#define OLED_IIC_SCL_PORT               GPIOB
#define OLED_IIC_SCL_PIN                GPIO_PIN_6
#define OLED_IIC_SCL_CLK_ENABLE()       do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)   /* PG口时钟使能 */

#define OLED_IIC_SDA_PORT                GPIOB
#define OLED_IIC_SDA_PIN                 GPIO_PIN_7
#define OLED_IIC_SDA_CLK_ENABLE()        do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)   /* PB口时钟使能 */


/******************************************************************************************/

/* OLED IIC模式相关端口控制函数 定义 
 * 注意:OLED_RST/OLED_CS/OLED_RS,这三个是和80并口模式共用的,即80模式也必须实现这3个函数!
 */
#define IIC_OLED_SCL(x)     do{ x ? \
                                  HAL_GPIO_WritePin(OLED_IIC_SCL_PORT, OLED_IIC_SCL_PIN, GPIO_PIN_SET) : \
                                  HAL_GPIO_WritePin(OLED_IIC_SCL_PORT, OLED_IIC_SCL_PIN, GPIO_PIN_RESET); \
                        }while(0)       /* 设置SCL引脚 */

#define IIC_OLED_SDA(x)      do{ x ? \
                                  HAL_GPIO_WritePin(OLED_IIC_SDA_PORT, OLED_IIC_SDA_PIN, GPIO_PIN_SET) : \
                                  HAL_GPIO_WritePin(OLED_IIC_SDA_PORT, OLED_IIC_SDA_PIN, GPIO_PIN_RESET); \
                        }while(0)       /* 设置SDA引脚 */
/******************************************************************************************/
    
void OLED_Init(void);
void OLED_Clear(void);
void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char);
void OLED_ShowString(uint8_t Line, uint8_t Column, char *String);
void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
void OLED_ShowSignedNum(uint8_t Line, uint8_t Column, int32_t Number, uint8_t Length);
void OLED_ShowHexNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
void OLED_ShowBinNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
void OLED_Set_Pixel(unsigned char x, unsigned char y,unsigned char color);
void OLED_Display(void);
void GUI_ShowFont16(uint8_t x,uint8_t y,uint8_t *s,uint8_t mode);
void GUI_ShowFont24(uint8_t x,uint8_t y,uint8_t *s,uint8_t mode);
void GUI_ShowFont32(uint8_t x,uint8_t y,uint8_t *s,uint8_t mode);
void GUI_ShowCHinese(uint8_t x,uint8_t y,uint8_t hsize,uint8_t *str,uint8_t mode);
#endif




