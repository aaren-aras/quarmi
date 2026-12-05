cmake_minimum_required (VERSION 3.20)
project(quarmi LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20) # C++20
set(CMAKE_CXX_STANDARD_REQUIRED ON) 
set(CMAKE_AUTOMOC ON) # use Qt's moc tool

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(quarmi
	src/main.cpp
	src/window.hpp
	src/window.cpp
)

target_link_libraries(quarmi PRIVATE Qt6::Widgets)

# TODO: Add tests and install targets if needed.
