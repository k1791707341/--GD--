; GD32F30x_CL Keil MDK startup (generated from GigaDevice DFP 2.2.1 vector table)
Stack_Size      EQU     0x00000400
                AREA    STACK, NOINIT, READWRITE, ALIGN=3
Stack_Mem       SPACE   Stack_Size
__initial_sp
Heap_Size       EQU     0x00000200
                AREA    HEAP, NOINIT, READWRITE, ALIGN=3
__heap_base
Heap_Mem        SPACE   Heap_Size
__heap_limit

                PRESERVE8
                THUMB
                AREA    RESET, DATA, READONLY
                EXPORT  __Vectors
                EXPORT  __Vectors_End
                EXPORT  __Vectors_Size
__Vectors       DCD     __initial_sp
                DCD     Reset_Handler
                DCD     NMI_Handler
                DCD     HardFault_Handler
                DCD     MemManage_Handler
                DCD     BusFault_Handler
                DCD     UsageFault_Handler
                DCD     0
                DCD     0
                DCD     0
                DCD     0
                DCD     SVC_Handler
                DCD     DebugMon_Handler
                DCD     0
                DCD     PendSV_Handler
                DCD     SysTick_Handler
                DCD     WWDGT_IRQHandler
                DCD     LVD_IRQHandler
                DCD     TAMPER_IRQHandler
                DCD     RTC_IRQHandler
                DCD     FMC_IRQHandler
                DCD     RCU_CTC_IRQHandler
                DCD     EXTI0_IRQHandler
                DCD     EXTI1_IRQHandler
                DCD     EXTI2_IRQHandler
                DCD     EXTI3_IRQHandler
                DCD     EXTI4_IRQHandler
                DCD     DMA0_Channel0_IRQHandler
                DCD     DMA0_Channel1_IRQHandler
                DCD     DMA0_Channel2_IRQHandler
                DCD     DMA0_Channel3_IRQHandler
                DCD     DMA0_Channel4_IRQHandler
                DCD     DMA0_Channel5_IRQHandler
                DCD     DMA0_Channel6_IRQHandler
                DCD     ADC0_1_IRQHandler
                DCD     CAN0_TX_IRQHandler
                DCD     CAN0_RX0_IRQHandler
                DCD     CAN0_RX1_IRQHandler
                DCD     CAN0_EWMC_IRQHandler
                DCD     EXTI5_9_IRQHandler
                DCD     TIMER0_BRK_TIMER8_IRQHandler
                DCD     TIMER0_UP_TIMER9_IRQHandler
                DCD     TIMER0_TRG_CMT_TIMER10_IRQHandler
                DCD     TIMER0_Channel_IRQHandler
                DCD     TIMER1_IRQHandler
                DCD     TIMER2_IRQHandler
                DCD     TIMER3_IRQHandler
                DCD     I2C0_EV_IRQHandler
                DCD     I2C0_ER_IRQHandler
                DCD     I2C1_EV_IRQHandler
                DCD     I2C1_ER_IRQHandler
                DCD     SPI0_IRQHandler
                DCD     SPI1_IRQHandler
                DCD     USART0_IRQHandler
                DCD     USART1_IRQHandler
                DCD     USART2_IRQHandler
                DCD     EXTI10_15_IRQHandler
                DCD     RTC_Alarm_IRQHandler
                DCD     USBFS_WKUP_IRQHandler
                DCD     TIMER7_BRK_TIMER11_IRQHandler
                DCD     TIMER7_UP_TIMER12_IRQHandler
                DCD     TIMER7_TRG_CMT_TIMER13_IRQHandler
                DCD     TIMER7_Channel_IRQHandler
                DCD     0
                DCD     EXMC_IRQHandler
                DCD     0
                DCD     TIMER4_IRQHandler
                DCD     SPI2_IRQHandler
                DCD     UART3_IRQHandler
                DCD     UART4_IRQHandler
                DCD     TIMER5_IRQHandler
                DCD     TIMER6_IRQHandler
                DCD     DMA1_Channel0_IRQHandler
                DCD     DMA1_Channel1_IRQHandler
                DCD     DMA1_Channel2_IRQHandler
                DCD     DMA1_Channel3_IRQHandler
                DCD     DMA1_Channel4_IRQHandler
                DCD     ENET_IRQHandler
                DCD     ENET_WKUP_IRQHandler
                DCD     CAN1_TX_IRQHandler
                DCD     CAN1_RX0_IRQHandler
                DCD     CAN1_RX1_IRQHandler
                DCD     CAN1_EWMC_IRQHandler
                DCD     USBFS_IRQHandler
