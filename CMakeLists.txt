cmake_minimum_required(VERSION 3.10.0)
project(LR VERSION 0.1.0 LANGUAGES C)

option(DEBUG "enable compiler debug flags and a DEBUG preprocessor definition" OFF)

message("\n## Lib Robot 2\n")

if (DEBUG)
set(LR_COMPILER_FLAGS "-g -Wall -Wextra -Wno-unused-parameter -u _printf_float")
else()
set(LR_COMPILER_FLAGS "-Wall -Wextra -Wno-unused-parameter -u _printf_float")
endif()
set(CMAKE_C_FLAGS  "${CMAKE_C_FLAGS} ${LR_COMPILER_FLAGS}")

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

set(CMAKE_PROJECT_NAME lr)
add_library(${CMAKE_PROJECT_NAME} STATIC)

set(LR_INCLUDE_DIRECTORIES 
	${CMAKE_CURRENT_LIST_DIR}/inc/
	PARENT_SCOPE
	)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE

	${CMAKE_CURRENT_LIST_DIR}/inc/
	${CMAKE_CURRENT_LIST_DIR}/cglm/include/
)

target_sources(${CMAKE_PROJECT_NAME} PRIVATE

	${CMAKE_CURRENT_LIST_DIR}/src/lr_mathfunc.c
)

