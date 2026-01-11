#include "tim4.h"
extern TIM_HandleTypeDef htim4;

// 【全局变量】用来记录还需要跑多少个脉冲
// 加 volatile 是为了防止编译器优化，因为它在中断里会被修改
volatile int32_t g_steps_remaining = 0;

// 用于控制电机的启动和停止用pa11
void open_close_mec(uint8_t sig)
{
    if (sig == 1) {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_RESET); // 打开电机
        HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);// 启动PWM
    } else {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_SET); // 关闭电机
        HAL_TIM_PWM_Stop(&htim4, TIM_CHANNEL_3);// 停止PWM
    }
}



/**
 * @brief  动态修改 TIM4 Channel 3 (PB8) 的频率，并保持 50% 占空比
 * @param  freq_hz: 想要的频率 (单位: Hz)
 * @note   前提是 PSC 设为了 71 (即计数器时钟为 1MHz)
 */
void PWM_Set_Freq(uint32_t freq_hz)
{
    // 1. 防止除以 0
    if (freq_hz == 0) return;

    // 2. 计算新的重装载值 (ARR)
    // 公式：ARR = (时钟频率 / 目标频率) - 1
    // 时钟频率是 1MHz (因为 72MHz / (71+1) = 1MHz)
    uint16_t new_arr = (1000000 / freq_hz) - 1;

    // 3. 设置新的 ARR
    __HAL_TIM_SET_AUTORELOAD(&htim4, new_arr);

    // 4. 【关键】为了保持 50% 占空比，CCR 也得跟着变
    // 如果 ARR 变了，CCR 不变，占空比就会乱掉
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, (new_arr + 1) / 2);
}

/* USER CODE BEGIN PV */
volatile uint32_t g_pulse_count = 0; // 剩余脉冲数
/* USER CODE END PV */

/* USER CODE BEGIN 0 */
/**
 * @brief  让电机转指定圈数
 * @param  turns: 圈数 (可以是小数，比如 0.5 圈)
 * @param  freq_hz: 速度 (频率)
 */
void Motor_Run_Turns(float turns, uint32_t freq_hz)
{
    // 1. 还没跑完上次的任务？强制停止，防止冲突
    HAL_TIM_PWM_Stop_IT(&htim4, TIM_CHANNEL_3);

    // 2. 计算需要多少个脉冲
    // 公式：圈数 * 200(整步) * 16(细分) = 3200
    int32_t total_pulses = (int32_t)(turns * 3200);
    
    if (total_pulses <= 0) return;

    // 3. 设置计数器
    g_steps_remaining = total_pulses;

    // 4. 设置频率 (直接复用你之前的逻辑)
    if (freq_hz > 0)
    {
        // 确保 PSC=71 (1MHz时钟)
        __HAL_TIM_SET_PRESCALER(&htim4, 71); 
        uint16_t new_arr = (1000000 / freq_hz) - 1;
        __HAL_TIM_SET_AUTORELOAD(&htim4, new_arr);
        __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, (new_arr + 1) / 2);
    }

    // 5. 打开驱动器 EN (假设低电平使能)
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_RESET);

    // 6. 【关键】以中断模式启动 PWM
    // 注意函数名多了个 _IT
    HAL_TIM_PWM_Start_IT(&htim4, TIM_CHANNEL_3);
}

/**
 * @brief  定时器PWM脉冲中断回调函数
 * 每发一个波形，硬件自动调用一次这个函数
 */
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
    // 判断是不是 TIM4 触发的
    if (htim->Instance == TIM4)
    {
        // 如果还有剩余脉冲没发完
        if (g_steps_remaining > 0)
        {
            g_steps_remaining--; // 记账：又发了一个，减1
        }
        else
        {
            // 账记完了(数归零了)，立马停止！
            HAL_TIM_PWM_Stop_IT(&htim4, TIM_CHANNEL_3);
            
            // 可选：关闭驱动器 EN (省电/减热)，如果需要锁止力矩就不要加这行
            // HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11, GPIO_PIN_SET); 
        }
    }
}
/* USER CODE END 0 */