__Vectors_End
__Vectors_Size  EQU     __Vectors_End - __Vectors
                AREA    |.text|, CODE, READONLY
Reset_Handler   PROC
                EXPORT  Reset_Handler [WEAK]
                IMPORT  SystemInit
                IMPORT  __main
                LDR     R0, =SystemInit
                BLX     R0
                LDR     R0, =__main
                BX      R0
                ENDP
NMI_Handler    PROC
                EXPORT  NMI_Handler [WEAK]
                B       .
                ENDP
HardFault_Handler    PROC
                EXPORT  HardFault_Handler [WEAK]
                B       .
                ENDP
MemManage_Handler    PROC
                EXPORT  MemManage_Handler [WEAK]
                B       .
                ENDP
BusFault_Handler    PROC
                EXPORT  BusFault_Handler [WEAK]
                B       .
                ENDP
UsageFault_Handler    PROC
                EXPORT  UsageFault_Handler [WEAK]
                B       .
                ENDP
SVC_Handler    PROC
                EXPORT  SVC_Handler [WEAK]
                B       .
                ENDP
DebugMon_Handler    PROC
                EXPORT  DebugMon_Handler [WEAK]
                B       .
                ENDP
PendSV_Handler    PROC
                EXPORT  PendSV_Handler [WEAK]
                B       .
                ENDP
SysTick_Handler    PROC
                EXPORT  SysTick_Handler [WEAK]
                B       .
                ENDP
WWDGT_IRQHandler    PROC
                EXPORT  WWDGT_IRQHandler [WEAK]
                B       .
                ENDP
LVD_IRQHandler    PROC
                EXPORT  LVD_IRQHandler [WEAK]
                B       .
                ENDP
TAMPER_IRQHandler    PROC
                EXPORT  TAMPER_IRQHandler [WEAK]
                B       .
                ENDP
RTC_IRQHandler    PROC
                EXPORT  RTC_IRQHandler [WEAK]
                B       .
                ENDP
FMC_IRQHandler    PROC
                EXPORT  FMC_IRQHandler [WEAK]
                B       .
                ENDP
RCU_CTC_IRQHandler    PROC
                EXPORT  RCU_CTC_IRQHandler [WEAK]
                B       .
                ENDP
EXTI0_IRQHandler    PROC
                EXPORT  EXTI0_IRQHandler [WEAK]
                B       .
                ENDP
EXTI1_IRQHandler    PROC
                EXPORT  EXTI1_IRQHandler [WEAK]
                B       .
                ENDP
EXTI2_IRQHandler    PROC
                EXPORT  EXTI2_IRQHandler [WEAK]
                B       .
                ENDP
EXTI3_IRQHandler    PROC
                EXPORT  EXTI3_IRQHandler [WEAK]
                B       .
                ENDP
EXTI4_IRQHandler    PROC
                EXPORT  EXTI4_IRQHandler [WEAK]
                B       .
                ENDP
DMA0_Channel0_IRQHandler    PROC
                EXPORT  DMA0_Channel0_IRQHandler [WEAK]
                B       .
                ENDP
DMA0_Channel1_IRQHandler    PROC
                EXPORT  DMA0_Channel1_IRQHandler [WEAK]
                B       .
                ENDP
DMA0_Channel2_IRQHandler    PROC
                EXPORT  DMA0_Channel2_IRQHandler [WEAK]
                B       .
                ENDP
DMA0_Channel3_IRQHandler    PROC
                EXPORT  DMA0_Channel3_IRQHandler [WEAK]
                B       .
                ENDP
