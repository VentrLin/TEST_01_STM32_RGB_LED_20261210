# ============================================================================
# STM32F10x Standard Peripheral Library V3.5.0 (official ST source)
# ============================================================================
set(SPL_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Libraries/STM32F10x_StdPeriph_Driver")
set(CMSIS_DEVICE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x")
set(CMSIS_CORE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Libraries/CMSIS/CM3/CoreSupport")

# All 23 official peripheral drivers (ADC, BKP, CAN, CEC, CRC, DAC, DBGMCU,
# DMA, EXTI, FLASH, FSMC, GPIO, I2C, IWDG, PWR, RCC, RTC, SDIO, SPI, TIM,
# USART, WWDG, misc) are compiled. The linker removes unused functions.
file(GLOB SPL_SOURCES "${SPL_DIR}/src/*.c")

target_sources(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/startup_stm32f103xx.S"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/syscall.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/sysmem.c"

    # CMSIS (Cortex-M3 core support + device system init)
    # NOTE: core_cm3.c (CMSIS v1.30) is intentionally NOT compiled: its legacy
    # inline assembly (strexb/strexh with identical operands) is rejected by
    # modern arm-none-eabi-gcc. All required core intrinsics are provided by
    # core_cm3.h via compiler builtins.
    "${CMSIS_DEVICE_DIR}/system_stm32f10x.c"

    # Official STM32F10x Standard Peripheral Library
    ${SPL_SOURCES}

    # Application drivers
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/delay.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/bsp.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/rgb_led.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/key.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/colors.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/font8x16.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/lcd.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/xpt2046.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/ui.c"

    # Application
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/main.c"
)

target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Inc"
    "${CMSIS_CORE_DIR}"
    "${CMSIS_DEVICE_DIR}"
    "${SPL_DIR}/inc"
)

# STM32F103ZET6 = High-density device, 8 MHz external crystal
target_compile_definitions(${PROJECT_NAME} PRIVATE
    USE_STDPERIPH_DRIVER
    STM32F10X_HD
    HSE_VALUE=8000000
)

configure_file("${CMAKE_CURRENT_SOURCE_DIR}/stm32f103xe_flash.ld"
               "${CMAKE_CURRENT_BINARY_DIR}" COPYONLY)
set_target_properties(${PROJECT_NAME} PROPERTIES
    LINK_DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/stm32f103xe_flash.ld")
