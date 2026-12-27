/*
 * startup_stm32f407.s — 启动文件（GNU as，Cortex-M4F）
 *
 * 做了四件事：向量表、开 FPU、.data 搬运 + .bss 清零、跳 main。
 */
    .syntax unified
    .cpu cortex-m4
    .fpu fpv4-sp-d16
    .thumb

    .global g_pfnVectors
    .global Reset_Handler
    .global Default_Handler

/* 向量表 ---------------------------------------------------------------- */
    .section .isr_vector,"a",%progbits
    .type g_pfnVectors, %object
g_pfnVectors:
    .word _estack
    .word Reset_Handler
    .word NMI_Handler
    .word HardFault_Handler
    .word MemManage_Handler
    .word BusFault_Handler
    .word UsageFault_Handler
    .word 0
    .word 0
    .word 0
    .word 0
    .word SVC_Handler
    .word DebugMon_Handler
    .word 0
    .word PendSV_Handler
    .word SysTick_Handler
    /* 外部中断 0..81 */
    .word WWDG_IRQHandler                /* 0  */
    .word PVD_IRQHandler                 /* 1  */
    .word TAMP_STAMP_IRQHandler          /* 2  */
    .word RTC_WKUP_IRQHandler            /* 3  */
    .word FLASH_IRQHandler               /* 4  */
    .word RCC_IRQHandler                 /* 5  */
    .word EXTI0_IRQHandler               /* 6  */
    .word EXTI1_IRQHandler               /* 7  */
    .word EXTI2_IRQHandler               /* 8  */
    .word EXTI3_IRQHandler               /* 9  */
    .word EXTI4_IRQHandler               /* 10 */
    .word DMA1_Stream0_IRQHandler        /* 11 */
    .word DMA1_Stream1_IRQHandler        /* 12 */
    .word DMA1_Stream2_IRQHandler        /* 13 */
    .word DMA1_Stream3_IRQHandler        /* 14 */
    .word DMA1_Stream4_IRQHandler        /* 15 */
    .word DMA1_Stream5_IRQHandler        /* 16 */
    .word DMA1_Stream6_IRQHandler        /* 17 */
    .word ADC_IRQHandler                 /* 18 */
    .word CAN1_TX_IRQHandler             /* 19 */
    .word CAN1_RX0_IRQHandler            /* 20 */
    .word CAN1_RX1_IRQHandler            /* 21 */
    .word CAN1_SCE_IRQHandler            /* 22 */
    .word EXTI9_5_IRQHandler             /* 23 */
    .word TIM1_BRK_TIM9_IRQHandler       /* 24 */
    .word TIM1_UP_TIM10_IRQHandler       /* 25 */
    .word TIM1_TRG_COM_TIM11_IRQHandler  /* 26 */
    .word TIM1_CC_IRQHandler             /* 27 */
    .word TIM2_IRQHandler                /* 28 */
    .word TIM3_IRQHandler                /* 29 */
    .word TIM4_IRQHandler                /* 30 */
    .word I2C1_EV_IRQHandler             /* 31 */
    .word I2C1_ER_IRQHandler             /* 32 */
    .word I2C2_EV_IRQHandler             /* 33 */
    .word I2C2_ER_IRQHandler             /* 34 */
    .word SPI1_IRQHandler                /* 35 */
    .word SPI2_IRQHandler                /* 36 */
    .word USART1_IRQHandler              /* 37 */
    .word USART2_IRQHandler              /* 38 */
    .word USART3_IRQHandler              /* 39 */
    .word EXTI15_10_IRQHandler           /* 40 */
    .word RTC_Alarm_IRQHandler           /* 41 */
    .word OTG_FS_WKUP_IRQHandler         /* 42 */
    .word TIM8_BRK_TIM12_IRQHandler      /* 43 */
    .word TIM8_UP_TIM13_IRQHandler       /* 44 */
    .word TIM8_TRG_COM_TIM14_IRQHandler  /* 45 */
    .word TIM8_CC_IRQHandler             /* 46 */
    .word DMA1_Stream7_IRQHandler        /* 47 */
    .word FSMC_IRQHandler                /* 48 */
    .word SDIO_IRQHandler                /* 49 */
    .word TIM5_IRQHandler                /* 50 */
    .word SPI3_IRQHandler                /* 51 */
    .word UART4_IRQHandler               /* 52 */
    .word UART5_IRQHandler               /* 53 */
    .word TIM6_DAC_IRQHandler            /* 54 */
    .word TIM7_IRQHandler                /* 55 */
    .word DMA2_Stream0_IRQHandler        /* 56 */
    .word DMA2_Stream1_IRQHandler        /* 57 */
    .word DMA2_Stream2_IRQHandler        /* 58 */
    .word DMA2_Stream3_IRQHandler        /* 59 */
    .word DMA2_Stream4_IRQHandler        /* 60 */
    .word ETH_IRQHandler                 /* 61 */
    .word ETH_WKUP_IRQHandler            /* 62 */
    .word CAN2_TX_IRQHandler             /* 63 */
    .word CAN2_RX0_IRQHandler            /* 64 */
    .word CAN2_RX1_IRQHandler            /* 65 */
    .word CAN2_SCE_IRQHandler            /* 66 */
    .word OTG_FS_IRQHandler              /* 67 */
    .word DMA2_Stream5_IRQHandler        /* 68 */
    .word DMA2_Stream6_IRQHandler        /* 69 */
    .word DMA2_Stream7_IRQHandler        /* 70 */
    .word USART6_IRQHandler              /* 71 */
    .word I2C3_EV_IRQHandler             /* 72 */
    .word I2C3_ER_IRQHandler             /* 73 */
    .word OTG_HS_EP1_OUT_IRQHandler      /* 74 */
    .word OTG_HS_EP1_IN_IRQHandler       /* 75 */
    .word OTG_HS_WKUP_IRQHandler         /* 76 */
    .word OTG_HS_IRQHandler              /* 77 */
    .word DCMI_IRQHandler                /* 78 */
    .word CRYP_IRQHandler                /* 79 */
    .word HASH_RNG_IRQHandler            /* 80 */
    .word FPU_IRQHandler                 /* 81 */

    .size g_pfnVectors, .-g_pfnVectors

