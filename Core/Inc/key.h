#ifndef __KEY_H
#define __KEY_H

#include "main.h"

#define KEY0_GPIO_PORT                  GPIOB
#define KEY0_GPIO_PIN                   GPIO_PIN_12
#define KEY0_GPIO_CLK_ENABLE()          do{ __HAL_RCC_GPIOE_CLK_ENABLE(); }while(0)   /* PE???????? */

#define KEY1_GPIO_PORT                  GPIOB
#define KEY1_GPIO_PIN                   GPIO_PIN_13
#define KEY1_GPIO_CLK_ENABLE()          do{ __HAL_RCC_GPIOE_CLK_ENABLE(); }while(0)   /* PE???????? */

#define KEY2_GPIO_PORT                  GPIOB
#define KEY2_GPIO_PIN                   GPIO_PIN_14
#define KEY2_GPIO_CLK_ENABLE()          do{ __HAL_RCC_GPIOE_CLK_ENABLE(); }while(0)   /* PE???????? */

#define WKUP_GPIO_PORT                  GPIOB
#define WKUP_GPIO_PIN                   GPIO_PIN_15
#define WKUP_GPIO_CLK_ENABLE()          do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)   /* PB???????? */

/******************************************************************************************/

#define KEY0        HAL_GPIO_ReadPin(KEY0_GPIO_PORT, KEY0_GPIO_PIN)     /* ???KEY0???? */
#define KEY1        HAL_GPIO_ReadPin(KEY1_GPIO_PORT, KEY1_GPIO_PIN)     /* ???KEY1???? */
#define KEY2        HAL_GPIO_ReadPin(KEY2_GPIO_PORT, KEY2_GPIO_PIN)     /* ???KEY2???? */
#define WK_UP       HAL_GPIO_ReadPin(WKUP_GPIO_PORT, WKUP_GPIO_PIN)     /* ???WKUP???? */


#define KEY0_PRES    1              /* KEY0???? */
#define KEY1_PRES    2              /* KEY1???? */
#define KEY2_PRES    3              /* KEY2???? */
#define WKUP_PRES    4              /* KEY_UP????(??WK_UP) */

void key_init(void);                /* ????????????? */
uint8_t key_scan(uint8_t mode);     /* ??????Çû?? */

#endif


















