project(socket_rpc)
cmake_minimum_required(VERSION 2.8)

#enable_language(CXX)

#file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
#file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)

	set(CMAKE_AUTOMOC ON)
	include_directories($ENV{LOKI_HOME}/include)	

	find_package(Qt5Core)
	find_package(Qt5Gui)
	find_package(Qt5Widgets)
	find_package(Qt5Network)
	include_directories(${Qt5Core_INCLUDES})
	include_directories(${Qt5Gui_INCLUDES})
	include_directories(${Qt5Widgets_INCLUDES})
	include_directories(${Qt5Network_INCLUDES})
	include_directories(${socket_rpc_SOURCE_DIR}/include)
	add_definitions(${Qt5Core_DEFINITIONS})
	add_definitions(${Qt5Gui_DEFINITIONS})
	add_definitions(${Qt5Widgets_DEFINITIONS})
	add_definitions(${Qt5Network_DEFINITIONS})

	set(CMAKE_CXX_FLAGS "${Qt5Core_EXECUTABLE_COMPILE_FLAGS}")
	set(CMAKE_CXX_FLAGS "${Qt5Gui_EXECUTABLE_COMPILE_FLAGS}")
	set(CMAKE_CXX_FLAGS "${Qt5Widgets_EXECUTABLE_COMPILE_FLAGS}")
	set(CMAKE_CXX_FLAGS "${Qt5Network_EXECUTABLE_COMPILE_FLAGS}")
	set(CMAKE_CXX_FLAGS "/EHa")

SET(RPC_SOURCES socket_rpc.cpp include/socket_rpc.h include/rpc_loger.h)

add_library(socket_rpc ${RPC_SOURCES})
target_link_libraries (socket_rpc ${Qt5Core_LIBRARIES} ${Qt5Gui_LIBRARIES} ${Qt5Widgets_LIBRARIES} ${Qt5Network_LIBRARIES})
