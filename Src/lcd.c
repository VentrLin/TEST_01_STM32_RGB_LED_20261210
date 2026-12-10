/**
 * @file    lcd.c
 * @brief   LCD driver using the STM32F10x SPL (FSMC + GPIO), with ILI9341 /
 *          ST7789V initialisation and 8x16 text rendering.
 *
 *          Because DC is tied to FSMC_A23, command and data map to two
 *          different 64 MiB windows of bank 1:
 *            command = 0x6C000000, data = 0x6D000000.
 */
#include "stm32f10x.h"
#include "lcd.h"
#include "font8x16.h"
#include "delay.h"

#define LCD_CMD  (*(volatile uint16_t *)0x6C000000UL)
#define LCD_DAT  (*(volatile uint16_t *)0x6D000000UL)

#define LCD_BL_PIN    GPIO_Pin_6
#define LCD_RST_PIN   GPIO_Pin_11

volatile uint16_t lcd_id = 0U;

/* --------------------------- low level bus ------------------------------ */

/* 功能：向 LCD 控制器写入一条命令。 */
static void LCD_WriteCmd(uint8_t cmd)
{
    LCD_CMD = cmd;
}

/* 功能：向 LCD 控制器写入 8 位数据。 */
static void LCD_WriteData(uint8_t data)
{
    LCD_DAT = data;
}

/* 功能：从 LCD 控制器读回 16 位数据。 */
static uint16_t LCD_ReadData(void)
{
    return (uint16_t)LCD_DAT;
}

/* 功能：写命令后连续写入长度 len 的参数。 */
static void LCD_WriteCmdData(uint8_t cmd, const uint8_t *data, uint8_t len)
{
    uint8_t i;

    LCD_WriteCmd(cmd);
    for (i = 0U; i < len; i++) {
        LCD_WriteData(data[i]);
    }
}

/* ------------------------------ GPIO/FSMC ------------------------------- */

/* 功能：配置 LCD 的 GPIO：背光/复位推挽输出，FSMC 控制线和数据线复用推挽。 */
static void LCD_GPIO_Init(void)
{
    GPIO_InitTypeDef gpio;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD |
                           RCC_APB2Periph_GPIOE |
                           RCC_APB2Periph_GPIOG, ENABLE);

    /* Backlight and reset: push-pull outputs. Both high initially. */
    gpio.GPIO_Pin   = LCD_BL_PIN | LCD_RST_PIN;
    gpio.GPIO_Mode  = GPIO_Mode_Out_PP;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOG, &gpio);
    GPIO_SetBits(GPIOG, LCD_BL_PIN | LCD_RST_PIN);

    /* FSMC control lines: NE4=PG12, A23=PE2, NOE=PD4, NWE=PD5 */
    gpio.GPIO_Mode = GPIO_Mode_AF_PP;

    gpio.GPIO_Pin = GPIO_Pin_12;
    GPIO_Init(GPIOG, &gpio);

    gpio.GPIO_Pin = GPIO_Pin_2;
    GPIO_Init(GPIOE, &gpio);

    gpio.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_4 | GPIO_Pin_5 |
                    GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 |
                    GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_Init(GPIOD, &gpio);

    /* 16-bit data bus upper byte: PE7..PE15 */
    gpio.GPIO_Pin = GPIO_Pin_7  | GPIO_Pin_8  | GPIO_Pin_9  | GPIO_Pin_10 |
                    GPIO_Pin_11 | GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 |
                    GPIO_Pin_15;
    GPIO_Init(GPIOE, &gpio);
}

