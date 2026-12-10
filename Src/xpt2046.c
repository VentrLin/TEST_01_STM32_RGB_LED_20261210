/**
 * @file    xpt2046.c
 * @brief   XPT2046 resistive touch driver using the STM32F10x SPL.
 *          Bit-banged SPI; calibration stored in the last flash page.
 */
#include "stm32f10x.h"
#include "lcd.h"
#include "xpt2046.h"
#include "delay.h"

#define XPT_CS_PORT    GPIOF
#define XPT_CS_PIN     GPIO_Pin_10
#define XPT_CLK_PORT   GPIOG
#define XPT_CLK_PIN    GPIO_Pin_7
#define XPT_MOSI_PORT  GPIOF
#define XPT_MOSI_PIN   GPIO_Pin_11
#define XPT_MISO_PORT  GPIOF
#define XPT_MISO_PIN   GPIO_Pin_6
#define XPT_IRQ_PORT   GPIOF
#define XPT_IRQ_PIN    GPIO_Pin_9

#define XPT_CMD_X      0xD0U
#define XPT_CMD_Y      0x90U

#define CAL_ADDR       0x0807F800UL
#define CAL_MAGIC      0x4C414358UL          /* "XCAL" */
#define CAL_VERSION    1U

typedef struct {
    uint32_t magic;
    uint16_t version;
    uint16_t size;
    float a;
    float b;
    float c;
    float d;
    float e;
    float f;
} cal_t;

static cal_t cal;
volatile uint8_t xpt2046_calibrated = 0U;

/* ------------------------------ GPIO ------------------------------------ */

/* 功能：用标准库初始化 XPT2046 的 SPI 模拟引脚与中断输入引脚。 */
static void XPT_GPIO_Init(void)
{
    GPIO_InitTypeDef gpio;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOF | RCC_APB2Periph_GPIOG, ENABLE);

    /* Set idle levels before switching pins to outputs. */
    GPIO_SetBits(XPT_CS_PORT, XPT_CS_PIN);
    GPIO_ResetBits(XPT_CLK_PORT, XPT_CLK_PIN);
    GPIO_ResetBits(XPT_MOSI_PORT, XPT_MOSI_PIN);

    gpio.GPIO_Mode  = GPIO_Mode_Out_PP;
    gpio.GPIO_Speed = GPIO_Speed_2MHz;

    gpio.GPIO_Pin = XPT_CS_PIN;
    GPIO_Init(XPT_CS_PORT, &gpio);
    gpio.GPIO_Pin = XPT_CLK_PIN;
    GPIO_Init(XPT_CLK_PORT, &gpio);
    gpio.GPIO_Pin = XPT_MOSI_PIN;
    GPIO_Init(XPT_MOSI_PORT, &gpio);

    /* MISO and IRQ: inputs with internal pull-ups. */
    gpio.GPIO_Mode  = GPIO_Mode_IPU;
    gpio.GPIO_Speed = GPIO_Speed_10MHz;
    gpio.GPIO_Pin = XPT_MISO_PIN;
    GPIO_Init(XPT_MISO_PORT, &gpio);
    GPIO_SetBits(XPT_MISO_PORT, XPT_MISO_PIN);
    gpio.GPIO_Pin = XPT_IRQ_PIN;
    GPIO_Init(XPT_IRQ_PORT, &gpio);
    GPIO_SetBits(XPT_IRQ_PORT, XPT_IRQ_PIN);
}

/* --------------------------- bit-banged SPI ----------------------------- */

/* 功能：软件延时，用于模拟 SPI 时序。 */
static void XPT_Delay(void)
{
    volatile uint8_t n = 40U;

    while (n-- != 0U) {
    }
}

#define XPT_CS_LOW()    GPIO_ResetBits(XPT_CS_PORT, XPT_CS_PIN)
#define XPT_CS_HIGH()   GPIO_SetBits(XPT_CS_PORT, XPT_CS_PIN)
#define XPT_CLK_LOW()   GPIO_ResetBits(XPT_CLK_PORT, XPT_CLK_PIN)
#define XPT_CLK_HIGH()  GPIO_SetBits(XPT_CLK_PORT, XPT_CLK_PIN)
#define XPT_MOSI_1()    GPIO_SetBits(XPT_MOSI_PORT, XPT_MOSI_PIN)
#define XPT_MOSI_0()    GPIO_ResetBits(XPT_MOSI_PORT, XPT_MOSI_PIN)
#define XPT_MISO_READ() GPIO_ReadInputDataBit(XPT_MISO_PORT, XPT_MISO_PIN)

