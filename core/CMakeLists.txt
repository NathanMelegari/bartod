cmake_minimum_required(VERSION 3.28)
project(Bartod VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(BartodCoreModule)

set(BTD_CORE_SOURCES
	src/game.cpp
	src/entity.cpp
	src/scene.cpp
)

set(BTD_CORE_HEADERS
	include/game.hpp
	include/entity.hpp
	include/scene.hpp
)

target_sources(BartodCoreModule
	PRIVATE
		${BTD_CORE_SOURCES}
	PUBLIC
		FILE_SET HEADERS
		BASE_DIRS include
		FILES
			${BTD_CORE_HEADERS}
)

target_compile_features(BartodCoreModule PUBLIC cxx_std_20)
