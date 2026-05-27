#include "State_Troting.h"
#include "Dog.h"

#define KPF 14.0f // 9
#define KDF 0.25f // 0.2
#define KPB 14.0f
#define KDB 0.25f

void Troting_Enter(void)
{
    UART_Print("troting enter\n");

    Dog_SetPeriod(global.throttle, 0.55);

    global.isWalking = 1;

    global.bias[0] = 0.5;
    global.bias[1] = 0.0;
    global.bias[2] = 0.5;
    global.bias[3] = 0.0;

    /* 数据清零并开启定时器 */
    __HAL_TIM_SetCounter(&GLOBAL_TIM, 0);
    HAL_TIM_Base_Start(&GLOBAL_TIM);
}

void Troting_Run(void)
{
    /*HT_SetPosition(dog.legs[0].motorF, dog.legs[0].alpha + STARTANGLE_F, KPF, KDF, 0);
    HT_SetPosition(dog.legs[1].motorF, -dog.legs[1].alpha - STARTANGLE_F, KPF, KDF, 0);
    HT_SetPosition(dog.legs[2].motorF, -dog.legs[2].alpha - STARTANGLE_F, KPB, KDB, 0);
    HT_SetPosition(dog.legs[3].motorF, dog.legs[3].alpha + STARTANGLE_F, KPB, KDB, 0);

    HT_SetPosition(dog.legs[0].motorB, dog.legs[0].beta + STARTANGLE_B, KPF, KDF, 0);
    HT_SetPosition(dog.legs[1].motorB, -dog.legs[1].beta - STARTANGLE_B, KPF, KDF, 0);
    HT_SetPosition(dog.legs[2].motorB, -dog.legs[2].beta - STARTANGLE_B, KPB, KDB, 0);
    HT_SetPosition(dog.legs[3].motorB, dog.legs[3].beta + STARTANGLE_B, KPB, KDB, 0);*/
     HT_SetPosition(dog.legs[0].motorF, dog.legs[0].alpha + STARTANGLE_F+ global.jumpAngleR, KPF, KDF, 0);
    HT_SetPosition(dog.legs[1].motorF, -dog.legs[1].alpha - STARTANGLE_F - global.jumpAngleR, KPF, KDF, 0);
    HT_SetPosition(dog.legs[2].motorF, -dog.legs[2].alpha - STARTANGLE_F - global.jumpAngleR, KPB, KDB, 0);
    HT_SetPosition(dog.legs[3].motorF, dog.legs[3].alpha + STARTANGLE_F+ global.jumpAngleR, KPB, KDB, 0);

    HT_SetPosition(dog.legs[0].motorB, dog.legs[0].beta + STARTANGLE_B- global.jumpAngleR, KPF, KDF, 0);
    HT_SetPosition(dog.legs[1].motorB, -dog.legs[1].beta - STARTANGLE_B + global.jumpAngleR, KPF, KDF, 0);
    HT_SetPosition(dog.legs[2].motorB, -dog.legs[2].beta - STARTANGLE_B + global.jumpAngleR, KPB, KDB, 0);
    HT_SetPosition(dog.legs[3].motorB, dog.legs[3].beta + STARTANGLE_B- global.jumpAngleR, KPB, KDB, 0);
}

void Troting_Exit(void)
{
    UART_Print("troting exit\n");

    global.isWalking = 0;
}