/* 功能：软件模拟 SPI 发送命令并读回 12 位转换结果。 */
static uint16_t XPT_Transfer(uint8_t cmd)
{
    uint16_t value = 0U;
    uint8_t i;

    XPT_CS_LOW();
    XPT_CLK_LOW();
    XPT_MOSI_0();

    for (i = 0U; i < 8U; i++) {
        if ((cmd & (uint8_t)(0x80U >> i)) != 0U) {
            XPT_MOSI_1();
        } else {
            XPT_MOSI_0();
        }
        XPT_Delay();
        XPT_CLK_HIGH();
        XPT_Delay();
        XPT_CLK_LOW();
    }

    XPT_MOSI_0();
    XPT_CLK_HIGH();
    delay_us(5U);                       /* conversion time */

    for (i = 0U; i < 12U; i++) {
        XPT_CLK_LOW();
        XPT_Delay();
        value = (uint16_t)((value << 1) | XPT_MISO_READ());
        XPT_Delay();
        XPT_CLK_HIGH();
    }

    XPT_CLK_LOW();
    XPT_CS_HIGH();
    return (uint16_t)(value & 0x0FFFU);
}

/* 功能：读取 IRQ 电平判断触摸按下状态（低电平有效）。 */
uint8_t xpt2046_is_touched(void)
{
    return (GPIO_ReadInputDataBit(XPT_IRQ_PORT, XPT_IRQ_PIN) == 0U) ? 1U : 0U;
}

/* 功能：多次采样 X/Y 通道取平均，输出原始 12 位坐标。 */
uint8_t xpt2046_read_raw(uint16_t *rx, uint16_t *ry)
{
    uint32_t sx = 0U;
    uint32_t sy = 0U;
    uint8_t i;

    if (xpt2046_is_touched() == 0U) {
        return 0U;
    }

    for (i = 0U; i < 3U; i++) {
        sx += XPT_Transfer(XPT_CMD_X);
        XPT_Delay();
        sy += XPT_Transfer(XPT_CMD_Y);
    }

    *rx = (uint16_t)(sx / 3U);
    *ry = (uint16_t)(sy / 3U);
    return 1U;
}

/* --------------------------- calibration -------------------------------- */

/* 功能：计算浮点数绝对值。 */
static float Cal_Abs(float v)
{
    return (v < 0.0f) ? -v : v;
}

/* 功能：从 Flash 加载校准参数并校验。 */
static void Cal_Load(void)
{
    const cal_t *stored = (const cal_t *)CAL_ADDR;

    xpt2046_calibrated = 0U;
    if ((stored->magic != CAL_MAGIC) ||
        (stored->version != CAL_VERSION) ||
        (stored->size != (uint16_t)sizeof(cal_t))) {
        return;
    }
    if ((Cal_Abs(stored->a) > 2.0f) || (Cal_Abs(stored->b) > 2.0f) ||
        (Cal_Abs(stored->d) > 2.0f) || (Cal_Abs(stored->e) > 2.0f) ||
        (Cal_Abs(stored->c) > 5000.0f) || (Cal_Abs(stored->f) > 5000.0f)) {
        return;
    }

    cal = *stored;
    xpt2046_calibrated = 1U;
}

/* 功能：把校准参数写入 Flash 并回读校验。失败时仍保留 RAM 中的校准值。 */
static uint8_t Cal_Write(const cal_t *data)
{
    const uint16_t *words = (const uint16_t *)data;
    uint16_t i;
    uint16_t count = (uint16_t)(sizeof(cal_t) / 2U);

    FLASH_Unlock();

    if (FLASH_ErasePage(CAL_ADDR) != 0UL) {
        FLASH_Lock();
        return 0U;
    }

    for (i = 0U; i < count; i++) {
        if (FLASH_ProgramHalfWord(CAL_ADDR + (uint32_t)i * 2U, words[i]) != 0UL) {
            FLASH_Lock();
            return 0U;
        }
    }
    FLASH_Lock();

    for (i = 0U; i < count; i++) {
        if (*(const uint16_t *)(CAL_ADDR + (uint32_t)i * 2U) != words[i]) {
            return 0U;
        }
    }
    return 1U;
}