/* 功能：用标准库 FSMC_NORSRAMInit 配置 Bank1/NORSRAM4 驱动 LCD。 */
static void LCD_FSMC_Init(void)
{
    FSMC_NORSRAMInitTypeDef fsmc;
    FSMC_NORSRAMTimingInitTypeDef timing;

    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_FSMC, ENABLE);

    fsmc.FSMC_Bank                 = FSMC_Bank1_NORSRAM4;
    fsmc.FSMC_DataAddressMux       = FSMC_DataAddressMux_Disable;
    fsmc.FSMC_MemoryType           = FSMC_MemoryType_NOR;
    fsmc.FSMC_MemoryDataWidth      = FSMC_MemoryDataWidth_16b;
    fsmc.FSMC_BurstAccessMode      = FSMC_BurstAccessMode_Disable;
    fsmc.FSMC_WaitSignalPolarity   = FSMC_WaitSignalPolarity_Low;
    fsmc.FSMC_WrapMode             = FSMC_WrapMode_Disable;
    fsmc.FSMC_WaitSignalActive     = FSMC_WaitSignalActive_BeforeWaitState;
    fsmc.FSMC_WriteOperation       = FSMC_WriteOperation_Enable;
    fsmc.FSMC_WaitSignal           = FSMC_WaitSignal_Disable;
    fsmc.FSMC_ExtendedMode         = FSMC_ExtendedMode_Disable;
    fsmc.FSMC_WriteBurst           = FSMC_WriteBurst_Disable;

    timing.FSMC_AddressSetupTime      = 1U;
    timing.FSMC_AddressHoldTime       = 0U;
    timing.FSMC_DataSetupTime         = 4U;
    timing.FSMC_BusTurnAroundDuration = 0U;
    timing.FSMC_CLKDivision           = 0U;
    timing.FSMC_DataLatency           = 0U;
    timing.FSMC_AccessMode            = FSMC_AccessMode_B;

    /* Official SPL V3.5.0 passes timing through the init struct. */
    fsmc.FSMC_ReadWriteTimingStruct = &timing;
    fsmc.FSMC_WriteTimingStruct     = &timing;

    FSMC_NORSRAMInit(&fsmc);
    FSMC_NORSRAMCmd(FSMC_Bank1_NORSRAM4, ENABLE);
}

/* ----------------------------- panel setup ------------------------------ */

/* 功能：产生 LCD 复位脉冲。 */
static void LCD_Reset(void)
{
    GPIO_ResetBits(GPIOG, LCD_RST_PIN);
    delay_ms(10U);
    GPIO_SetBits(GPIOG, LCD_RST_PIN);
    delay_ms(120U);
}

/* 功能：打开或关闭背光（低电平点亮）。 */
void LCD_Backlight(uint8_t on)
{
    if (on != 0U) {
        GPIO_ResetBits(GPIOG, LCD_BL_PIN);
    } else {
        GPIO_SetBits(GPIOG, LCD_BL_PIN);
    }
}

/* 功能：读取 LCD 控制器 ID，区分 ILI9341 (0x9341) 与 ST7789V (0x8552)。 */
static uint16_t LCD_ReadID(void)
{
    uint16_t id;

    LCD_WriteCmd(0x04U);
    (void)LCD_ReadData();
    (void)LCD_ReadData();
    id = (uint16_t)(LCD_ReadData() << 8);
    id |= LCD_ReadData();

    if (id != 0x8552U) {
        LCD_WriteCmd(0xD3U);
        (void)LCD_ReadData();
        (void)LCD_ReadData();
        id = (uint16_t)(LCD_ReadData() << 8);
        id |= LCD_ReadData();
        if (id != 0x9341U) {
            id = 0U;
        }
    }
    return id;
}

