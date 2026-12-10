/**
 ******************************************************************************
 * @file    stm32f10x.h
 * @brief   STM32F10x Standard Peripheral Library (SPL-compatible) core header.
 *          Register maps, bit definitions and device header aggregation.
 *
 *          This project uses the classic ST Standard Peripheral Library
 *          programming model (RCC_APB2PeriphClockCmd / GPIO_Init /
 *          TIM_OCInit / EXTI_Init / NVIC_Init / FSMC_NORSRAMInit ...).
 ******************************************************************************
 */
#ifndef __STM32F10X_H
#define __STM32F10X_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stddef.h>

/* --------------------------------- types -------------------------------- */
typedef enum {DISABLE = 0, ENABLE = !DISABLE} FunctionalState;
typedef enum {RESET = 0, SET = !RESET} FlagStatus, ITStatus;
typedef enum {ERROR = 0, SUCCESS = !ERROR} ErrorStatus;

#define IS_FUNCTIONAL_STATE(STATE) (((STATE) == DISABLE) || ((STATE) == ENABLE))

/* ------------------------------ base addresses --------------------------- */
#define FLASH_MEM_BASE   ((uint32_t)0x08000000UL)
#define SRAM_BASE        ((uint32_t)0x20000000UL)
#define PERIPH_BASE      ((uint32_t)0x40000000UL)
#define APB1PERIPH_BASE  PERIPH_BASE
#define APB2PERIPH_BASE  (PERIPH_BASE + 0x00010000UL)
#define AHBPERIPH_BASE   (PERIPH_BASE + 0x00020000UL)

#define AFIO_BASE        (APB2PERIPH_BASE + 0x00000000UL) /* 0x40010000 */
#define EXTI_BASE        (APB2PERIPH_BASE + 0x00000400UL) /* 0x40010400 */
#define GPIOA_BASE       (APB2PERIPH_BASE + 0x00000800UL) /* 0x40010800 */
#define GPIOB_BASE       (APB2PERIPH_BASE + 0x00000C00UL) /* 0x40010C00 */
#define GPIOC_BASE       (APB2PERIPH_BASE + 0x00001000UL) /* 0x40011000 */
#define GPIOD_BASE       (APB2PERIPH_BASE + 0x00001400UL) /* 0x40011400 */
#define GPIOE_BASE       (APB2PERIPH_BASE + 0x00001800UL) /* 0x40011800 */
#define GPIOF_BASE       (APB2PERIPH_BASE + 0x00001C00UL) /* 0x40011C00 */
#define GPIOG_BASE       (APB2PERIPH_BASE + 0x00002000UL) /* 0x40012000 */
#define FLASH_REG_BASE   (APB2PERIPH_BASE + 0x00012000UL) /* 0x40022000 */

#define TIM2_BASE        (APB1PERIPH_BASE + 0x00000000UL) /* 0x40000000 */
#define TIM3_BASE        (APB1PERIPH_BASE + 0x00000400UL) /* 0x40000400 */
#define TIM4_BASE        (APB1PERIPH_BASE + 0x00000800UL) /* 0x40000800 */
#define TIM5_BASE        (APB1PERIPH_BASE + 0x00000C00UL) /* 0x40000C00 */

#define RCC_BASE         (AHBPERIPH_BASE + 0x00001000UL)  /* 0x40021000 */
#define FSMC_BASE        ((uint32_t)0xA0000000UL)

/* -------------------------------- registers ----------------------------- */
typedef struct {
    volatile uint32_t CR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t APB2RSTR;
    volatile uint32_t APB1RSTR;
    volatile uint32_t AHBENR;
    volatile uint32_t APB2ENR;
    volatile uint32_t APB1ENR;
    volatile uint32_t BDCR;
    volatile uint32_t CSR;
} RCC_TypeDef;

typedef struct {
    volatile uint32_t CRL;
    volatile uint32_t CRH;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t BRR;
    volatile uint32_t LCKR;
} GPIO_TypeDef;

typedef struct {
    volatile uint32_t EVCR;
    volatile uint32_t MAPR;
    volatile uint32_t EXTICR[4];
    uint32_t          RESERVED0;
    volatile uint32_t MAPR2;
} AFIO_TypeDef;

typedef struct {
    volatile uint32_t IMR;
    volatile uint32_t EMR;
    volatile uint32_t RTSR;
    volatile uint32_t FTSR;
    volatile uint32_t SWIER;
    volatile uint32_t PR;
} EXTI_TypeDef;

typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SMCR;
    volatile uint32_t DIER;
    volatile uint32_t SR;
    volatile uint32_t EGR;
    volatile uint32_t CCMR1;
    volatile uint32_t CCMR2;
    volatile uint32_t CCER;
    volatile uint32_t CNT;
    volatile uint32_t PSC;
    volatile uint32_t ARR;
    volatile uint32_t RCR;
    volatile uint32_t CCR1;
    volatile uint32_t CCR2;
    volatile uint32_t CCR3;
    volatile uint32_t CCR4;
    volatile uint32_t BDTR;
    volatile uint32_t DCR;
    volatile uint32_t DMAR;
} TIM_TypeDef;

typedef struct {
    volatile uint32_t ACR;
    volatile uint32_t KEYR;
    volatile uint32_t OPTKEYR;
    volatile uint32_t SR;
    volatile uint32_t CR;
    volatile uint32_t AR;
    volatile uint32_t RESERVED;
    volatile uint32_t OBR;
    volatile uint32_t WRPR;
} FLASH_TypeDef;

typedef struct {
    volatile uint32_t BCR1;
    volatile uint32_t BTR1;
    volatile uint32_t BCR2;
    volatile uint32_t BTR2;
    volatile uint32_t BCR3;
    volatile uint32_t BTR3;
    volatile uint32_t BCR4;
    volatile uint32_t BTR4;
    uint32_t          RESERVED0[57];
    volatile uint32_t BWTR1;
    volatile uint32_t BWTR2;
    volatile uint32_t BWTR3;
    volatile uint32_t BWTR4;
} FSMC_TypeDef;

#define RCC      ((RCC_TypeDef *)RCC_BASE)
#define AFIO     ((AFIO_TypeDef *)AFIO_BASE)
#define EXTI     ((EXTI_TypeDef *)EXTI_BASE)
#define GPIOA    ((GPIO_TypeDef *)GPIOA_BASE)
#define GPIOB    ((GPIO_TypeDef *)GPIOB_BASE)
#define GPIOC    ((GPIO_TypeDef *)GPIOC_BASE)
#define GPIOD    ((GPIO_TypeDef *)GPIOD_BASE)
#define GPIOE    ((GPIO_TypeDef *)GPIOE_BASE)
#define GPIOF    ((GPIO_TypeDef *)GPIOF_BASE)
#define GPIOG    ((GPIO_TypeDef *)GPIOG_BASE)
#define TIM2     ((TIM_TypeDef *)TIM2_BASE)
#define TIM3     ((TIM_TypeDef *)TIM3_BASE)
#define TIM4     ((TIM_TypeDef *)TIM4_BASE)
#define TIM5     ((TIM_TypeDef *)TIM5_BASE)
#define FLASH    ((FLASH_TypeDef *)FLASH_REG_BASE)
#define FSMC     ((FSMC_TypeDef *)FSMC_BASE)

/* -------------------------------- GPIO pins ----------------------------- */
#define GPIO_Pin_0                 ((uint16_t)0x0001U)
#define GPIO_Pin_1                 ((uint16_t)0x0002U)
#define GPIO_Pin_2                 ((uint16_t)0x0004U)
#define GPIO_Pin_3                 ((uint16_t)0x0008U)
#define GPIO_Pin_4                 ((uint16_t)0x0010U)
#define GPIO_Pin_5                 ((uint16_t)0x0020U)
#define GPIO_Pin_6                 ((uint16_t)0x0040U)
#define GPIO_Pin_7                 ((uint16_t)0x0080U)
#define GPIO_Pin_8                 ((uint16_t)0x0100U)
#define GPIO_Pin_9                 ((uint16_t)0x0200U)
#define GPIO_Pin_10                ((uint16_t)0x0400U)
#define GPIO_Pin_11                ((uint16_t)0x0800U)
#define GPIO_Pin_12                ((uint16_t)0x1000U)
#define GPIO_Pin_13                ((uint16_t)0x2000U)
#define GPIO_Pin_14                ((uint16_t)0x4000U)
#define GPIO_Pin_15                ((uint16_t)0x8000U)
#define GPIO_Pin_All               ((uint16_t)0xFFFFU)

