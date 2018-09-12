project(rpc_parser)
cmake_minimum_required(VERSION 2.8)

set(CMAKE_AUTOMOC ON)
find_package(Qt5Core)
include_directories(${Qt5Core_INCLUDES})
add_definitions(${Qt5Core_DEFINITIONS})

set(CMAKE_CXX_FLAGS "${Qt5Core_EXECUTABLE_COMPILE_FLAGS}")
if(WIN32)
	set(CMAKE_CXX_FLAGS "/EHa")
endif()

SET(RPC_PARSER_SOURCES rpc_parser.cpp form_srv_cpp.cpp form_srv_h.cpp form_client_cpp.cpp form_client_h.cpp parse.cpp rpc_header.h)

add_executable(rpc_parser ${RPC_PARSER_SOURCES})
target_link_libraries (rpc_parser ${Qt5Core_LIBRARIES})
