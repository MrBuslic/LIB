project(frame_converter)
cmake_minimum_required(VERSION 2.8)

set(CMAKE_AUTOMOC ON)
include_directories($ENV{LOKI_HOME}/include)	

	find_package (Boost 1.55.0 REQUIRED)
	if(NOT DEFINED WIN32)
	  find_package(Boost 1.55.0 COMPONENTS thread filesystem system regex REQUIRED)
	endif()

find_package(Qt5Core)
find_package(Qt5Gui)
find_package(Qt5Widgets)
find_package(Qt5Network)

include_directories(${Boost_INCLUDE_DIRS})
include_directories(${Qt5Core_INCLUDES})
include_directories(${Qt5Gui_INCLUDES})
include_directories(${Qt5Widgets_INCLUDES})
include_directories(${Qt5Network_INCLUDES})
include_directories(fm_o1_dll)
include_directories(../socket_rpc/include)


add_definitions(${Qt5Core_DEFINITIONS})
add_definitions(${Qt5Gui_DEFINITIONS})
add_definitions(${Qt5Widgets_DEFINITIONS})
add_definitions(${Qt5Network_DEFINITIONS})

set(CMAKE_CXX_FLAGS "${Qt5Core_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${Qt5Gui_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${Qt5Widgets_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${Qt5Network_EXECUTABLE_COMPILE_FLAGS}")
if(WIN32)
	set(CMAKE_CXX_FLAGS "/EHa")
endif()

file(GLOB FRAME_CONVERTER_SOURCES *.cpp)
file(GLOB FRAME_CONVERTER_HEADERS *.h *.hpp)

add_subdirectory(fm_o1_dll)

add_library(frame_converter ${FRAME_CONVERTER_SOURCES} ${FRAME_CONVERTER_HEADERS} )
target_link_libraries (frame_converter ${Boost_LIBRARIES} ${Qt5Core_LIBRARIES} ${Qt5Gui_LIBRARIES} ${Qt5Widgets_LIBRARIES} ${Qt5Network_LIBRARIES} fm_o1_dll socket_rpc)

