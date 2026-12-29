cmake_minimum_required(VERSION 3.22)

# 器件驱动层：OLED、按键、LED。
# Drv 只依赖 Bsp；不含任务、不调用 FreeRTOS。
add_library(Drv OBJECT
    Src/drv_oled.c
    Src/drv_button.c
    Src/drv_led.c
)
target_include_directories(Drv PUBLIC Inc)
target_link_libraries(Drv PUBLIC stm32cubemx Bsp)
