#ifndef __JOYPAD_H
#define __JOYPAD_H

#include "main.h"

/******************************************************************************************/
/* 引脚 定义 */

#define JOYPAD_CLK_GPIO_PORT            GPIOD
#define JOYPAD_CLK_GPIO_PIN             GPIO_PIN_3
#define JOYPAD_CLK_GPIO_CLK_ENABLE()    do{ __HAL_RCC_GPIOD_CLK_ENABLE(); }while(0)   /* PD口时钟使能 */

#define JOYPAD_LAT_GPIO_PORT            GPIOB
#define JOYPAD_LAT_GPIO_PIN             GPIO_PIN_11
#define JOYPAD_LAT_GPIO_CLK_ENABLE()    do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)    /* PB口时钟使能 */

#define JOYPAD_DATA_GPIO_PORT           GPIOB
#define JOYPAD_DATA_GPIO_PIN            GPIO_PIN_10
#define JOYPAD_DATA_GPIO_CLK_ENABLE()   do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)    /* PB口时钟使能 */

/******************************************************************************************/

/* 手柄连接引脚 */
#define JOYPAD_CLK(x)   do{ x ? \
                              HAL_GPIO_WritePin(JOYPAD_CLK_GPIO_PORT, JOYPAD_CLK_GPIO_PIN, GPIO_PIN_SET) : \
                              HAL_GPIO_WritePin(JOYPAD_CLK_GPIO_PORT, JOYPAD_CLK_GPIO_PIN, GPIO_PIN_RESET); \
                        }while(0)   /* JOYPAD_CLK */

#define JOYPAD_LAT(x)   do{ x ? \
                              HAL_GPIO_WritePin(JOYPAD_LAT_GPIO_PORT, JOYPAD_LAT_GPIO_PIN, GPIO_PIN_SET) : \
                              HAL_GPIO_WritePin(JOYPAD_LAT_GPIO_PORT, JOYPAD_LAT_GPIO_PIN, GPIO_PIN_RESET); \
                        }while(0)   /* JOYPAD_LATCH */

#define JOYPAD_DATA     HAL_GPIO_ReadPin(JOYPAD_DATA_GPIO_PORT, JOYPAD_DATA_GPIO_PIN)   /* JOYPAD_DATA */


/* 静态函数 */
static void joypad_delay(uint16_t t);   /* JOYPAD 延时 */

/* 接口函数 */
void joypad_init(void);     /* JOYPAD 初始化 */
uint8_t joypad_read(void);  /* JOYPAD 读取数据 */

#endif
















