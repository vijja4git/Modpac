cmake_minimum_required(VERSION 3.20)

if(NOT CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE ${CMAKE_CURRENT_SOURCE_DIR}/cmake/arm-none-eabi.cmake
        CACHE FILEPATH "ARM GCC toolchain file")
endif()

project(modpac_firmware C ASM)

set(MODPAC_REPO_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)
set(MCU_LINKER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/linker/STM32F401RETx_FLASH.ld)

set(MODPAC_MCU_DIR ${MODPAC_REPO_ROOT}/drivers/mcu_peripherals)
set(MODPAC_COMPONENTS_DIR ${MODPAC_REPO_ROOT}/drivers/components)
set(MODPAC_APP_SRC_DIR ${MODPAC_REPO_ROOT}/app/src)
set(MODPAC_APP_INC_DIR ${MODPAC_REPO_ROOT}/app/inc)
set(MODPAC_CMSIS_NN_DIR ${MODPAC_REPO_ROOT}/middleware/cmsis_nn)

add_subdirectory(${MODPAC_REPO_ROOT}/middleware/cmsis_nn ${CMAKE_BINARY_DIR}/cmsis_nn)
add_subdirectory(${MODPAC_REPO_ROOT}/middleware/freertos ${CMAKE_BINARY_DIR}/freertos)

add_library(modpac_driver_api INTERFACE)
target_include_directories(modpac_driver_api INTERFACE
    ${MODPAC_MCU_DIR}
    ${MODPAC_COMPONENTS_DIR}
)

add_library(modpac_mcu STATIC
    ${MODPAC_MCU_DIR}/hal_rcc.c
    ${MODPAC_MCU_DIR}/hal_gpio.c
    ${MODPAC_MCU_DIR}/hal_usart.c
    ${MODPAC_MCU_DIR}/hal_systick.c
    ${MODPAC_MCU_DIR}/hal_debug.c
    ${MODPAC_MCU_DIR}/uart_dma.c
)
target_include_directories(modpac_mcu PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${MODPAC_MCU_DIR}
)
target_compile_definitions(modpac_mcu PUBLIC STM32F401xE)

add_library(modpac_components INTERFACE)

add_library(modpac_cmsis_nn STATIC
    ${MODPAC_CMSIS_NN_DIR}/nn_inference.c
)
target_include_directories(modpac_cmsis_nn PUBLIC
    ${MODPAC_CMSIS_NN_DIR}
    ${MODPAC_CMSIS_NN_DIR}/port
)
target_link_libraries(modpac_cmsis_nn PUBLIC cmsis-nn)
target_compile_definitions(modpac_cmsis_nn PUBLIC ARM_MATH_DSP)
target_compile_options(modpac_cmsis_nn PRIVATE -std=gnu11)

add_library(modpac_app STATIC
    ${MODPAC_APP_SRC_DIR}/main.c
    ${MODPAC_APP_SRC_DIR}/gesture_task.c
)
target_include_directories(modpac_app PRIVATE
    ${MODPAC_APP_INC_DIR}
    ${MODPAC_CMSIS_NN_DIR}
)
target_link_libraries(modpac_app PUBLIC modpac_driver_api modpac_cmsis_nn)

add_executable(${PROJECT_NAME}
    src/system_init.c
    src/runtime_stubs.c
    startup/startup_stm32f401xe.s
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${MODPAC_MCU_DIR}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    modpac_app
    modpac_cmsis_nn
    modpac_components
    modpac_freertos
    modpac_mcu
)

target_compile_definitions(${PROJECT_NAME} PRIVATE STM32F401xE)

target_link_options(${PROJECT_NAME} PRIVATE
    -T${MCU_LINKER_SCRIPT}
    -Wl,-Map=${PROJECT_NAME}.map
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}> ${PROJECT_NAME}.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${PROJECT_NAME}>
    COMMENT "Generating ${PROJECT_NAME}.bin"
)
