cmake_minimum_required(VERSION 3.10)
project(BookManagementSystem)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 收集所有源文件
set(SOURCES
    main.cpp
    BookManager.cpp
    Admin.cpp
)

# 收集所有头文件
set(HEADERS
    Book.h
    BookManager.h
    Admin.h
)

# 创建可执行文件
add_executable(BookManagementSystem ${SOURCES} ${HEADERS})

# 设置输出目录
set_target_properties(BookManagementSystem PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
