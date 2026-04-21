# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0-a4)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico_w CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

set(FREERTOS_KERNEL_PATH "${CMAKE_CURRENT_LIST_DIR}/../external/FreeRTOS-Kernel")


include(FreeRTOS_Kernel_import.cmake)

project(firmware C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name, version 0.1

add_executable(firmware 
        main.c 
        src/drivers/mpu6050.c
        src/drivers/wifi.c
        src/services/wifi_service.c
        src/sources/mpu6050_source.c
        #src/sources/sin_source.c
        #src/sinks/serial_sink.c
        #src/sinks/mqtt_sink.c
        #src/sinks/colect_sink.c
        src/sinks/serial_sink.c
        ##src/pipeline/acquisition.c
        src/pipeline/inference.c
        ##src/pipeline/transmission.c
        src/pipeline/pipeline_task.c
        src/core0/core0_tasks.c
        src/ipc/ipc.c

        src/ml/model_runtime.c
        )

pico_set_program_name(firmware "firmware")
pico_set_program_version(firmware "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(firmware 0)
pico_enable_stdio_usb(firmware 1)

# Add the standard library to the build
target_link_libraries(firmware
        pico_stdlib
        hardware_i2c
        pico_cyw43_arch_lwip_threadsafe_background
        pico_lwip_mqtt
        pico_stdio
        pico_multicore
        FreeRTOS-Kernel
        FreeRTOS-Kernel-Heap4
        pico_double  # For optimized double-precision sqrt
        pico_float   # For optimized single-precision sqrtf
        m
        )

# Add the standard include files to the build
target_include_directories(firmware PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/include
)

# Add any user requested libraries
target_link_libraries(firmware 
        
        )

pico_add_extra_outputs(firmware)

