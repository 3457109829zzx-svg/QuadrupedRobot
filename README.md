# 马术四足机器人 —— ROBOCON 2023

## 项目简介

本项目为 **2023 年全国大学生机器人大赛 (ROBOCON)** 参赛作品，设计并制作一台四足仿生机器人，通过有限状态机 (FSM) 与虚拟模型控制 (VMC) 实现多种运动步态，由 SBUS 遥控器操控完成竞速、跳跃等马术比赛任务。

- **主控芯片**：STM32F407IGHx (Cortex-M4, 168MHz)
- **开发环境**：STM32CubeMX + GCC ARM
- **构建系统**：Makefile
- **固件库**：HAL 库
- **编程语言**：C

## 硬件架构

```
┌─────────────────────────────────────────────────────┐
│                  STM32F407IGHx                        │
│                                                       │
│  ┌──────────┐ ┌──────────┐ ┌──────────────────────┐ │
│  │ CAN1/2   │ │ USART1/3/6│ │ TIM2/3 (PWM基时)    │ │
│  │ 8×HT03电机│ │ 串口/遥控 │ │ 定时器               │ │
│  └──────────┘ └──────────┘ └──────────────────────┘ │
│  ┌──────────┐ ┌──────────┐ ┌──────────────────────┐ │
│  │ DMA      │ │ GPIO     │ │ 168MHz PLL           │ │
│  │ 数据传输  │ │ 外部中断  │ │ HSE + PLL            │ │
│  └──────────┘ └──────────┘ └──────────────────────┘ │
└─────────────────────────────────────────────────────┘
```

### 传感器与执行器

| 外设 | 型号/协议 | 功能 |
|------|----------|------|
| 关节电机 | HT03 ×8 | CAN 总线控制，每个半腿 1 个，共 4 条腿 |
| 遥控器 | SBUS 协议 | 16 通道遥控，控制步态切换与运动参数 |
| 串口 | USART1 | 调试打印输出 |

### 机械结构

- **四足构型**：每条腿 2 自由度（髋关节 + 膝关节），共 8 个 HT03 无刷电机
- **腿参数**：L1 = 150mm（大腿），L2 = 300mm（小腿），L3 = 330mm（足端）
- **电机通信**：CAN 总线，CAN1 (ID 3-6)、CAN2 (ID 1,2,7,8)

## 软件架构

```
┌──────────────────────────────────────────┐
│              应用层                        │
│   FSM 状态机 (14 种运动状态)               │
│   遥控指令解析 + 步态切换                  │
├──────────────────────────────────────────┤
│              运动控制层                     │
│   Dog: 四足协调 / 相位计算 / 步态规划       │
│   Leg: 单腿摆线轨迹 / 关节角度控制          │
│   VMC: 虚拟模型控制 / 运动学正逆解          │
│        Jacobian矩阵 / 力-力矩映射           │
├──────────────────────────────────────────┤
│              驱动层                        │
│   HT03_Driver: CAN电机位置/速度/力矩控制    │
│   SBUS: 遥控协议解析 (9位数据, 100kbps)     │
│   BSP: CAN/UART/GPIO/TIM 中断绑定框架      │
├──────────────────────────────────────────┤
│              硬件抽象层                     │
│   STM32F4 HAL (CAN/USART/TIM/DMA/GPIO)    │
└──────────────────────────────────────────┘
```

### 目录结构

```
├── Core/                        # CubeMX 生成的外设初始化
│   ├── Inc/                     # can.h, tim.h, usart.h, gpio.h, dma.h
│   └── Src/                     # main.c, 外设配置, 中断服务函数
├── Dog/
│   ├── Inc/                     # Dog.h, Leg.h, Global.h, vmc.h, Remote.h
│   └── Src/                     # Dog.c, Leg.c, vmc.c, Remote.c
├── FSM/
│   ├── Inc/                     # FSM.h, 各状态头文件
│   └── Src/                     # FSM.c, 14 个状态实现
├── BSP/
│   ├── BSP.c/h                  # 外设中断回调绑定框架
│   ├── HT03_Driver.c/h          # HT03 电机 CAN 驱动
│   └── SBUS.c/h                 # SBUS 遥控协议
├── Tools/
│   └── myMath.c/h               # 数学工具库
├── Drivers/                     # STM32F4 HAL 库 + CMSIS
├── doc/                         # 设计文档 (mind.drawio)
├── Makefile                     # GCC ARM 编译脚本
├── STM32F407IGHx_FLASH.ld      # 链接脚本
├── startup_stm32f407xx.s       # 启动文件
└── Dog.ioc                      # CubeMX 工程配置
```

