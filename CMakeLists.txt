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