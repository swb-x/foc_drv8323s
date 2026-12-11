#include "app.h"







/* *****************************************
 * @brief  LED 指示灯运行函数
 * @param  None
 * @retval None
 */
extern u16 LED_Count;
void LED_RUN(void)
{
    if( LED_Count >= 500 )
    {
        LED_Count = 0;
        HAL_GPIO_TogglePin(LED_RUN_GPIO_Port, LED_RUN_Pin);
    }

}
