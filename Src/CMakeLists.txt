cmake_minimum_required(VERSION 3.22)

# 64 KB Flash 对 -O0 调试构建偏紧：应用层按体积优化，保留构建类型自带的
# 调试信息；CubeMX 生成的 HAL/FreeRTOS 仍沿用原优化级别。
add_compile_options(-Os)

# 目录顺序即依赖顺序：Bsp 先于 Drv，Drv 才能拿到 Bsp 的 include 目录与链接依赖。
add_subdirectory(Bsp)
add_subdirectory(Drv)
add_subdirectory(App)
add_subdirectory(Task)

# 把各层 OBJECT 库汇总成一个接口目标，由顶层 CMakeLists.txt 链入固件。
add_library(Src INTERFACE)
target_sources(Src INTERFACE
        $<TARGET_OBJECTS:Bsp>
        $<TARGET_OBJECTS:Drv>
        $<TARGET_OBJECTS:App>
        $<TARGET_OBJECTS:Task>
)
target_link_libraries(Src INTERFACE
        Bsp
        Drv
        App
        Task
)
