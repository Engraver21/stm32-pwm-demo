#include "control.h"
#include "math.h"
#include "oled.h"
#include "stdlib.h"
#include <stdint.h>

extern uint16_t adc_value[2];
Joystick_t joy;
PixelPos_t f_pos;
Direction_e current_direction;
void screen_control_init(void)
{
    f_pos.x = 64.0f;
    f_pos.y = 32.0f;
}
/**
 * @brief       数据获取与归一化
 * @param       无
 * @retval      无
 */
void Joystick_Process(void)
{
    // 1. 归一化：把 0~4095 映射到 -2048 ~ +2048
    // 注意：根据你的实际安装方向，可能需要取反，例如 (2048 - adc_value[0])
    int16_t raw_y = adc_value[0] - 2048; 
    int16_t raw_x = adc_value[1] - 2048;

    // 2. 死区处理：如果偏移量太小（手抖或摇杆回弹误差），强制归0
    // 假设死区阈值为 200
    if (abs(raw_x) < 200) raw_x = 0;
    if (abs(raw_y) < 200) raw_y = 0;
    // 3. 更新全局结构体
    if (control_read_z() == GPIO_PIN_RESET){
        joy.pressure = 1; // 按下
    }
    else{
        joy.pressure = 0; // 未按下
    
    }

    joy.x = raw_x;
    joy.y = raw_y;
}

/**
 * @brief       获取简易方向
 * @param       无
 * @retval      方向枚举值
 */

Direction_e Get_Simple_Direction(void)
{
    // 假设 Y轴越大是越往小，X轴越大是越往右（需根据实际调整）
    if (joy.y < -1000) return DIR_UP;
    if (joy.y > 1000) return DIR_DOWN;
    if (joy.x > 1000) return DIR_RIGHT;
    if (joy.x < -1000) return DIR_LEFT;
    
    return DIR_NONE;
}
/**
 * @brief       计算高级信息：力度(0-100%) 和 角度(0-360°)
 * @note        优化策略：先判定死区，避免不必要的 sqrt 和 atan2 运算
 * @param       无 (操作全局变量 joy)
 * @retval      无
 */
void Calculate_Advanced_Info(void)
{
    // 1. 使用 int32_t 存储平方和，防止数据溢出
    // 计算公式：dist_sq = x^2 + y^2
    int32_t dist_sq = (int32_t)joy.x * joy.x + (int32_t)joy.y * joy.y;

    // 2. 死区判断优化 (性能关键点)
    // 我们可以直接判断“距离平方”是否小于“死区半径平方”，避免开根号
    // 假设死区是半径的 5% (即 2048 * 0.05 ≈ 100)
    // 100^2 = 10000. 如果 dist_sq < 10000，直接认为没动
    if (dist_sq < (100 * 100)) 
    {
        joy.strength = 0;
        joy.angle = 0;
        return; // 直接退出，节省大量 CPU 时间
    }

    // 3. 计算力度 (勾股定理) -> 0 ~ 100%
    // 只有通过了死区检测，才进行昂贵的 sqrt 运算
    float distance = sqrtf((float)dist_sq);
    
    // 转换为百分比: (当前长度 / 最大半径) * 100
    int32_t strength_temp = (int32_t)((distance / JOY_MAX_RADIUS) * 100);

    // 限制范围在 0-100 之间
    if (strength_temp > 100) strength_temp = 100;
    joy.strength = (uint8_t)strength_temp;

    // 4. 计算角度 (atan2f 返回弧度 -PI ~ +PI)
    // 使用 atan2f (float版本) 在 STM32 上通常比 atan2 (double版本) 快
    float radian = atan2f((float)joy.y, (float)joy.x);
    
    // 将弧度转换为角度
    float angle_temp = radian * RAD_TO_DEG; 
    
    // 5. 角度标准化：将 -180~180 转换为 0~360
    if (angle_temp < 0)
    {
        angle_temp += 360.0f;
    }
    
    joy.angle = angle_temp;
}

/**joy.angle
 * @brief       读取X轴数据
 * @param       无
 * @retval      X轴数据
 */
uint16_t control_read_x(void)
{


    return adc_value[0];
}


/**
 * @brief       读取Y轴数据
 * @param       无
 * @retval      Y轴数据
 */
uint16_t control_read_y(void)
{
    return adc_value[1];
}
/**
 * @brief       读取Z是否确定数据
 * @param       无
 * @retval      是否按下
 */
uint16_t control_read_z(void)
{
    return HAL_GPIO_ReadPin(CONTROL_Z_GPIO_PORT, CONTROL_Z_GPIO_PIN);
}


void screen_control_show(void)
{
    // 1. 获取输入
    uint16_t strength = joy.strength;
    float angle = joy.angle;
    if (joy.pressure == 1)//按下完全清屏
    {
        OLED_Clear();
        // 如果没有按下，直接返回
        
    }
    // 2. 设定速度 (可以设为 float 以便更丝滑)
    float speed = 0.0;
    
    // 如果在死区内（力度太小），速度为0，不移动
    if (strength <= 10) {
        speed = 0.0f;
    } 
    // 根据力度线性调整速度 (力度越大跑得越快)
    // 例如：力度30时速度1.0，力度100时速度3.0
    else {
        speed = 1.0f + (strength - 30) * 0.03f; 
        if(speed > 4.0f) speed = 4.0f; // 限制最大速度
    }

    // 3. 只有当速度大于0时才计算新位置
    if (speed > 0.0f)
    {
        // --- 核心数学逻辑 ---
        
        // A. 将角度转换为弧度 (C语言的 sin/cos 需要弧度)
        float radian = angle * (PI / 180.0f);

        // B. 计算 X 和 Y 的增量
        // cos(angle) = x轴分量, sin(angle) = y轴分量
        float dx = cosf(radian) * speed;
        float dy = sinf(radian) * speed;

        // C. 更新坐标
        // 注意：OLED屏幕 Y轴向下是正方向，而数学坐标系 Y轴向上是正方向
        // 所以，如果你的 joy.angle 是标准的数学角度（0度向右，90度向上），这里 Y 要减去 dy
        // 如果你的 joy.angle 已经是 90度向下，这里就用加号。
        // 根据通常习惯（atan2计算出的），建议 Y 用减法：
        f_pos.x += dx;
        f_pos.y += dy; // 屏幕坐标系Y轴翻转

        // D. 边界限制 (防止跑出屏幕)
        if (f_pos.x < 0.0f) f_pos.x = 0.0f;
        if (f_pos.x > 127.0f) f_pos.x = 127.0f; // 假设屏幕宽128
        
        if (f_pos.y < 0.0f) f_pos.y = 0.0f;
        if (f_pos.y > 63.0f) f_pos.y = 63.0f;   // 假设屏幕高64
    }

    // 4. 绘制
    // 优化：不要每次都 OLED_Clear()，那样屏幕会闪烁且看不到轨迹
    // 建议策略：
    // 方案A：只清除上一个位置的像素，再画新像素（移动的光标）
    // 方案B：完全不清除，变成画笔工具（画线）
    
    // 这里演示方案A（光标移动效果，且不闪烁）：
    // 这一步需要你记录上一次的整数坐标，这里为了简单演示，还是用 Clear
    
    //OLED_Clear(); // 如果觉得闪烁，请看下面的“防闪烁优化”
    
    // 将浮点坐标转回整数进行绘制
    OLED_Set_Pixel((uint8_t)f_pos.x, (uint8_t)f_pos.y, 1);
    OLED_Display();
}