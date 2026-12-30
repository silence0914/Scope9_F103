cmake_minimum_required(VERSION 3.22)

add_library(App OBJECT
        Src/app_context.c
        Src/app_state.c
        Inc/app_state.h
)
target_include_directories(App PUBLIC Inc)
target_link_libraries(App PUBLIC
        stm32cubemx
        Bsp
        Drv
)
