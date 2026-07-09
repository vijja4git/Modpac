cmake_minimum_required(VERSION 3.20)

if(NOT CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE ${CMAKE_CURRENT_SOURCE_DIR}/cmake/arm-none-eabi.cmake
        CACHE FILEPATH "ARM GCC toolchain file")
endif()

project(modpac_firmware C ASM)

set(MCU_LINKER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/linker/STM32F401RETx_FLASH.ld)

add_executable(${PROJECT_NAME}
    src/main.c
    src/system_init.c
    src/runtime_stubs.c
    hal/hal_rcc.c
    hal/hal_gpio.c
    hal/hal_usart.c
    hal/hal_systick.c
    hal/hal_debug.c
    startup/startup_stm32f401xe.s
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/hal
)

target_compile_definitions(${PROJECT_NAME} PRIVATE
    STM32F401xE
)

target_link_options(${PROJECT_NAME} PRIVATE
    -T${MCU_LINKER_SCRIPT}
    -Wl,-Map=${PROJECT_NAME}.map
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}> ${PROJECT_NAME}.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${PROJECT_NAME}>
    COMMENT "Generating ${PROJECT_NAME}.bin"
)
