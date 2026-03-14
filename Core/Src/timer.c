#include "timer.h"

TIM_HandleTypeDef time_handle = {0};
void timer_init(uint32_t psc,uint32_t arr)
{
    
    __HAL_RCC_TIM2_CLK_ENABLE();
    HAL_NVIC_SetPriority(TIM2_IRQn,2,2);
    HAL_NVIC_EnableIRQ(TIM2_IRQn);
    
    time_handle.Instance = TIM2;
    time_handle.Init.Prescaler = psc;//72 000 000 7200 -1 
    time_handle.Init.Period = arr;  //1000 -1       100msÖÐ¶ÏÒ»´Î
    time_handle.Init.CounterMode = TIM_COUNTERMODE_UP;
    time_handle.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    time_handle.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    HAL_TIM_Base_Init(&time_handle);
    HAL_TIM_Base_Start(&time_handle);
    HAL_TIM_Base_Start_IT(&time_handle);
}

void TIM2_IRQHandler( void )
{
    HAL_TIM_IRQHandler(&time_handle);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if( htim->Instance == TIM2 )
    {
//        static uint32_t pulse = 0;
//        printf( "#pulse = %d\r\n",pulse  );
    
    }
}
















