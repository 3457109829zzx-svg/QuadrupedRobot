#include "State_Jump2.h"
#include "Dog.h"

#define POINTANGLE RAD(100)//100
 #define KP1 20.1f//21.1双木桥  22.1
 #define KD1 0.20f
 #define KP2 18.1f//20.1   22.1
 #define KD2 0.20f//0.18  0.50
#define KD_2 0.50//0.20  0.50
//#define KD_21 0.65


/*#define KP_0 20.1f
#define KD_0 0.6f
#define KP_1 21.1f
#define KD_1 0.6f
#define KP_2 19.1f
#define KD_2 0.6f
#define KP_3 18.1f
#define KD_3 0.6f*/

#define jumpAngle RAD(35)

enum jump_state
{
    READY_STATE,
    JUMPING_STATE,
    SWING_STATE,
    FALLING_STATE,
} jumpState;

void Jump2_Enter(void)
{
    UART_Print("Jump2 enter\n");
    

     HT_SetPosition(dog.legs[0].motorF, ANGLE_F + global.jumpAngleR + POINTANGLE, KP1, KD1, 0);
     HT_SetPosition(dog.legs[1].motorF, -ANGLE_F - global.jumpAngleR - POINTANGLE, KP1, KD1, 0);
     HT_SetPosition(dog.legs[2].motorF, -ANGLE_F - global.jumpAngleR - POINTANGLE, KP2,  KD2, 0);
     HT_SetPosition(dog.legs[3].motorF, ANGLE_F + global.jumpAngleR + POINTANGLE, KP2, KD_2, 0);

     HT_SetPosition(dog.legs[0].motorB, -ANGLE_B - global.jumpAngleR + POINTANGLE, KP1, KD1, 0);
     HT_SetPosition(dog.legs[1].motorB, ANGLE_B + global.jumpAngleR - POINTANGLE, KP1,KD1, 0);
     HT_SetPosition(dog.legs[2].motorB, ANGLE_B + global.jumpAngleR - POINTANGLE, KP2, KD2, 0);
     HT_SetPosition(dog.legs[3].motorB, -ANGLE_B - global.jumpAngleR + POINTANGLE, KP2, KD2, 0);

    /*HT_SetPosition(dog.legs[0].motorF, ANGLE_F + global.jumpAngleR + POINTANGLE, global.jumpKP2, global.jumpKD2, 0);
    HT_SetPosition(dog.legs[1].motorF, -ANGLE_F - global.jumpAngleR - POINTANGLE, global.jumpKP1, global.jumpKD1, 0);
    HT_SetPosition(dog.legs[2].motorF, -ANGLE_F - global.jumpAngleR - POINTANGLE, global.jumpKP1,  global.jumpKD1, 0);
    HT_SetPosition(dog.legs[3].motorF, ANGLE_F + global.jumpAngleR + POINTANGLE, global.jumpKP2, global.jumpKD2, 0);

    HT_SetPosition(dog.legs[0].motorB, -ANGLE_B - global.jumpAngleR + POINTANGLE, global.jumpKP2, global.jumpKD2, 0);
    HT_SetPosition(dog.legs[1].motorB, ANGLE_B + global.jumpAngleR - POINTANGLE, global.jumpKP1,global.jumpKD1, 0);
    HT_SetPosition(dog.legs[2].motorB, ANGLE_B + global.jumpAngleR - POINTANGLE, global.jumpKP1, global.jumpKD1, 0);
    HT_SetPosition(dog.legs[3].motorB, -ANGLE_B - global.jumpAngleR + POINTANGLE, global.jumpKP2, global.jumpKD2, 0);*/

    /* 蹬腿跳跃 */
    /*HT_SetPosition(dog.legs[0].motorF, ANGLE_F + global.jumpAngleR + POINTANGLE, KP2, KD2, 0);
    HT_SetPosition(dog.legs[1].motorF, -ANGLE_F - global.jumpAngleL - POINTANGLE, KP1, KD1, 0);
    HT_SetPosition(dog.legs[2].motorF, -ANGLE_F - global.jumpAngleL - POINTANGLE, KP1,  KD1, 0);
    HT_SetPosition(dog.legs[3].motorF, ANGLE_F + global.jumpAngleR + POINTANGLE, KP2, KD2, 0);

    HT_SetPosition(dog.legs[0].motorB, -ANGLE_B - global.jumpAngleR + POINTANGLE, KP2, KD2, 0);
    HT_SetPosition(dog.legs[1].motorB, ANGLE_B + global.jumpAngleL - POINTANGLE, KP1,KD1, 0);
    HT_SetPosition(dog.legs[2].motorB, ANGLE_B + global.jumpAngleL - POINTANGLE, KP1, KD1, 0);
    HT_SetPosition(dog.legs[3].motorB, -ANGLE_B - global.jumpAngleR + POINTANGLE, KP2, KD2, 0);*/
     /*HT_SetPosition(dog.legs[0].motorF, ANGLE_F + global.jumpAngleR + POINTANGLE, KP1, KD1, 0);
    HT_SetPosition(dog.legs[1].motorF, -ANGLE_F - global.jumpAngleL - POINTANGLE, KP1, KD1, 0);
    HT_SetPosition(dog.legs[2].motorF, -ANGLE_F - global.jumpAngleL - POINTANGLE, KP2,  KD2, 0);
    HT_SetPosition(dog.legs[3].motorF, ANGLE_F + global.jumpAngleR + POINTANGLE, KP2, KD2, 0);

    HT_SetPosition(dog.legs[0].motorB, -ANGLE_B - global.jumpAngleR + POINTANGLE, KP1, KD1, 0);
    HT_SetPosition(dog.legs[1].motorB, ANGLE_B + global.jumpAngleL - POINTANGLE, KP1,KD1, 0);
    HT_SetPosition(dog.legs[2].motorB, ANGLE_B + global.jumpAngleL - POINTANGLE, KP2, KD2, 0);
    HT_SetPosition(dog.legs[3].motorB, -ANGLE_B - global.jumpAngleR + POINTANGLE, KP2, KD2, 0);*/


    /*HT_SetPosition(dog.legs[0].motorF, ANGLE_F + global.jumpAngleR + POINTANGLE, KP_0, KD_0, 0);
    HT_SetPosition(dog.legs[1].motorF, -ANGLE_F - global.jumpAngleL - POINTANGLE, KP_1, KD_1, 0);
    HT_SetPosition(dog.legs[2].motorF, -ANGLE_F - global.jumpAngleL - POINTANGLE, KP_2,  KD_2, 0);
    HT_SetPosition(dog.legs[3].motorF, ANGLE_F + global.jumpAngleR + POINTANGLE, KP_3, KD_3, 0);

    HT_SetPosition(dog.legs[0].motorB, -ANGLE_B - global.jumpAngleR + POINTANGLE, KP_0, KD_0, 0);
    HT_SetPosition(dog.legs[1].motorB, ANGLE_B + global.jumpAngleL - POINTANGLE, KP_1,KD_1, 0);
    HT_SetPosition(dog.legs[2].motorB, ANGLE_B + global.jumpAngleL - POINTANGLE, KP_2, KD_2, 0);
    HT_SetPosition(dog.legs[3].motorB, -ANGLE_B - global.jumpAngleR + POINTANGLE, KP_3, KD_3, 0);*/

  

    jumpState = JUMPING_STATE; // 跳跃状态中
}

