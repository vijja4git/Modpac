include(FetchContent)

set(CMSIS_OPTIMIZATION_LEVEL "-O2" CACHE STRING "CMSIS-NN optimization level" FORCE)
set(CMSISNN_BUILD_PYBIND OFF CACHE BOOL "Disable CMSIS-NN pybind build" FORCE)

set(CONCATENATION OFF CACHE BOOL "" FORCE)
set(FULLYCONNECTED OFF CACHE BOOL "" FORCE)
set(CONVOLUTION ON CACHE BOOL "" FORCE)
set(ACTIVATION OFF CACHE BOOL "" FORCE)
set(POOLING OFF CACHE BOOL "" FORCE)
set(SOFTMAX OFF CACHE BOOL "" FORCE)
set(BASICMATHSNN OFF CACHE BOOL "" FORCE)
set(RESHAPE OFF CACHE BOOL "" FORCE)
set(SVDF OFF CACHE BOOL "" FORCE)
set(LSTM OFF CACHE BOOL "" FORCE)
set(PAD OFF CACHE BOOL "" FORCE)
set(TRANSPOSE OFF CACHE BOOL "" FORCE)
set(NNSUPPORT ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    cmsis_core
    GIT_REPOSITORY https://github.com/ARM-software/CMSIS_5.git
    GIT_TAG        5.9.0
    GIT_SHALLOW    TRUE
)

FetchContent_Declare(
    cmsis_nn_upstream
    GIT_REPOSITORY https://github.com/ARM-software/CMSIS-NN.git
    GIT_TAG        v6.0.0
    GIT_SHALLOW    TRUE
)

FetchContent_MakeAvailable(cmsis_core)
set(CMSIS_PATH ${cmsis_core_SOURCE_DIR} CACHE PATH "CMSIS pack root" FORCE)
FetchContent_MakeAvailable(cmsis_nn_upstream)

set(MODPAC_CMSIS_NN_PORT ${CMAKE_CURRENT_SOURCE_DIR}/port)

if(TARGET cmsis-nn)
    target_compile_definitions(cmsis-nn PUBLIC ARM_MATH_DSP)
    target_include_directories(cmsis-nn BEFORE PUBLIC ${MODPAC_CMSIS_NN_PORT})
    target_compile_options(cmsis-nn PRIVATE -std=gnu11)
endif()
