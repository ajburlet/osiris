cmake_minimum_required(VERSION 3.25)

#
# Check if in-source build is taking place.
#
if ("${CMAKE_BINARY_DIR}" STREQUAL "${CMAKE_SOURCE_DIR}")
	message(FATAL_ERROR "In-source builds should be avoided. \n"
			    "Create a build directory and run cmake from there.")
endif ()

#
# needed to force MSVC runtime library setting in SDK tests
#
cmake_policy(SET CMP0091 NEW)

#
# Project definitions
#
project(Osiris)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

#
# other dependencies
#
add_subdirectory(dependencies/freetype2)
add_subdirectory(dependencies/googletest)
add_subdirectory(dependencies/glfw)

find_package(Python COMPONENTS Interpreter REQUIRED)
set(GLAD_GENERATED_DIR "${CMAKE_CURRENT_BINARY_DIR}/gladsources/glad_gl_core_46")
execute_process(
	COMMAND ${Python_EXECUTABLE} -m glad
		--out-path "${GLAD_GENERATED_DIR}"
		--api gl:core=4.6
		--reproducible
		c
	WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}/dependencies/glad"
	RESULT_VARIABLE GLAD_GENERATION_RESULT
	OUTPUT_VARIABLE GLAD_GENERATION_OUTPUT
	ERROR_VARIABLE GLAD_GENERATION_ERROR
)
if(NOT GLAD_GENERATION_RESULT STREQUAL "0")
	message(FATAL_ERROR
		"GLAD generation failed. Install dependencies/glad/requirements.txt.\n"
		"${GLAD_GENERATION_OUTPUT}${GLAD_GENERATION_ERROR}")
endif()

add_library(glad_gl_core_46 STATIC "${GLAD_GENERATED_DIR}/src/gl.c")
target_include_directories(glad_gl_core_46 PUBLIC "${GLAD_GENERATED_DIR}/include")
target_link_libraries(glad_gl_core_46 PUBLIC ${CMAKE_DL_LIBS})

#
# SDK & Demo
#
add_subdirectory(OsirisSDK)
add_subdirectory(OsirisDemo)