/* 复位入口 -------------------------------------------------------------- */
    .section .text.Reset_Handler
    .weak Reset_Handler
    .type Reset_Handler, %function
Reset_Handler:
    /* 打开 FPU：CP10/CP11 全访问，否则硬浮点指令直接 HardFault */
    ldr r0, =0xE000ED88
    ldr r1, [r0]
    orr r1, r1, #(0xF << 20)
    str r1, [r0]
    dsb
    isb

    /* 搬 .data（FLASH -> RAM） */
    ldr r0, =_sidata
    ldr r1, =_sdata
    ldr r2, =_edata
1:  cmp r1, r2
    bhs 2f
    ldr r3, [r0], #4
    str r3, [r1], #4
    b 1b
2:
    /* 清 .bss */
    ldr r0, =_sbss
    ldr r1, =_ebss
    movs r3, #0
3:  cmp r0, r1
    bhs 4f
    str r3, [r0], #4
    b 3b
4:
    bl main
5:  b 5b

    .size Reset_Handler, .-Reset_Handler

/* 默认异常处理：死循环，调试时在这里下断点能找到是谁触发的 ------------- */
    .section .text.Default_Handler,"ax",%progbits
    .type Default_Handler, %function
Default_Handler:
    b Default_Handler
    .size Default_Handler, .-Default_Handler

