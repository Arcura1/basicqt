cmake_minimum_required(VERSION 3.21)

project(MyQtProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
)

add_executable(MyQtProject
    src/main.cpp
)

target_link_libraries(MyQtProject PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)