/* 功能：写入 ILI9341 初始化寄存器序列。 */
static void LCD_InitILI9341(void)
{
    static const uint8_t pwr_b[]    = {0x00, 0x81, 0x30};
    static const uint8_t pwr_seq[]  = {0x64, 0x03, 0x12, 0x81};
    static const uint8_t drv_a[]    = {0x85, 0x10, 0x78};
    static const uint8_t pwr_a[]    = {0x39, 0x2C, 0x00, 0x34, 0x02};
    static const uint8_t pump[]     = {0x20};
    static const uint8_t drv_b[]    = {0x00, 0x00};
    static const uint8_t frame[]    = {0x00, 0x1B};
    static const uint8_t dfunc[]    = {0x0A, 0xA2};
    static const uint8_t pwr1[]     = {0x35};
    static const uint8_t pwr2[]     = {0x11};
    static const uint8_t vcom1[]    = {0x45, 0x45};
    static const uint8_t vcom2[]    = {0xA2};
    static const uint8_t enable3g[] = {0x00};
    static const uint8_t gamma[]    = {0x01};
    static const uint8_t pgamma[]   = {0x0F, 0x26, 0x24, 0x0B, 0x0E, 0x09,
                                       0x54, 0xA8, 0x46, 0x0C, 0x17, 0x09,
                                       0x0F, 0x07, 0x00};
    static const uint8_t ngamma[]   = {0x00, 0x19, 0x1B, 0x04, 0x10, 0x07,
                                       0x2A, 0x47, 0x39, 0x03, 0x06, 0x06,
                                       0x30, 0x38, 0x0F};

    LCD_WriteCmdData(0xCF, pwr_b,    (uint8_t)sizeof(pwr_b));
    LCD_WriteCmdData(0xED, pwr_seq,  (uint8_t)sizeof(pwr_seq));
    LCD_WriteCmdData(0xE8, drv_a,    (uint8_t)sizeof(drv_a));
    LCD_WriteCmdData(0xCB, pwr_a,    (uint8_t)sizeof(pwr_a));
    LCD_WriteCmdData(0xF7, pump,     (uint8_t)sizeof(pump));
    LCD_WriteCmdData(0xEA, drv_b,    (uint8_t)sizeof(drv_b));
    LCD_WriteCmdData(0xB1, frame,    (uint8_t)sizeof(frame));
    LCD_WriteCmdData(0xB6, dfunc,    (uint8_t)sizeof(dfunc));
    LCD_WriteCmdData(0xC0, pwr1,     (uint8_t)sizeof(pwr1));
    LCD_WriteCmdData(0xC1, pwr2,     (uint8_t)sizeof(pwr2));
    LCD_WriteCmdData(0xC5, vcom1,    (uint8_t)sizeof(vcom1));
    LCD_WriteCmdData(0xC7, vcom2,    (uint8_t)sizeof(vcom2));
    LCD_WriteCmdData(0xF2, enable3g, (uint8_t)sizeof(enable3g));
    LCD_WriteCmdData(0x26, gamma,    (uint8_t)sizeof(gamma));
    LCD_WriteCmdData(0xE0, pgamma,   (uint8_t)sizeof(pgamma));
    LCD_WriteCmdData(0xE1, ngamma,   (uint8_t)sizeof(ngamma));
}

