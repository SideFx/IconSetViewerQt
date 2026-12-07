cmake_minimum_required(VERSION 3.16)
#set(PROJECT_NAME "LibIconSet")
#project(${PROJECT_NAME})
set(CMAKE_CXX_STANDARD 20)
set(GO_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/..) 
set(OUTPUT_DIR ${CMAKE_CURRENT_BINARY_DIR}/bin)
file(MAKE_DIRECTORY ${OUTPUT_DIR})


# Platform dependent name
if(WIN32)
    set(GO_LIB_FILE libiconset.dll)
elseif(APPLE)
    set(GO_LIB_FILE libiconset.dylib)
else()
    set(GO_LIB_FILE libiconset.so)
endif()

# Custom command: Go-Library bauen
file(GLOB GO_SOURCES ${GO_SRC_DIR}/export/*.go)

# Custom command: Build Go-Library
find_program(GO_EXECUTABLE go REQUIRED)

add_custom_command(
    OUTPUT ${OUTPUT_DIR}/${GO_LIB_FILE}
    COMMAND ${GO_EXECUTABLE} build -buildmode=c-shared -o ${OUTPUT_DIR}/${GO_LIB_FILE} ${GO_SRC_DIR}/export
    WORKING_DIRECTORY ${GO_SRC_DIR}
    DEPENDS ${GO_SOURCES}
    COMMENT "Building Go shared library..."
)

add_custom_target(LibIconSet ALL
    DEPENDS ${OUTPUT_DIR}/${GO_LIB_FILE}
)

# Export für UI
set(LIBICONSET_LIB ${OUTPUT_DIR}/${GO_LIB_FILE} PARENT_SCOPE)
set(LIBICONSET_INCLUDE_DIRS ${GO_SRC_DIR}/export ${GO_SRC_DIR}/cpp-client PARENT_SCOPE)

