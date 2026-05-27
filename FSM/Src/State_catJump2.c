#include "State_catJump2.h"
#include "Dog.h"

#define POINTANGLE RAD(100)//100
#define KP1 22.1f//20.1双木桥  40高栏
#define KD1 0.2f
#define KP2 8.0f//18.1   40
#define KD2 0.2f
#define jumpAngle RAD(35)

enum catjump_state
{
    READY_STATE,
    JUMPING_STATE,
    SWING_STATE,
    FALLING_STATE,
} catjumpState;

void catJump2_Enter(void)
{
    UART_Print("Jump2 enter\n");
    
    /*前腿蹬地*/
    HT_SetPosition(dog.legs[0].motorF, ANGLE_F + global.jumpAngleR + POINTANGLE, KP1, KD1, 0);
    HT_SetPosition(dog.legs[1].motorF, -ANGLE_F - global.jumpAngleL - POINTANGLE, KP1, KD1, 0);
    HT_SetPosition(dog.legs[0].motorB, -ANGLE_B - global.jumpAngleR + POINTANGLE, KP1, KD1, 0);
    HT_SetPosition(dog.legs[1].motorB, ANGLE_B + global.jumpAngleL - POINTANGLE, KP1,KD1, 0);
    /*后腿随动*/
    HT_SetPosition(dog.legs[2].motorF, -ANGLE_F - global.jumpAngleL - POINTANGLE, KP2,  KD2, 0);
    HT_SetPosition(dog.legs[3].motorF, ANGLE_F + global.jumpAngleR + POINTANGLE, KP2, KD2, 0);
    HT_SetPosition(dog.legs[2].motorB, ANGLE_B + global.jumpAngleL - POINTANGLE, KP2, KD2, 0);
    HT_SetPosition(dog.legs[3].motorB, -ANGLE_B - global.jumpAngleR + POINTANGLE, KP2, KD2, 0);

    catjumpState = JUMPING_STATE; // 跳跃状态中
}
/*蹬地腾空*/
#define KP3 5.0f//4.0f
#define KD3 0.30f
#define KP4 1.2f
#define KD4 12.0f
/*落地*/
#define KP5 5.0f
#define KD5 0.3f

void catJump2_Run(void)
{
    // UART_Print("Jump2 run\n");

    switch (catjumpState)
    {
    case JUMPING_STATE:
        if (HT_ArrivalPos(dog.legs[0].motorF, 0.1) &&
            HT_ArrivalPos(dog.legs[1].motorF, 0.1) &&
            HT_ArrivalPos(dog.legs[2].motorF, 0.1) &&
            HT_ArrivalPos(dog.legs[3].motorF, 0.1))
        {
            /*后腿蹬地*/
            HT_SetPosition(dog.legs[2].motorF, -ANGLE_F + jumpAngle, KP3, KD3, 0);
            HT_SetPosition(dog.legs[3].motorF, ANGLE_F - jumpAngle, KP3, KD3, 0);
            HT_SetPosition(dog.legs[2].motorB, ANGLE_B - jumpAngle, KP3, KD3, 0);
            HT_SetPosition(dog.legs[3].motorB, -ANGLE_B + jumpAngle, KP3, KD3, 0);

            /*前腿摆腿*/
            HT_SetPosition(dog.legs[0].motorF, ANGLE_F - jumpAngle, KP4, KD4, 0);
            HT_SetPosition(dog.legs[1].motorF, -ANGLE_F + jumpAngle, KP4, KD4, 0);
            HT_SetPosition(dog.legs[0].motorB, -ANGLE_B + jumpAngle, KP4, KD4, 0);
            HT_SetPosition(dog.legs[1].motorB, ANGLE_B - jumpAngle, KP4, KD4, 0);
           


            catjumpState = SWING_STATE; // 摆动状态中
        }
        break;

    case SWING_STATE:
        if (HT_ArrivalPos(dog.legs[0].motorF, 0.2) &&
            HT_ArrivalPos(dog.legs[1].motorF, 0.2) &&
            HT_ArrivalPos(dog.legs[2].motorF, 0.2) &&
            HT_ArrivalPos(dog.legs[3].motorF, 0.2))
        {
            /* 落地阻尼 */
            
            /*摆腿姿态落地*/
            /*前腿摆腿落地*/
            HT_SetPosition(dog.legs[0].motorF, ANGLE_F - jumpAngle, KP5, KD5, 0);
            HT_SetPosition(dog.legs[1].motorF, -ANGLE_F + jumpAngle, KP5, KD5, 0);
            HT_SetPosition(dog.legs[0].motorB, -ANGLE_B + jumpAngle, KP5, KD5, 0);
            HT_SetPosition(dog.legs[1].motorB, ANGLE_B - jumpAngle, KP5, KD5, 0);

            /*后腿摆腿落地*/
            HT_SetPosition(dog.legs[2].motorF, -ANGLE_F + jumpAngle, KP5, KP5, 0);
            HT_SetPosition(dog.legs[3].motorF, ANGLE_F - jumpAngle, KP5, KP5, 0);
            HT_SetPosition(dog.legs[2].motorB, ANGLE_B - jumpAngle, KP5, KP5, 0);
            HT_SetPosition(dog.legs[3].motorB, -ANGLE_B + jumpAngle, KP5, KP5, 0);
            
            //落地撑腿    KP调大，KD调小  HT_ArrivalPos多试几次看效果
            /*HT_SetPosition(dog.legs[0].motorF, STARTANGLE_F , KP5, KD5, 0);
            HT_SetPosition(dog.legs[1].motorF, STARTANGLE_F , KP5, KD5, 0);
            HT_SetPosition(dog.legs[2].motorF, STARTANGLE_F , KP5, KD5, 0);
            HT_SetPosition(dog.legs[3].motorF, STARTANGLE_F , KP5, KD5, 0);

            HT_SetPosition(dog.legs[0].motorB, STARTANGLE_F , KP5, KD5, 0);
            HT_SetPosition(dog.legs[1].motorB, STARTANGLE_F , KP5, KD5, 0);
            HT_SetPosition(dog.legs[2].motorB, STARTANGLE_F , KP5, KD5, 0);
            HT_SetPosition(dog.legs[3].motorB, STARTANGLE_F , KP5, KD5, 0);*/

            catjumpState = FALLING_STATE; // 落地状态中
        }
        break;

    default:
        break;
    }
}

void catJump2_Exit(void)
{
    UART_Print("Jump2 exit\n");
}