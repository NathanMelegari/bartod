cmake_minimum_required(VERSION 3.28)
project(Bartod VERSION 0.1)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(Bartod INTERFACE)

target_compile_features(Bartod INTERFACE cxx_std_20)
target_link_libraries(Bartod INTERFACE
	BartodCoreModule
	BartodGraphicsModule
	BartodIOModule
)
