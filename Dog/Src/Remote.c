#include "Remote.h"
#include "SBUS.h"
#include "Dog.h"

#define CHANNEL_FB sbus_channels[0]
#define CHANNEL_LR sbus_channels[1]
#define CHANNEL_THROTTLE sbus_channels[2]
#define CHANNEL_RESET sbus_channels[3]
#define CHANNEL_STATE sbus_channels[4]
#define CHANNEL_HEIGHT sbus_channels[5]
#define CHANNEL_JUMPANGLE sbus_channels[6]
#define CHANNEL_TROT sbus_channels[7]
#define CHANNEL_STAND sbus_channels[8]
#define CHANNEL_JUMP sbus_channels[9]

#define LIMIT_MIN_MAX(x, min, max) (x) = (((x) <= (min)) ? (min) : (((x) >= (max)) ? (max) : (x)))

static uint8_t isReset;

void Remote_UART_Callback()
{
    // UART_Print("%d %d %d %d %d %d %d %d %d %d\n", sbus_channels[0], sbus_channels[1], sbus_channels[2], sbus_channels[3], sbus_channels[4], sbus_channels[5], sbus_channels[6], sbus_channels[7], sbus_channels[8], sbus_channels[9]);
    /********************************** 拉杆F下拉才能进入遥控模式, 退出立即复位 ***********************************/

    if (CHANNEL_RESET > 800) // F下拉进入遥控模式
    {
        isReset = 1; // 可以复位
        HAL_GPIO_WritePin(LED_B_GPIO_Port, LED_B_Pin, GPIO_PIN_SET);

        /************************************* 拉杆B下拉站立, 上拉趴下 ******************************************/
        if (CHANNEL_STAND > 800) // B下拉站立
        {
            /*************************** 行走拉杆D下拉跳跃, 否则拉杆A下拉, 否则站立 *******************************/
            if (CHANNEL_JUMP > 800) // D上拉跳跃
            {
                /************************************ 跳跃 *************************************/

                /* 右旋钮 */
                global.jumpAngle = (CHANNEL_JUMPANGLE - 200) / 1567.0f * (MAX_JUMPANGLE - MIN_JUMPANGLE) + MIN_JUMPANGLE;
                global.jumpAngleL = (CHANNEL_HEIGHT - 200) / 1567.0f * (MAX_JUMPANGLE - MIN_JUMPANGLE) + MIN_JUMPANGLE;
                global.jumpAngleR = (CHANNEL_JUMPANGLE - 200) / 1567.0f * (MAX_JUMPANGLE - MIN_JUMPANGLE) + MIN_JUMPANGLE;

                /*if (FSM.currentState != FIXEDSTAND)
                {
                    FSM_SetState(FIXEDSTAND);
                }*/
                global.jumpKP1=22.1;
                global.jumpKD1=0.4;
            }
        

            if (CHANNEL_STATE > 400 && CHANNEL_STATE <= 1000) // 一档
            {
                /************************************ 右跳转曲腿 *************************************/
                global.jumpAngle = (CHANNEL_JUMPANGLE - 200) / 1567.0f * (MAX_JUMPANGLE - MIN_JUMPANGLE) + MIN_JUMPANGLE;
                global.jumpAngleL = (CHANNEL_HEIGHT - 200) / 1567.0f * (MAX_JUMPANGLE - MIN_JUMPANGLE) + MIN_JUMPANGLE;
                global.jumpAngleR = (CHANNEL_JUMPANGLE - 200) / 1567.0f * (MAX_JUMPANGLE - MIN_JUMPANGLE) + MIN_JUMPANGLE;

                if (FSM.currentState != JUMP)
                {
                    FSM_SetState(JUMP);
                }
                
                /*if (FSM.currentState != catJUMP)
                {
                    FSM_SetState(catJUMP);
                }*/
            }
            else if (CHANNEL_STATE > 1000) // 二档
            {
                /************************************ 右跳转起跳 *************************************/
                global.jumpAngle = (CHANNEL_JUMPANGLE - 200) / 1567.0f * (MAX_JUMPANGLE - MIN_JUMPANGLE) + MIN_JUMPANGLE;
                global.jumpAngleL = (CHANNEL_HEIGHT - 200) / 1567.0f * (MAX_JUMPANGLE - MIN_JUMPANGLE) + MIN_JUMPANGLE;
                global.jumpAngleR = (CHANNEL_JUMPANGLE - 200) / 1567.0f * (MAX_JUMPANGLE - MIN_JUMPANGLE) + MIN_JUMPANGLE;

                if (FSM.currentState != JUMP2)
                {
                    FSM_SetState(JUMP2);
                }

                /* if (FSM.currentState != catJUMP2)
                {
                    FSM_SetState(catJUMP2);
                }*/
            }
            else if (CHANNEL_TROT > 800) // A下拉行走
            {
                /************************************ 行走 *************************************/
                // float maxS = sqrtf(MAX_LEG * MAX_LEG - global.height * global.height)-50; // 最大步幅
                float maxS = 250;
                float maxH = global.height - MIN_LEG; // 最大步高
                global.jumpAngleR = (1567-CHANNEL_JUMPANGLE ) / 1567.0f * (MAX_JUMPANGLE - MIN_JUMPANGLE);

                /* 移动 */
                /* 前为前 */
                dog.legs[0].S = (float)(CHANNEL_FB - CHANNEL_LR) / 800.0f * maxS;
                dog.legs[1].S = (float)(CHANNEL_FB + CHANNEL_LR - 2048) / 800.0f * maxS;
                dog.legs[2].S = (float)(CHANNEL_FB + CHANNEL_LR - 2048) / 800.0f * maxS;
                dog.legs[3].S = (float)(CHANNEL_FB - CHANNEL_LR) / 800.0f * maxS;

                LIMIT_MIN_MAX(dog.legs[0].S, -maxS, maxS);
                LIMIT_MIN_MAX(dog.legs[1].S, -maxS, maxS);
                LIMIT_MIN_MAX(dog.legs[2].S, -maxS, maxS);
                LIMIT_MIN_MAX(dog.legs[3].S, -maxS, maxS);

                /* 步频 */
                global.throttle = (int32_t)((1800 - CHANNEL_THROTTLE) / 100) / 15.68f * (MAX_THROTTLE - MIN_THROTTLE) + MIN_THROTTLE;
                if (CHANNEL_THROTTLE > 300) // 油门小于300停止
                {
                    global.isWalking = 1;
                }
                else
                {
                    global.isWalking = 0;
                }

                /* 左旋钮 */
                // float h = (CHANNEL_HEIGHT - 200) / 1600.0f * 50; // 设置狗腿
                // dog.legs[0].height = 250-h;
                // dog.legs[1].height = 250-h;
                // dog.legs[2].height = 250-h;
                // dog.legs[3].height = 250-h;
                // UART_Print("%f\n", h);

                float h = (CHANNEL_HEIGHT - 200) / 1600.0f * maxH; // 设置狗腿步高
                dog.legs[0].H = h;
                dog.legs[1].H = h;
                dog.legs[2].H = h;
                dog.legs[3].H = h;

                /* trot */
                if (FSM.currentState != TROTING)
                {
                    FSM_SetState(TROTING);
                }
            }
            else
            {
                /************************************ 站立 *************************************/
                if (FSM.currentState != FIXEDSTAND)
                {
                    FSM_SetState(FIXEDSTAND);
                    UART_Print("stand\n");
                }
            }
        }
        else // B上拉趴下
        {
            /************************************ 趴下 *************************************/
            if (FSM.currentState != PASSIVE)
            {
                FSM_SetState(PASSIVE);
                UART_Print("passive\n");
            }
        }
    }
    else // F上拉复位
    {
        /************************************ 复位 *************************************/
        if (isReset)
        {
            HAL_NVIC_SystemReset();
        }
    }
}

inline void Remote_Init()
{
    SBUS_Init(Remote_UART_Callback);
}