DMA0_Channel4_IRQHandler    PROC
                EXPORT  DMA0_Channel4_IRQHandler [WEAK]
                B       .
                ENDP
DMA0_Channel5_IRQHandler    PROC
                EXPORT  DMA0_Channel5_IRQHandler [WEAK]
                B       .
                ENDP
DMA0_Channel6_IRQHandler    PROC
                EXPORT  DMA0_Channel6_IRQHandler [WEAK]
                B       .
                ENDP
ADC0_1_IRQHandler    PROC
                EXPORT  ADC0_1_IRQHandler [WEAK]
                B       .
                ENDP
CAN0_TX_IRQHandler    PROC
                EXPORT  CAN0_TX_IRQHandler [WEAK]
                B       .
                ENDP
CAN0_RX0_IRQHandler    PROC
                EXPORT  CAN0_RX0_IRQHandler [WEAK]
                B       .
                ENDP
CAN0_RX1_IRQHandler    PROC
                EXPORT  CAN0_RX1_IRQHandler [WEAK]
                B       .
                ENDP
CAN0_EWMC_IRQHandler    PROC
                EXPORT  CAN0_EWMC_IRQHandler [WEAK]
                B       .
                ENDP
EXTI5_9_IRQHandler    PROC
                EXPORT  EXTI5_9_IRQHandler [WEAK]
                B       .
                ENDP
TIMER0_BRK_TIMER8_IRQHandler    PROC
                EXPORT  TIMER0_BRK_TIMER8_IRQHandler [WEAK]
                B       .
                ENDP
TIMER0_UP_TIMER9_IRQHandler    PROC
                EXPORT  TIMER0_UP_TIMER9_IRQHandler [WEAK]
                B       .
                ENDP
TIMER0_TRG_CMT_TIMER10_IRQHandler    PROC
                EXPORT  TIMER0_TRG_CMT_TIMER10_IRQHandler [WEAK]
                B       .
                ENDP
TIMER0_Channel_IRQHandler    PROC
                EXPORT  TIMER0_Channel_IRQHandler [WEAK]
                B       .
                ENDP
TIMER1_IRQHandler    PROC
                EXPORT  TIMER1_IRQHandler [WEAK]
                B       .
                ENDP
TIMER2_IRQHandler    PROC
                EXPORT  TIMER2_IRQHandler [WEAK]
                B       .
                ENDP
TIMER3_IRQHandler    PROC
                EXPORT  TIMER3_IRQHandler [WEAK]
                B       .
                ENDP
I2C0_EV_IRQHandler    PROC
                EXPORT  I2C0_EV_IRQHandler [WEAK]
                B       .
                ENDP
I2C0_ER_IRQHandler    PROC
                EXPORT  I2C0_ER_IRQHandler [WEAK]
                B       .
                ENDP
I2C1_EV_IRQHandler    PROC
                EXPORT  I2C1_EV_IRQHandler [WEAK]
                B       .
                ENDP
I2C1_ER_IRQHandler    PROC
                EXPORT  I2C1_ER_IRQHandler [WEAK]
                B       .
                ENDP
SPI0_IRQHandler    PROC
                EXPORT  SPI0_IRQHandler [WEAK]
                B       .
                ENDP
SPI1_IRQHandler    PROC
                EXPORT  SPI1_IRQHandler [WEAK]
                B       .
                ENDP
USART0_IRQHandler    PROC
                EXPORT  USART0_IRQHandler [WEAK]
                B       .
                ENDP
USART1_IRQHandler    PROC
                EXPORT  USART1_IRQHandler [WEAK]
                B       .
                ENDP
USART2_IRQHandler    PROC
                EXPORT  USART2_IRQHandler [WEAK]
                B       .
                ENDP
EXTI10_15_IRQHandler    PROC
                EXPORT  EXTI10_15_IRQHandler [WEAK]
                B       .
                ENDP
RTC_Alarm_IRQHandler    PROC
                EXPORT  RTC_Alarm_IRQHandler [WEAK]
                B       .
                ENDP
USBFS_WKUP_IRQHandler    PROC
                EXPORT  USBFS_WKUP_IRQHandler [WEAK]
                B       .
                ENDP
