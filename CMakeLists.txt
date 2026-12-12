cmake_minimum_required(VERSION 3.15)
set(CMAKE_POLICY_VERSION_MINIMUM 3.15)

project(cube2asm LANGUAGES C CXX)

add_executable(cube2asm
	"src/cube.cpp"
	"src/fm_instruments.cpp"
	"src/helpers.cpp"
	"src/main.cpp"
	"src/sound.cpp"
)

if(NOT MSVC)
	target_link_libraries(cube2asm PRIVATE m)
endif()
