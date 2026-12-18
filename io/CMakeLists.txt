cmake_minimum_required(VERSION 3.28)
project(Bartod VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(BartodIOModule)

set(BTD_IO_SOURCES
	src/input_manager.cpp
	backend/sdl3_input_manager.cpp
	backend/sdl3_keyboard.cpp
	backend/sdl3_mouse.cpp
)

set(BTD_IO_HEADERS
	include/input_manager.hpp
	include/keyboard.hpp
	include/mouse.hpp
	backend/sdl3_input_manager.hpp
	backend/sdl3_keyboard.hpp
	backend/sdl3_mouse.hpp
)

target_sources(BartodIOModule
	PRIVATE
		${BTD_IO_SOURCES}
	PUBLIC
		FILE_SET HEADERS
		BASE_DIRS include backend
		FILES
			${BTD_IO_HEADERS}
)

target_compile_features(BartodIOModule PUBLIC cxx_std_20)