/* 功能：根据四点采样计算仿射变换系数并保存。 */
uint8_t xpt2046_set_calibration(const int32_t raw_x[4],
                                const int32_t raw_y[4],
                                const uint16_t screen_x[4],
                                const uint16_t screen_y[4])
{
    float ux = (float)(raw_x[1] - raw_x[0]);
    float uy = (float)(raw_y[1] - raw_y[0]);
    float vx = (float)(raw_x[2] - raw_x[0]);
    float vy = (float)(raw_y[2] - raw_y[0]);
    float det = ux * vy - uy * vx;
    float sx1 = (float)((int32_t)screen_x[1] - (int32_t)screen_x[0]);
    float sx2 = (float)((int32_t)screen_x[2] - (int32_t)screen_x[0]);
    float sy1 = (float)((int32_t)screen_y[1] - (int32_t)screen_y[0]);
    float sy2 = (float)((int32_t)screen_y[2] - (int32_t)screen_y[0]);
    cal_t tmp;
    float px;
    float py;

    if ((Cal_Abs(det) < 1000.0f) || (det != det)) {
        return 0U;
    }

    tmp.magic   = CAL_MAGIC;
    tmp.version = CAL_VERSION;
    tmp.size    = (uint16_t)sizeof(cal_t);
    tmp.a = (sx1 * vy - sx2 * uy) / det;
    tmp.b = (ux * sx2 - vx * sx1) / det;
    tmp.c = (float)screen_x[0] - tmp.a * (float)raw_x[0] -
            tmp.b * (float)raw_y[0];
    tmp.d = (sy1 * vy - sy2 * uy) / det;
    tmp.e = (ux * sy2 - vx * sy1) / det;
    tmp.f = (float)screen_y[0] - tmp.d * (float)raw_x[0] -
            tmp.e * (float)raw_y[0];

    px = tmp.a * (float)raw_x[3] + tmp.b * (float)raw_y[3] + tmp.c;
    py = tmp.d * (float)raw_x[3] + tmp.e * (float)raw_y[3] + tmp.f;
    if ((Cal_Abs(px - (float)screen_x[3]) > 120.0f) ||
        (Cal_Abs(py - (float)screen_y[3]) > 120.0f)) {
        return 0U;
    }

    (void)Cal_Write(&tmp);
    cal = tmp;
    xpt2046_calibrated = 1U;
    return 1U;
}

/* 功能：擦除 Flash 中的校准参数。 */
void xpt2046_erase_calibration(void)
{
    FLASH_Unlock();
    (void)FLASH_ErasePage(CAL_ADDR);
    FLASH_Lock();
    xpt2046_calibrated = 0U;
}

/* 功能：初始化触摸屏并加载校准参数。 */
uint8_t xpt2046_init(void)
{
    XPT_GPIO_Init();
    Cal_Load();
    return xpt2046_calibrated;
}

/* 功能：读取并换算为屏幕坐标（自动限幅到屏幕范围）。 */
uint8_t xpt2046_read_point(uint16_t *x, uint16_t *y)
{
    uint16_t rx;
    uint16_t ry;
    float fx;
    float fy;

    if ((xpt2046_calibrated == 0U) || (xpt2046_read_raw(&rx, &ry) == 0U)) {
        return 0U;
    }

    fx = cal.a * (float)rx + cal.b * (float)ry + cal.c;
    fy = cal.d * (float)rx + cal.e * (float)ry + cal.f;

    if (fx < 0.0f) {
        fx = 0.0f;
    }
    if (fy < 0.0f) {
        fy = 0.0f;
    }
    if (fx > (float)(LCD_WIDTH - 1U)) {
        fx = (float)(LCD_WIDTH - 1U);
    }
    if (fy > (float)(LCD_HEIGHT - 1U)) {
        fy = (float)(LCD_HEIGHT - 1U);
    }

    *x = (uint16_t)fx;
    *y = (uint16_t)fy;
    return 1U;
}