/* 功能：写入 ST7789V 初始化寄存器序列。 */
static void LCD_InitST7789(void)
{
    static const uint8_t pwr_b[]    = {0x00, 0xC1, 0x30};
    static const uint8_t pwr_seq[]  = {0x64, 0x03, 0x12, 0x81};
    static const uint8_t drv_a[]    = {0x85, 0x10, 0x78};
    static const uint8_t pwr_a[]    = {0x39, 0x2C, 0x00, 0x34, 0x02};
    static const uint8_t pump[]     = {0x20};
    static const uint8_t drv_b[]    = {0x00, 0x00};
    static const uint8_t pwr1[]     = {0x21};
    static const uint8_t pwr2[]     = {0x11};
    static const uint8_t vcom1[]    = {0x2D, 0x33};
    static const uint8_t frame[]    = {0x00, 0x17};
    static const uint8_t dfunc[]    = {0x0A, 0xA2};
    static const uint8_t gate[]     = {0x01, 0x30};
    static const uint8_t enable3g[] = {0x00};
    static const uint8_t gamma[]    = {0x01};
    static const uint8_t pgamma[]   = {0xD0, 0x00, 0x02, 0x07, 0x0B, 0x1A,
                                       0x31, 0x54, 0x40, 0x29, 0x12, 0x12,
                                       0x12, 0x17};
    static const uint8_t ngamma[]   = {0xD0, 0x00, 0x02, 0x07, 0x05, 0x25,
                                       0x2D, 0x44, 0x45, 0x1C, 0x18, 0x16,
                                       0x1C, 0x1D};

    LCD_WriteCmdData(0xCF, pwr_b,    (uint8_t)sizeof(pwr_b));
    LCD_WriteCmdData(0xED, pwr_seq,  (uint8_t)sizeof(pwr_seq));
    LCD_WriteCmdData(0xE8, drv_a,    (uint8_t)sizeof(drv_a));
    LCD_WriteCmdData(0xCB, pwr_a,    (uint8_t)sizeof(pwr_a));
    LCD_WriteCmdData(0xF7, pump,     (uint8_t)sizeof(pump));
    LCD_WriteCmdData(0xEA, drv_b,    (uint8_t)sizeof(drv_b));
    LCD_WriteCmdData(0xC0, pwr1,     (uint8_t)sizeof(pwr1));
    LCD_WriteCmdData(0xC1, pwr2,     (uint8_t)sizeof(pwr2));
    LCD_WriteCmdData(0xC5, vcom1,    (uint8_t)sizeof(vcom1));
    LCD_WriteCmdData(0xB1, frame,    (uint8_t)sizeof(frame));
    LCD_WriteCmdData(0xB6, dfunc,    (uint8_t)sizeof(dfunc));
    LCD_WriteCmdData(0xF6, gate,     (uint8_t)sizeof(gate));
    LCD_WriteCmdData(0xF2, enable3g, (uint8_t)sizeof(enable3g));
    LCD_WriteCmdData(0x26, gamma,    (uint8_t)sizeof(gamma));
    LCD_WriteCmdData(0xE0, pgamma,   (uint8_t)sizeof(pgamma));
    LCD_WriteCmdData(0xE1, ngamma,   (uint8_t)sizeof(ngamma));
}

/* 功能：初始化 LCD（GPIO -> FSMC -> 复位 -> 控制器 -> 清屏 -> 背光）。 */
void LCD_Init(void)
{
    static const uint8_t rgb565[] = {0x55U};
    static const uint8_t madctl_ili[] = {0xC8U};
    static const uint8_t madctl_st[]  = {0x00U};

    LCD_GPIO_Init();
    LCD_FSMC_Init();

    LCD_Backlight(0U);
    LCD_Reset();

    lcd_id = LCD_ReadID();
    if (lcd_id == 0x8552U) {
        LCD_InitST7789();
    } else {
        LCD_InitILI9341();
    }

    LCD_WriteCmdData(0x3AU, rgb565, 1U);
    LCD_WriteCmdData(0x36U,
                     (lcd_id == 0x8552U) ? madctl_st : madctl_ili, 1U);

    LCD_WriteCmd(0x11U);                 /* sleep out */
    delay_ms(120U);
    LCD_WriteCmd(0x29U);                 /* display on */
    delay_ms(20U);

    LCD_Clear(LCD_COLOR_BLACK);
    LCD_Backlight(1U);
}

/* ------------------------------- drawing -------------------------------- */

/* 功能：设置 LCD 的矩形绘制窗口并进入写 RAM 状态。 */
static void LCD_SetWindow(uint16_t x, uint16_t y, uint16_t width, uint16_t height)
{
    uint16_t x1 = (uint16_t)(x + width - 1U);
    uint16_t y1 = (uint16_t)(y + height - 1U);

    LCD_WriteCmd(0x2AU);
    LCD_WriteData((uint8_t)(x >> 8));
    LCD_WriteData((uint8_t)x);
    LCD_WriteData((uint8_t)(x1 >> 8));
    LCD_WriteData((uint8_t)x1);

    LCD_WriteCmd(0x2BU);
    LCD_WriteData((uint8_t)(y >> 8));
    LCD_WriteData((uint8_t)y);
    LCD_WriteData((uint8_t)(y1 >> 8));
    LCD_WriteData((uint8_t)y1);

    LCD_WriteCmd(0x2CU);
}

/* 功能：以指定颜色清屏。 */
void LCD_Clear(uint16_t color)
{
    uint32_t i;

    LCD_SetWindow(0U, 0U, LCD_WIDTH, LCD_HEIGHT);
    for (i = 0UL; i < (uint32_t)LCD_WIDTH * LCD_HEIGHT; i++) {
        LCD_DAT = color;
    }
}

