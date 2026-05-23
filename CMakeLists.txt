cmake_minimum_required(VERSION 3.10)
project(TextEditorUndoSystem)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON )

# 告诉编译器去 include 文件夹里找 .h 头文件
include_directories(include)

# 搜集 src 目录下所有的 .cpp 文件，存入 SOURCES 变量
file(GLOB_RECURSE SOURCES "src/*.cpp")

# 【关键修复】使用 ${SOURCES} 变量，把 src 里的文件全部编译进去！
add_executable(TextEditorUndoSystem ${SOURCES}
        src/Editor.cpp
        src/main.cpp)

# 解决中文 Windows 下控制台乱码的选项
add_compile_options("$<$<CXX_COMPILER_ID:GNU>:-fexec-charset=GBK>")