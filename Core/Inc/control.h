#ifndef CONTROL_H
#define CONTROL_H
#include "main.h"
#include <stdint.h>

#define PI 3.1415926
#define RAD_TO_DEG (180.0f / PI)


#define JOY_MAX_RADIUS 2048.0f// 定义摇杆物理最大半径 (根据你的ADC归一化逻辑)

#define JOY_DEADZONE_PERCENT 5// 定义死区阈值 (0-100%)


// 定义结构体方便管理
typedef struct {
    int16_t x;       // 归一化后的X (-2048 ~ 2048)
    int16_t y;       // 归一化后的Y (-2048 ~ 2048)
    uint8_t dir;     // 当前方向索引
    float angle;     // 角度 (0~360)
    uint8_t strength;// 推杆力度 (0~100%)
    uint16_t pressure;// 按压状态
} Joystick_t;

// 定义方向枚举
typedef enum {
    DIR_NONE = 0,
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction_e;
// 像素位置
typedef struct {
    uint8_t x;
    uint8_t y;

} PixelPos_t;
#define CONTROL_X_GPIO_PORT            GPIOA
#define CONTROL_X_GPIO_PIN             GPIO_PIN_0
#define CONTROL_X_GPIO_CLK_ENABLE      do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)   /* PA口时钟使能 */

#define CONTROL_Y_GPIO_PORT           GPIOA
#define CONTROL_Y_GPIO_PIN            GPIO_PIN_1
#define CONTROL_Y_GPIO_CLK_ENABLE     do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)   /* PA口时钟使能 */

#define CONTROL_Z_GPIO_PORT              GPIOB
#define CONTROL_Z_GPIO_PIN               GPIO_PIN_0
#define CONTROL_Z_GPIO_CLK_ENABLE      do{ __HAL_RCC_GPIOB_CLK_ENABLE(); }while(0)   /* PB口时钟使能 */

void control_init(void);     /* 控制接口初始化 */
uint16_t control_read_x(void);  /* 读取X轴数据 */
uint16_t control_read_y(void);  /* 读取Y轴数据 */
uint16_t control_read_z(void);  /* 读取Z轴数据 */

void Joystick_Process(void); /* 处理摇杆数据 */
void Calculate_Advanced_Info(void); /* 计算高级信息：力度和角度 */
Direction_e Get_Simple_Direction(void); /* 获取当前方向 */

void screen_control_init(void);// 屏幕控制初始化
void screen_control_show(void);// 屏幕控制显示


#endif