#define KP3 5.0f//4.0f
#define KD3 0.30f
#define KP4 1.2f/*摆腿姿态落地*/
#define KD4 12.0f
#define KP5 1.2f/*站立（撑起）姿态落地*/
#define KD5 12.0f

void Jump2_Run(void)
{
    // UART_Print("Jump2 run\n");

    switch (jumpState)
    {
    case JUMPING_STATE:
        if (HT_ArrivalPos(dog.legs[0].motorF, 0.1) &&
            HT_ArrivalPos(dog.legs[1].motorF, 0.1) &&
            HT_ArrivalPos(dog.legs[2].motorF, 0.1) &&
            HT_ArrivalPos(dog.legs[3].motorF, 0.1))
        {
            /* 空中摆腿 */
           /* HT_SetPosition(dog.legs[0].motorF, ANGLE_F - global.jumpAngleR, KP2, KD2, 0);
            HT_SetPosition(dog.legs[1].motorF, -ANGLE_F + global.jumpAngleL, KP2, KD2, 0);
            HT_SetPosition(dog.legs[2].motorF, -ANGLE_F + global.jumpAngleL, KP2, KD2, 0);
            HT_SetPosition(dog.legs[3].motorF, ANGLE_F - global.jumpAngleR, KP2, KD2, 0);

            HT_SetPosition(dog.legs[0].motorB, -ANGLE_B + global.jumpAngleR, KP2, KD2, 0);
            HT_SetPosition(dog.legs[1].motorB, ANGLE_B - global.jumpAngleL, KP2, KD2, 0);
            HT_SetPosition(dog.legs[2].motorB, ANGLE_B - global.jumpAngleL, KP2, KD2, 0);
            HT_SetPosition(dog.legs[3].motorB, -ANGLE_B + global.jumpAngleR, KP2, KD2, 0);*/

             HT_SetPosition(dog.legs[0].motorF, ANGLE_F - jumpAngle, KP3, KD3, 0);
            HT_SetPosition(dog.legs[1].motorF, -ANGLE_F + jumpAngle, KP3, KD3, 0);
            HT_SetPosition(dog.legs[2].motorF, -ANGLE_F + jumpAngle, KP3, KD3, 0);
            HT_SetPosition(dog.legs[3].motorF, ANGLE_F - jumpAngle, KP3, KD3, 0);

            HT_SetPosition(dog.legs[0].motorB, -ANGLE_B + jumpAngle, KP3, KD3, 0);
            HT_SetPosition(dog.legs[1].motorB, ANGLE_B - jumpAngle, KP3, KD3, 0);
            HT_SetPosition(dog.legs[2].motorB, ANGLE_B - jumpAngle, KP3, KD3, 0);
            HT_SetPosition(dog.legs[3].motorB, -ANGLE_B + jumpAngle, KP3, KD3, 0);


            jumpState = SWING_STATE; // 摆动状态中
        }
        break;

    case SWING_STATE:
        if (HT_ArrivalPos(dog.legs[0].motorF, 0.02) &&
            HT_ArrivalPos(dog.legs[1].motorF, 0.02) &&
            HT_ArrivalPos(dog.legs[2].motorF, 0.02) &&
            HT_ArrivalPos(dog.legs[3].motorF, 0.02))
        {
            /* 落地阻尼 */
            
            /*摆腿姿态落地*/
            /*HT_SetPosition(dog.legs[0].motorF, ANGLE_F - jumpAngle, KP4, KD4, 0);
            HT_SetPosition(dog.legs[1].motorF, -ANGLE_F + jumpAngle, KP4, KD4, 0);
            HT_SetPosition(dog.legs[2].motorF, -ANGLE_F + jumpAngle, KP4, KD4, 0);
            HT_SetPosition(dog.legs[3].motorF, ANGLE_F - jumpAngle, KP4, KD4, 0);

            HT_SetPosition(dog.legs[0].motorB, -ANGLE_B + jumpAngle, KP4, KD4, 0);
            HT_SetPosition(dog.legs[1].motorB, ANGLE_B - jumpAngle, KP4, KD4, 0);
            HT_SetPosition(dog.legs[2].motorB, ANGLE_B - jumpAngle, KP4, KD4, 0);
            HT_SetPosition(dog.legs[3].motorB, -ANGLE_B + jumpAngle, KP4, KD4, 0);*/

            //落地撑腿    KP调大，KD调小  HT_ArrivalPos多试几次看效果
            HT_SetPosition(dog.legs[0].motorF, STARTANGLE_F , KP5, KD5, 0);
            HT_SetPosition(dog.legs[1].motorF, STARTANGLE_F , KP5, KD5, 0);
            HT_SetPosition(dog.legs[2].motorF, STARTANGLE_F , KP5, KD5, 0);
            HT_SetPosition(dog.legs[3].motorF, STARTANGLE_F , KP5, KD5, 0);

            HT_SetPosition(dog.legs[0].motorB, STARTANGLE_F , KP5, KD5, 0);
            HT_SetPosition(dog.legs[1].motorB, STARTANGLE_F , KP5, KD5, 0);
            HT_SetPosition(dog.legs[2].motorB, STARTANGLE_F , KP5, KD5, 0);
            HT_SetPosition(dog.legs[3].motorB, STARTANGLE_F , KP5, KD5, 0);

            jumpState = FALLING_STATE; // 落地状态中
        }
        break;

    default:
        break;
    }
}

void Jump2_Exit(void)
{
    UART_Print("Jump2 exit\n");
}