/* 功能：填充矩形，自动裁剪到屏幕范围。 */
void LCD_FillRect(uint16_t x, uint16_t y, uint16_t width, uint16_t height,
                  uint16_t color)
{
    uint32_t i;
    uint32_t count;

    if ((x >= LCD_WIDTH) || (y >= LCD_HEIGHT) ||
        (width == 0U) || (height == 0U)) {
        return;
    }
    if ((uint32_t)x + width > LCD_WIDTH) {
        width = (uint16_t)(LCD_WIDTH - x);
    }
    if ((uint32_t)y + height > LCD_HEIGHT) {
        height = (uint16_t)(LCD_HEIGHT - y);
    }

    LCD_SetWindow(x, y, width, height);
    count = (uint32_t)width * height;
    for (i = 0UL; i < count; i++) {
        LCD_DAT = color;
    }
}

/* 功能：绘制矩形边框。 */
void LCD_DrawRect(uint16_t x, uint16_t y, uint16_t width, uint16_t height,
                  uint16_t color)
{
    if ((width == 0U) || (height == 0U)) {
        return;
    }
    LCD_FillRect(x, y, width, 1U, color);
    LCD_FillRect(x, (uint16_t)(y + height - 1U), width, 1U, color);
    LCD_FillRect(x, y, 1U, height, color);
    LCD_FillRect((uint16_t)(x + width - 1U), y, 1U, height, color);
}

/* 功能：在指定位置绘制一个可缩放的 8x16 ASCII 字符。 */
static void LCD_DrawChar(uint16_t x, uint16_t y, char c, uint16_t fg,
                         uint16_t bg, uint8_t scale)
{
    uint8_t row;
    uint8_t col;
    uint8_t sy;
    uint8_t sx;
    uint8_t bits;
    const uint8_t *glyph;

    if ((scale == 0U) || (x >= LCD_WIDTH) || (y >= LCD_HEIGHT)) {
        return;
    }
    if (((uint32_t)x + FONT8X16_WIDTH * scale > LCD_WIDTH) ||
        ((uint32_t)y + FONT8X16_HEIGHT * scale > LCD_HEIGHT)) {
        return;
    }

    if ((c < (char)FONT8X16_FIRST) || (c > (char)FONT8X16_LAST)) {
        c = '?';
    }
    glyph = font8x16_ascii[(uint8_t)c - FONT8X16_FIRST];

    LCD_SetWindow(x, y, (uint16_t)(FONT8X16_WIDTH * scale),
                  (uint16_t)(FONT8X16_HEIGHT * scale));
    for (row = 0U; row < FONT8X16_HEIGHT; row++) {
        bits = glyph[row];
        for (sy = 0U; sy < scale; sy++) {
            for (col = 0U; col < FONT8X16_WIDTH; col++) {
                uint16_t color = (bits & (0x80U >> col)) ? fg : bg;
                for (sx = 0U; sx < scale; sx++) {
                    LCD_DAT = color;
                }
            }
        }
    }
}

/* 功能：绘制 ASCII 字符串并返回绘制结束时的横坐标。 */
uint16_t LCD_DrawText(uint16_t x, uint16_t y, const char *text,
                      uint16_t fg, uint16_t bg, uint8_t scale)
{
    uint16_t step = (uint16_t)(FONT8X16_WIDTH * scale);

    if (scale == 0U) {
        return x;
    }
    while ((*text != '\0') && ((uint32_t)x + step <= LCD_WIDTH)) {
        LCD_DrawChar(x, y, *text, fg, bg, scale);
        x = (uint16_t)(x + step);
        text++;
    }
    return x;
}

/* 功能：计算字符串在指定缩放倍数下的像素宽度。 */
uint16_t LCD_TextWidth(const char *text, uint8_t scale)
{
    uint16_t count = 0U;

    while (*text++ != '\0') {
        count++;
    }
    return (uint16_t)(count * FONT8X16_WIDTH * scale);
}
