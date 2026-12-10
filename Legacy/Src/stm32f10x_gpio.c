/**
 * @file    stm32f10x_gpio.c
 * @brief   GPIO / AFIO implementation (SPL-compatible).
 */
#include "stm32f10x.h"

/* 功能：按 GPIO_InitTypeDef 配置一组引脚的模式与速度。 */
void GPIO_Init(GPIO_TypeDef *GPIOx, const GPIO_InitTypeDef *GPIO_InitStruct)
{
    uint32_t pinpos;
    uint32_t pos;
    uint32_t shift;
    uint32_t config;
    uint32_t tmpreg;
    volatile uint32_t *reg;

    if ((GPIOx == 0) || (GPIO_InitStruct == 0)) {
        return;
    }

    for (pinpos = 0UL; pinpos < 16UL; pinpos++) {
        pos = 1UL << pinpos;
        if ((GPIO_InitStruct->GPIO_Pin & pos) == 0UL) {
            continue;
        }

        if (pinpos < 8UL) {
            reg = &GPIOx->CRL;
            shift = pinpos * 4UL;
        } else {
            reg = &GPIOx->CRH;
            shift = (pinpos - 8UL) * 4UL;
        }

        tmpreg = *reg & ~(0xFUL << shift);

        switch (GPIO_InitStruct->GPIO_Mode) {
            case GPIO_Mode_IPD:
                config = (uint32_t)GPIO_Mode_IPD;
                GPIOx->BRR = (uint16_t)pos;     /* internal pull-down */
                break;
            case GPIO_Mode_IPU:
                config = (uint32_t)GPIO_Mode_IPU;
                GPIOx->BSRR = (uint16_t)pos;    /* internal pull-up */
                break;
            case GPIO_Mode_AIN:
            case GPIO_Mode_IN_FLOATING:
                config = (uint32_t)GPIO_InitStruct->GPIO_Mode;
                break;
            default:
                config = (uint32_t)GPIO_InitStruct->GPIO_Mode |
                         (uint32_t)GPIO_InitStruct->GPIO_Speed;
                break;
        }

        *reg = tmpreg | (config << shift);
    }
}

/* 功能：置位一组 GPIO 引脚。 */
void GPIO_SetBits(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    GPIOx->BSRR = GPIO_Pin;
}

/* 功能：复位（清零）一组 GPIO 引脚。 */
void GPIO_ResetBits(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    GPIOx->BRR = GPIO_Pin;
}

/* 功能：读取单个输入引脚电平。 */
uint8_t GPIO_ReadInputDataBit(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    return ((GPIOx->IDR & GPIO_Pin) != 0UL) ? 1U : 0U;
}

/* 功能：读取整个输入数据寄存器。 */
uint16_t GPIO_ReadInputData(GPIO_TypeDef *GPIOx)
{
    return (uint16_t)GPIOx->IDR;
}

/* 功能：读取单个输出引脚的锁存电平。 */
uint8_t GPIO_ReadOutputDataBit(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    return ((GPIOx->ODR & GPIO_Pin) != 0UL) ? 1U : 0U;
}

/* 功能：配置引脚复用重映射（本工程使用 TIM3 部分重映射）。 */
void GPIO_PinRemapConfig(uint32_t GPIO_Remap, FunctionalState NewState)
{
    uint32_t tmp = AFIO->MAPR;
    uint32_t mask = 0UL;
    uint32_t value = 0UL;

    switch (GPIO_Remap) {
        case GPIO_Remap_TIM3Partial:
            mask  = 0x00000C00UL;   /* TIM3_REMAP[1:0] = bits[11:10] */
            value = 0x00000800UL;   /* 10b: CH2=PB5, CH3=PB0, CH4=PB1 */
            break;
        case GPIO_Remap_SWJ_JTAGDisable:
            mask  = 0x07000000UL;   /* SWJ[2:0] */
            value = 0x03000000UL;
            break;
        case GPIO_Remap_SWJ_Disable:
            mask  = 0x07000000UL;
            value = 0x07000000UL;
            break;
        default:
            return;
    }

    tmp &= ~mask;
    if (NewState != DISABLE) {
        tmp |= value;
    }
    AFIO->MAPR = tmp;
}

/* 功能：把某个 GPIO 端口绑定到 EXTI 输入线。 */
void GPIO_EXTILineConfig(uint8_t GPIO_PortSource, uint8_t GPIO_PinSource)
{
    uint32_t tmp;
    uint32_t shift;

    if (GPIO_PinSource > 15UL) {
        return;
    }

    shift = ((uint32_t)GPIO_PinSource & 0x03UL) * 4UL;
    tmp = AFIO->EXTICR[(uint32_t)GPIO_PinSource >> 2UL];
    tmp &= ~(0xFUL << shift);
    tmp |= (uint32_t)GPIO_PortSource << shift;
    AFIO->EXTICR[(uint32_t)GPIO_PinSource >> 2UL] = tmp;
}