/* 所有未实现的向量都弱链接到 Default_Handler --------------------------- */
    .macro WEAK_ALIAS name
    .weak \name
    .thumb_set \name, Default_Handler
    .endm

    WEAK_ALIAS NMI_Handler
    WEAK_ALIAS HardFault_Handler
    WEAK_ALIAS MemManage_Handler
    WEAK_ALIAS BusFault_Handler
    WEAK_ALIAS UsageFault_Handler
    WEAK_ALIAS SVC_Handler
    WEAK_ALIAS DebugMon_Handler
    WEAK_ALIAS PendSV_Handler
    WEAK_ALIAS SysTick_Handler
    WEAK_ALIAS WWDG_IRQHandler
    WEAK_ALIAS PVD_IRQHandler
    WEAK_ALIAS TAMP_STAMP_IRQHandler
    WEAK_ALIAS RTC_WKUP_IRQHandler
    WEAK_ALIAS FLASH_IRQHandler
    WEAK_ALIAS RCC_IRQHandler
    WEAK_ALIAS EXTI0_IRQHandler
    WEAK_ALIAS EXTI1_IRQHandler
    WEAK_ALIAS EXTI2_IRQHandler
    WEAK_ALIAS EXTI3_IRQHandler
    WEAK_ALIAS EXTI4_IRQHandler
    WEAK_ALIAS DMA1_Stream0_IRQHandler
    WEAK_ALIAS DMA1_Stream1_IRQHandler
    WEAK_ALIAS DMA1_Stream2_IRQHandler
    WEAK_ALIAS DMA1_Stream3_IRQHandler
    WEAK_ALIAS DMA1_Stream4_IRQHandler
    WEAK_ALIAS DMA1_Stream5_IRQHandler
    WEAK_ALIAS DMA1_Stream6_IRQHandler
    WEAK_ALIAS ADC_IRQHandler
    WEAK_ALIAS CAN1_TX_IRQHandler
    WEAK_ALIAS CAN1_RX0_IRQHandler
    WEAK_ALIAS CAN1_RX1_IRQHandler
    WEAK_ALIAS CAN1_SCE_IRQHandler
    WEAK_ALIAS EXTI9_5_IRQHandler
    WEAK_ALIAS TIM1_BRK_TIM9_IRQHandler
    WEAK_ALIAS TIM1_UP_TIM10_IRQHandler
    WEAK_ALIAS TIM1_TRG_COM_TIM11_IRQHandler
    WEAK_ALIAS TIM1_CC_IRQHandler
    WEAK_ALIAS TIM2_IRQHandler
    WEAK_ALIAS TIM3_IRQHandler
    WEAK_ALIAS TIM4_IRQHandler
    WEAK_ALIAS I2C1_EV_IRQHandler
    WEAK_ALIAS I2C1_ER_IRQHandler
    WEAK_ALIAS I2C2_EV_IRQHandler
    WEAK_ALIAS I2C2_ER_IRQHandler
    WEAK_ALIAS SPI1_IRQHandler
    WEAK_ALIAS SPI2_IRQHandler
    WEAK_ALIAS USART1_IRQHandler
    WEAK_ALIAS USART2_IRQHandler
    WEAK_ALIAS USART3_IRQHandler
    WEAK_ALIAS EXTI15_10_IRQHandler
    WEAK_ALIAS RTC_Alarm_IRQHandler
    WEAK_ALIAS OTG_FS_WKUP_IRQHandler
    WEAK_ALIAS TIM8_BRK_TIM12_IRQHandler
    WEAK_ALIAS TIM8_UP_TIM13_IRQHandler
    WEAK_ALIAS TIM8_TRG_COM_TIM14_IRQHandler
    WEAK_ALIAS TIM8_CC_IRQHandler
    WEAK_ALIAS DMA1_Stream7_IRQHandler
    WEAK_ALIAS FSMC_IRQHandler
    WEAK_ALIAS SDIO_IRQHandler
    WEAK_ALIAS TIM5_IRQHandler
    WEAK_ALIAS SPI3_IRQHandler
    WEAK_ALIAS UART4_IRQHandler
    WEAK_ALIAS UART5_IRQHandler
    WEAK_ALIAS TIM6_DAC_IRQHandler
    WEAK_ALIAS TIM7_IRQHandler
    WEAK_ALIAS DMA2_Stream0_IRQHandler
    WEAK_ALIAS DMA2_Stream1_IRQHandler
    WEAK_ALIAS DMA2_Stream2_IRQHandler
    WEAK_ALIAS DMA2_Stream3_IRQHandler
    WEAK_ALIAS DMA2_Stream4_IRQHandler
    WEAK_ALIAS ETH_IRQHandler
    WEAK_ALIAS ETH_WKUP_IRQHandler
    WEAK_ALIAS CAN2_TX_IRQHandler
    WEAK_ALIAS CAN2_RX0_IRQHandler
    WEAK_ALIAS CAN2_RX1_IRQHandler
    WEAK_ALIAS CAN2_SCE_IRQHandler
    WEAK_ALIAS OTG_FS_IRQHandler
    WEAK_ALIAS DMA2_Stream5_IRQHandler
    WEAK_ALIAS DMA2_Stream6_IRQHandler
    WEAK_ALIAS DMA2_Stream7_IRQHandler
    WEAK_ALIAS USART6_IRQHandler
    WEAK_ALIAS I2C3_EV_IRQHandler
    WEAK_ALIAS I2C3_ER_IRQHandler
    WEAK_ALIAS OTG_HS_EP1_OUT_IRQHandler
    WEAK_ALIAS OTG_HS_EP1_IN_IRQHandler
    WEAK_ALIAS OTG_HS_WKUP_IRQHandler
    WEAK_ALIAS OTG_HS_IRQHandler
    WEAK_ALIAS DCMI_IRQHandler
    WEAK_ALIAS CRYP_IRQHandler
    WEAK_ALIAS HASH_RNG_IRQHandler
    WEAK_ALIAS FPU_IRQHandler
