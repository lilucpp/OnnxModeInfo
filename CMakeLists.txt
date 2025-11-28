cmake_minimum_required(VERSION 3.14)
project(onnx_model_viewer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ============================================
# 1. 平台检测与版本配置
# ============================================
set(ONNXRUNTIME_VERSION "1.17.3")

if(WIN32)
    if(CMAKE_SIZEOF_VOID_P EQUAL 8)
        set(ONNXRUNTIME_PLATFORM "win-x64")
        set(ONNXRUNTIME_LIB_NAME "onnxruntime.dll")
        set(ONNXRUNTIME_IMPLIB_NAME "onnxruntime.lib")
    else()
        set(ONNXRUNTIME_PLATFORM "win-x86")
        set(ONNXRUNTIME_LIB_NAME "onnxruntime.dll")
        set(ONNXRUNTIME_IMPLIB_NAME "onnxruntime.lib")
    endif()
elseif(APPLE)
    set(ONNXRUNTIME_PLATFORM "osx-x86_64")
    set(ONNXRUNTIME_LIB_NAME "libonnxruntime.dylib")
elseif(UNIX)
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm64")
        set(ONNXRUNTIME_PLATFORM "linux-aarch64")
    else()
        set(ONNXRUNTIME_PLATFORM "linux-x64")
    endif()
    set(ONNXRUNTIME_LIB_NAME "libonnxruntime.so")
endif()

# ============================================
# 2. 下载 ONNXRuntime 预编译包
# ============================================
include(FetchContent)

if(WIN32)
  set(ONNXRUNTIME_URL 
      "https://github.com/microsoft/onnxruntime/releases/download/v${ONNXRUNTIME_VERSION}/onnxruntime-${ONNXRUNTIME_PLATFORM}-${ONNXRUNTIME_VERSION}.zip"
  )
else()
  set(ONNXRUNTIME_URL 
      "https://github.com/microsoft/onnxruntime/releases/download/v${ONNXRUNTIME_VERSION}/onnxruntime-${ONNXRUNTIME_PLATFORM}-${ONNXRUNTIME_VERSION}.tgz"
  )
endif()

message(STATUS "Fetching ONNXRuntime ${ONNXRUNTIME_VERSION} for ${ONNXRUNTIME_PLATFORM}")

FetchContent_Declare(
    onnxruntime
    URL ${ONNXRUNTIME_URL}
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_MakeAvailable(onnxruntime)

# ============================================
# 3. 创建 Imported Target
# ============================================
add_library(onnxruntime_lib SHARED IMPORTED)

# 设置头文件路径
set_target_properties(onnxruntime_lib PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${onnxruntime_SOURCE_DIR}/include"
)

# 根据平台设置库路径
if(WIN32)
    set_target_properties(onnxruntime_lib PROPERTIES
        IMPORTED_LOCATION "${onnxruntime_SOURCE_DIR}/lib/${ONNXRUNTIME_LIB_NAME}"
        IMPORTED_IMPLIB "${onnxruntime_SOURCE_DIR}/lib/${ONNXRUNTIME_IMPLIB_NAME}"
    )
else()
    set_target_properties(onnxruntime_lib PROPERTIES
        IMPORTED_LOCATION "${onnxruntime_SOURCE_DIR}/lib/${ONNXRUNTIME_LIB_NAME}"
    )
endif()


# 查找源文件
file(GLOB SOURCES "src/*.cpp")

# 创建可执行文件
add_executable(${PROJECT_NAME} ${SOURCES})

# 链接ONNX Runtime库
if(WIN32)
    target_link_libraries(${PROJECT_NAME} ${ONNXRUNTIME_SOURCE_DIR}/lib/onnxruntime.lib)
else()
    target_link_libraries(${PROJECT_NAME} ${ONNXRUNTIME_SOURCE_DIR}/lib/${ONNXRUNTIME_LIB_PREFIX}onnxruntime${ONNXRUNTIME_LIB_SUFFIX})
endif()