TIMER7_BRK_TIMER11_IRQHandler    PROC
                EXPORT  TIMER7_BRK_TIMER11_IRQHandler [WEAK]
                B       .
                ENDP
TIMER7_UP_TIMER12_IRQHandler    PROC
                EXPORT  TIMER7_UP_TIMER12_IRQHandler [WEAK]
                B       .
                ENDP
TIMER7_TRG_CMT_TIMER13_IRQHandler    PROC
                EXPORT  TIMER7_TRG_CMT_TIMER13_IRQHandler [WEAK]
                B       .
                ENDP
TIMER7_Channel_IRQHandler    PROC
                EXPORT  TIMER7_Channel_IRQHandler [WEAK]
                B       .
                ENDP
EXMC_IRQHandler    PROC
                EXPORT  EXMC_IRQHandler [WEAK]
                B       .
                ENDP
TIMER4_IRQHandler    PROC
                EXPORT  TIMER4_IRQHandler [WEAK]
                B       .
                ENDP
SPI2_IRQHandler    PROC
                EXPORT  SPI2_IRQHandler [WEAK]
                B       .
                ENDP
UART3_IRQHandler    PROC
                EXPORT  UART3_IRQHandler [WEAK]
                B       .
                ENDP
UART4_IRQHandler    PROC
                EXPORT  UART4_IRQHandler [WEAK]
                B       .
                ENDP
TIMER5_IRQHandler    PROC
                EXPORT  TIMER5_IRQHandler [WEAK]
                B       .
                ENDP
TIMER6_IRQHandler    PROC
                EXPORT  TIMER6_IRQHandler [WEAK]
                B       .
                ENDP
DMA1_Channel0_IRQHandler    PROC
                EXPORT  DMA1_Channel0_IRQHandler [WEAK]
                B       .
                ENDP
DMA1_Channel1_IRQHandler    PROC
                EXPORT  DMA1_Channel1_IRQHandler [WEAK]
                B       .
                ENDP
DMA1_Channel2_IRQHandler    PROC
                EXPORT  DMA1_Channel2_IRQHandler [WEAK]
                B       .
                ENDP
DMA1_Channel3_IRQHandler    PROC
                EXPORT  DMA1_Channel3_IRQHandler [WEAK]
                B       .
                ENDP
DMA1_Channel4_IRQHandler    PROC
                EXPORT  DMA1_Channel4_IRQHandler [WEAK]
                B       .
                ENDP
ENET_IRQHandler    PROC
                EXPORT  ENET_IRQHandler [WEAK]
                B       .
                ENDP
ENET_WKUP_IRQHandler    PROC
                EXPORT  ENET_WKUP_IRQHandler [WEAK]
                B       .
                ENDP
CAN1_TX_IRQHandler    PROC
                EXPORT  CAN1_TX_IRQHandler [WEAK]
                B       .
                ENDP
CAN1_RX0_IRQHandler    PROC
                EXPORT  CAN1_RX0_IRQHandler [WEAK]
                B       .
                ENDP
CAN1_RX1_IRQHandler    PROC
                EXPORT  CAN1_RX1_IRQHandler [WEAK]
                B       .
                ENDP
CAN1_EWMC_IRQHandler    PROC
                EXPORT  CAN1_EWMC_IRQHandler [WEAK]
                B       .
                ENDP
USBFS_IRQHandler    PROC
                EXPORT  USBFS_IRQHandler [WEAK]
                B       .
                ENDP
                ALIGN
                IF      :DEF:__MICROLIB
                EXPORT  __initial_sp
                EXPORT  __heap_base
                EXPORT  __heap_limit
                ELSE
                IMPORT  __use_two_region_memory
                EXPORT  __user_initial_stackheap
__user_initial_stackheap PROC
                LDR     R0, =  Heap_Mem
                LDR     R1, =(Stack_Mem + Stack_Size)
                LDR     R2, = (Heap_Mem +  Heap_Size)
                LDR     R3, = Stack_Mem
                BX      LR
                ENDP
                ALIGN
                ENDIF
                END
