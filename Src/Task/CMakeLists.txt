cmake_minimum_required(VERSION 3.22)

add_library(Task OBJECT
    Src/app_task.c
        Src/task_ui.c
        Src/task_comm.c
)
target_include_directories(Task PUBLIC Inc)
target_link_libraries(Task PUBLIC
        stm32cubemx
        Bsp
        Drv
        App
#        Tool
)