## 控制算法

### 虚拟模型控制 (VMC)

每条腿采用 2 自由度平面模型，通过 Jacobian 矩阵实现工作空间与关节空间的映射：

```
        髋关节 (α)
         \
          \  L1 (大腿)
           \
            O─── 膝关节 (β)
             \
              \  L2 (小腿)
               \
                O  足端 (x, z)
```

- **正运动学**：由关节角度 (α, β) 计算足端位置 (x, z)
- **逆运动学**：由目标足端位置 (x, z) 反算关节角度
- **Jacobian 矩阵**：映射关节角速度 ↔ 足端线速度
- **力映射**：足端接触力 ↔ 关节力矩

```c
// 逆运动学求解
void state_inv_solution(VMC_t *in, float x, float z, float *sita1, float *sita2);

// 关节角速度到足端速度
void cal_omega(VMC_t *in, float Vx, float Vz, float *alphaW, float *betaW);

// 足端力到关节力矩
void cal_torque(VMC_t *in, float forceX, float forceZ, float *torqueX, float *torqueZ);
```

### 摆线足端轨迹

采用**摆线方程**生成平滑的足端运动轨迹，分为支撑相 (Stance) 与摆动相 (Swing)：

```
足端轨迹（侧面视图）：
          ___             ← 摆动相 (swing)：足端离地画弧
         /   \
        /     \
______ /       \______   ← 支撑相 (stance)：足端着地推离

← 身体前进方向
```

- **步态参数**：周期 (period)、支撑比 (stanceRatio)、步高 (H)、步长 (S)
- **Trot 对角步态**：对角腿同相 (0-2, 1-3)，占空比 55%

### 有限状态机 (FSM)

14 种运动状态，遥控器切换：

| 状态 | 功能 |
|------|------|
| PASSIVE (1) | 阻尼模式，电机无力矩 |
| FALL (2) | 卧倒姿态 |
| FIXEDSTAND (3) | 固定站立 |
| FREESTAND (4) | 自由站立（柔顺） |
| TROTING (5) | 对角小跑步态 |
| WALKING (6) | 行走步态 |
| JUMP / JUMP2 (7-8) | 原地跳跃 |
| JUMPL / JUMPL2 (9-10) | 左倾跳跃 |
| JUMPR / JUMPR2 (11-12) | 右倾跳跃 |
| catJUMP / catJUMP2 (13-14) | 猫跳（蓄力爆发跳跃） |

```c
typedef struct {
    FSMMode_e mode;
    FSMState_e currentState;
    FSMState_e nextState;
    void (*enter)(void);  // 进入状态回调
    void (*run)(void);    // 执行状态回调
    void (*exit)(void);   // 退出状态回调
} FSM_t;
```

## 快速开始

### 环境要求

- **编译器**：ARM GNU Toolchain (`arm-none-eabi-gcc`)
- **构建**：make
- **烧录工具**：ST-Link / J-Link + OpenOCD
- **CubeMX**：STM32CubeMX 6.x（修改外设配置）

### 编译与烧录

```bash
# 编译
cd Dog
make clean
make

# 烧录 (ST-Link)
make flash

# 烧录 (OpenOCD)
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "program build/Dog.elf verify reset exit"
```

### 硬件接线

| STM32 外设 | 引脚 | 连接设备 |
|-----------|------|---------|
| CAN1 | PD0/PD1 | HT03 电机 #3, #4, #5, #6 |
| CAN2 | PB5/PB6 | HT03 电机 #1, #2, #7, #8 |
| USART1 | PA9/PA10 | 调试串口 (PRINT_UART) |
| USART3 | PB10/PB11 | SBUS 遥控接收机 (100kbps, 9-bit) |
| USART6 | PC6/PC7 | 预留串口 |
| TIM2 | — | 全局时间基准定时器 |

### 遥控操作

SBUS 遥控器 16 通道：
- 左摇杆：步频/周期调节 (throttle)
- 右摇杆：身体高度 + 前倾角
- 开关/拨轮：步态切换 (FSM 状态机)

## 团队贡献

本项目由 ROBOCON 参赛团队协作完成，涵盖机械结构设计、嵌入式软件开发、运动控制算法及调试优化。

## 许可证

本项目仅用于学术竞赛与学习交流目的。

---

*比赛时间：2023 年 · 全国大学生机器人大赛 ROBOCON*