/* ---------------------------- RCC peripherals ---------------------------- */
#define RCC_APB2Periph_AFIO        ((uint32_t)0x00000001U)
#define RCC_APB2Periph_GPIOA       ((uint32_t)0x00000004U)
#define RCC_APB2Periph_GPIOB       ((uint32_t)0x00000008U)
#define RCC_APB2Periph_GPIOC       ((uint32_t)0x00000010U)
#define RCC_APB2Periph_GPIOD       ((uint32_t)0x00000020U)
#define RCC_APB2Periph_GPIOE       ((uint32_t)0x00000040U)
#define RCC_APB2Periph_GPIOF       ((uint32_t)0x00000080U)
#define RCC_APB2Periph_GPIOG       ((uint32_t)0x00000100U)
#define RCC_APB2Periph_ADC1        ((uint32_t)0x00000200U)
#define RCC_APB2Periph_TIM1        ((uint32_t)0x00000800U)
#define RCC_APB2Periph_SPI1        ((uint32_t)0x00001000U)
#define RCC_APB2Periph_USART1      ((uint32_t)0x00004000U)

#define RCC_APB1Periph_TIM2        ((uint32_t)0x00000001U)
#define RCC_APB1Periph_TIM3        ((uint32_t)0x00000002U)
#define RCC_APB1Periph_TIM4        ((uint32_t)0x00000004U)
#define RCC_APB1Periph_TIM5        ((uint32_t)0x00000008U)
#define RCC_APB1Periph_WWDG        ((uint32_t)0x00000800U)
#define RCC_APB1Periph_USART2      ((uint32_t)0x00020000U)
#define RCC_APB1Periph_USART3      ((uint32_t)0x00040000U)
#define RCC_APB1Periph_I2C1        ((uint32_t)0x00200000U)

#define RCC_AHBPeriph_DMA1         ((uint32_t)0x00000001U)
#define RCC_AHBPeriph_DMA2         ((uint32_t)0x00000002U)
#define RCC_AHBPeriph_CRC          ((uint32_t)0x00000040U)
#define RCC_AHBPeriph_FSMC         ((uint32_t)0x00000100U)

/* RCC clock sources / dividers */
#define RCC_HSE_ON                 ((uint32_t)0x00010000U)
#define RCC_HSE_BYPASS             ((uint32_t)0x00050000U)
#define RCC_HSI_ON                 ((uint32_t)0x00000001U)

#define RCC_PLLSource_HSI_Div2     ((uint32_t)0x00000000U)
#define RCC_PLLSource_HSE_Div1     ((uint32_t)0x00010000U)
#define RCC_PLLSource_HSE_Div2     ((uint32_t)0x00030000U)

#define RCC_PLLMul_2               ((uint32_t)0x00000000U)
#define RCC_PLLMul_3               ((uint32_t)0x00040000U)
#define RCC_PLLMul_4               ((uint32_t)0x00080000U)
#define RCC_PLLMul_5               ((uint32_t)0x000C0000U)
#define RCC_PLLMul_6               ((uint32_t)0x00100000U)
#define RCC_PLLMul_7               ((uint32_t)0x00140000U)
#define RCC_PLLMul_8               ((uint32_t)0x00180000U)
#define RCC_PLLMul_9               ((uint32_t)0x001C0000U)
#define RCC_PLLMul_10              ((uint32_t)0x00200000U)
#define RCC_PLLMul_16              ((uint32_t)0x00380000U)

#define RCC_SYSCLKSource_HSI       ((uint32_t)0x00000000U)
#define RCC_SYSCLKSource_HSE       ((uint32_t)0x00000001U)
#define RCC_SYSCLKSource_PLLCLK    ((uint32_t)0x00000002U)
#define RCC_SYSCLKSource_Status_HSI  ((uint32_t)0x00000000U)
#define RCC_SYSCLKSource_Status_HSE  ((uint32_t)0x00000004U)
#define RCC_SYSCLKSource_Status_PLL  ((uint32_t)0x00000008U)

#define RCC_SYSCLK_Div1            ((uint32_t)0x00000000U)
#define RCC_SYSCLK_Div2            ((uint32_t)0x00000080U)
#define RCC_SYSCLK_Div4            ((uint32_t)0x00000090U)
#define RCC_SYSCLK_Div8            ((uint32_t)0x00000098U)
#define RCC_SYSCLK_Div16           ((uint32_t)0x0000009CU)
#define RCC_HCLK_Div1              ((uint32_t)0x00000000U)
#define RCC_HCLK_Div2              ((uint32_t)0x00000400U)
#define RCC_HCLK_Div4              ((uint32_t)0x00000500U)
#define RCC_HCLK_Div8              ((uint32_t)0x00000580U)
#define RCC_HCLK_Div16             ((uint32_t)0x000005C0U)

