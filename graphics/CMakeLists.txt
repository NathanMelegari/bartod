cmake_minimum_required(VERSION 3.28)
project(Bartod VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BTD_BACKEND_GLES3 "Use OpenGL ES 3 Backend" ON)
option(BTD_BACKEND_GLAD "Use GLAD Backend" OFF)

if(BTD_BACKEND_GLES3 AND BTD_BACKEND_GLAD)
	message(FATAL_ERROR "Select only one graphics backend.")

elseif(NOT BTD_BACKEND_GLES3 AND NOT BTD_BACKEND_GLAD)
	message(FATAL_ERROR "You must select a graphics backend.")
endif()

set(BTD_GRAPHICS_SOURCES
	src/renderer.cpp
	src/texture.cpp
)

set(BTD_GRAPHICS_HEADERS
	include/renderer.hpp
	include/texture.hpp
)

if(BTD_BACKEND_GLES3)
	list(APPEND BTD_GRAPHICS_SOURCES
		backend/renderer_sdl3_opengles.cpp
		backend/texture_sdl3_opengles.cpp
	)

	list(APPEND BTD_GRAPHICS_HEADERS
		backend/renderer_sdl3_opengles.hpp
		backend/texture_sdl3_opengles.hpp
	)

	set(BTD_GRAPHICS_DEFINITION BTD_BACKEND_GLES3)
elseif(BTD_BACKEND_GLAD)
	list(APPEND BTD_GRAPHICS_SOURCES
		backend/renderer_sdl3_opengles.cpp
		backend/texture_sdl3_opengles.cpp
	)

	list(APPEND BTD_GRAPHICS_HEADERS
		backend/renderer_sdl3_opengles.hpp
		backend/texture_sdl3_opengles.hpp
		../external/glad/include/glad/glad.h
	)

	set(BTD_GRAPHICS_DEFINITION BTD_BACKEND_GLAD)
endif()

add_library(BartodGraphicsModule)

target_sources(BartodGraphicsModule
	PRIVATE
		${BTD_GRAPHICS_SOURCES}
	PUBLIC
		FILE_SET HEADERS
		BASE_DIRS include backend
		FILES ${BTD_GRAPHICS_HEADERS}
)

target_compile_features(BartodGraphicsModule PUBLIC cxx_std_20)
target_compile_definitions(BartodGraphicsModule PUBLIC ${BTD_GRAPHICS_DEFINITION})
