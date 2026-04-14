# 设置最低 CMake 版本要求
cmake_minimum_required(VERSION 3.10)

# 设置项目名称和版本
project(ZhaJinHua VERSION 1.0.0)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${PROJECT_SOURCE_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${PROJECT_SOURCE_DIR})

# 设置编译选项（可选，用于调试）
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -Wall -Wextra")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

add_compile_definitions(_ENABLE_UTF8_SUPPORT)

if(MSVC)
    # MSVC 编译器 UTF-8 设置
    # /utf-8: 设置源字符集和执行字符集为 UTF-8
    # /source-charset:utf-8: 源文件编码
    # /execution-charset:utf-8: 执行字符集编码
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /utf-8")
    
    # 或者分开设置
    # add_compile_options(/source-charset:utf-8)
    # add_compile_options(/execution-charset:utf-8)
    
    # 控制台输出 UTF-8 支持
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
    add_compile_definitions(_UNICODE UNICODE)
    
elseif(APPLE)
    # macOS 默认使用 UTF-8，无需额外设置
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")
    
elseif(UNIX)
    # Linux 默认使用 UTF-8
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")
endif()

# ========== 平台检测和适配 ==========
if(MSVC)
    message(STATUS "Building with MSVC (Visual Studio) - UTF-8 encoding enabled")
    
    # 启用多线程编译
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /MP")
    
    # 调试信息格式
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /Zi /Od")
    else()
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /O2")
    endif()
    
elseif(APPLE)
    message(STATUS "Building on macOS - UTF-8 encoding")
    
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -O0")
    else()
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2")
    endif()
    
    # 设置 macOS 最低版本
    set(CMAKE_OSX_DEPLOYMENT_TARGET "10.13" CACHE STRING "Minimum OS X deployment version")
    
elseif(UNIX AND NOT APPLE)
    message(STATUS "Building on Linux/Unix - UTF-8 encoding")
    
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread")
    
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -O0")
    else()
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2")
    endif()
    
else()
    message(WARNING "Unknown platform, using default settings")
endif()

# 收集所有源文件
set(SOURCES
    Card.cpp
    Hand.cpp
    Player.cpp
    Rule.cpp
    UI.cpp
    Game.cpp
    main.cpp
    Deck.cpp
)

# 收集所有头文件（可选，用于 IDE 显示）
set(HEADERS
    Card.hh
    Hand.hh
    Player.hh
    Rule.hh
    UI.hh
    Game.hh
    Deck.hh
)

# 创建可执行文件
add_executable(zjh ${SOURCES} ${HEADERS})

# 设置包含目录（如果需要）
target_include_directories(zjh PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# 打印构建信息
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")