#define RCC_FLAG_HSERDY            ((uint8_t)0x31)
#define RCC_FLAG_PLLRDY            ((uint8_t)0x39)

/* -------------------------------- FLASH ---------------------------------- */
#define FLASH_Latency_0            ((uint32_t)0x00000000U)
#define FLASH_Latency_1            ((uint32_t)0x00000001U)
#define FLASH_Latency_2            ((uint32_t)0x00000002U)

/* ---------------------------- AFIO remaps -------------------------------- */
#define GPIO_Remap_TIM3Partial     ((uint32_t)0x00000020U)
#define GPIO_Remap_SWJ_Disable     ((uint32_t)0x01000000U)
#define GPIO_Remap_SWJ_JTAGDisable ((uint32_t)0x00300000U)

/* -------------------------------- EXTI ----------------------------------- */
#define EXTI_Line0                 ((uint32_t)0x00000001U)
#define EXTI_Line1                 ((uint32_t)0x00000002U)
#define EXTI_Line2                 ((uint32_t)0x00000004U)
#define EXTI_Line3                 ((uint32_t)0x00000008U)
#define EXTI_Line4                 ((uint32_t)0x00000010U)
#define EXTI_Line5                 ((uint32_t)0x00000020U)
#define EXTI_Line6                 ((uint32_t)0x00000040U)
#define EXTI_Line7                 ((uint32_t)0x00000080U)
#define EXTI_Line8                 ((uint32_t)0x00000100U)
#define EXTI_Line9                 ((uint32_t)0x00000200U)
#define EXTI_Line10                ((uint32_t)0x00000400U)
#define EXTI_Line11                ((uint32_t)0x00000800U)
#define EXTI_Line12                ((uint32_t)0x00001000U)
#define EXTI_Line13                ((uint32_t)0x00002000U)
#define EXTI_Line14                ((uint32_t)0x00004000U)
#define EXTI_Line15                ((uint32_t)0x00008000U)

#define GPIO_PortSourceGPIOA       ((uint8_t)0x00)
#define GPIO_PortSourceGPIOB       ((uint8_t)0x01)
#define GPIO_PortSourceGPIOC       ((uint8_t)0x02)
#define GPIO_PortSourceGPIOD       ((uint8_t)0x03)
#define GPIO_PortSourceGPIOE       ((uint8_t)0x04)
#define GPIO_PortSourceGPIOF       ((uint8_t)0x05)
#define GPIO_PortSourceGPIOG       ((uint8_t)0x06)

#define GPIO_PinSource0            ((uint8_t)0x00)
#define GPIO_PinSource1            ((uint8_t)0x01)
#define GPIO_PinSource2            ((uint8_t)0x02)
#define GPIO_PinSource3            ((uint8_t)0x03)
#define GPIO_PinSource4            ((uint8_t)0x04)
#define GPIO_PinSource5            ((uint8_t)0x05)
#define GPIO_PinSource6            ((uint8_t)0x06)
#define GPIO_PinSource7            ((uint8_t)0x07)
#define GPIO_PinSource8            ((uint8_t)0x08)
#define GPIO_PinSource9            ((uint8_t)0x09)
#define GPIO_PinSource10           ((uint8_t)0x0A)
#define GPIO_PinSource11           ((uint8_t)0x0B)
#define GPIO_PinSource12           ((uint8_t)0x0C)
#define GPIO_PinSource13           ((uint8_t)0x0D)
#define GPIO_PinSource14           ((uint8_t)0x0E)
#define GPIO_PinSource15           ((uint8_t)0x0F)

/* IRQ channel numbers (Cortex-M3 STM32F10x) */
#define EXTI0_IRQn                 6
#define EXTI1_IRQn                 7
#define EXTI2_IRQn                 8
#define EXTI3_IRQn                 9
#define EXTI4_IRQn                 10
#define EXTI9_5_IRQn               23
#define EXTI15_10_IRQn             40
#define TIM3_IRQn                  29
#define SysTick_IRQn               -1

/* --------------------------- peripheral headers -------------------------- */
#include "core_cm3.h"
#include "system_stm32f10x.h"
#include "misc.h"
#include "stm32f10x_rcc.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_exti.h"
#include "stm32f10x_tim.h"
#include "stm32f10x_fsmc.h"
#include "stm32f10x_flash.h"

#ifdef __cplusplus
}
#endif

#endif /* __STM32F10X_H */
