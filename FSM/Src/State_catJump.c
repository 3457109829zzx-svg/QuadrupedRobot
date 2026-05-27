#include "State_catJump.h"
#include "Dog.h"

#define KP1 15.0f
#define KD1 2.3f
#define KP2 15.0f
#define KD2 2.3f

void catJump_Enter(void)
{
    UART_Print("Jump enter\n");

    /*默认跳跃参数(双木桥，跷跷板，楼梯),高栏参数在remote.c中*/
}

void catJump_Run(void)
{
     UART_Print("globalP1=%f",global.jumpKP1);

    /* 曲腿准备 */
    HT_SetPosition(dog.legs[2].motorF, -ANGLE_F - global.jumpAngleL, KP2, KD2, 0);
    HT_SetPosition(dog.legs[3].motorF, ANGLE_F + global.jumpAngleR, KP2, KD2, 0);

    HT_SetPosition(dog.legs[2].motorB, ANGLE_B + global.jumpAngleL, KP2, KD2, 0);
    HT_SetPosition(dog.legs[3].motorB, -ANGLE_B - global.jumpAngleR, KP2, KD2, 0);

}

void catJump_Exit(void)
{
    UART_Print("Jump exit\n");
}