project(frame_plugin)
cmake_minimum_required(VERSION 2.8)

set(CMAKE_AUTOMOC ON)
enable_language(CXX)
	
find_package(Qt5Core)
find_package(Qt5Widgets)
find_package(Qt5Network)

add_definitions(-DNOMINMAX)
add_definitions(-DDB_PLUGIN)
add_definitions(${Qt5Core_DEFINITIONS})
add_definitions(${Qt5Widgets_DEFINITIONS})
add_definitions(${Qt5Network_DEFINITIONS})

include_directories(${Qt5Core_INCLUDES})
include_directories(${Qt5Widgets_INCLUDES})
include_directories(${Qt5Network_INCLUDES})
include_directories(${Boost_INCLUDE_DIRS})
include_directories($ENV{LOKI_HOME}/include)
include_directories(../../mongo_ctrl_v3 ../ ../../common_functions ../ ../../common_widgets ../../socket_rpc/include)

###
#if (NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
#    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Werror")
#endif()
find_package(libmongocxx REQUIRED)
include_directories(${LIBMONGOCXX_INCLUDE_DIRS})
###


set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${Qt5Core_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${Qt5Widgets_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${Qt5Network_EXECUTABLE_COMPILE_FLAGS}")
	
if(WIN32)
	set(MY_WIN_FLAG WIN32)
	set(CMAKE_CXX_FLAGS "/EHa /Zc:wchar_t")
	set(ADDITIONAL_LIBS ws2_32)
else()
	set(ADDITIONAL_LIBS pthread)
endif()
  
SET(MONPLUGIN_HEADERS FramePlugin.h XMLReader.h)
SET(MONPLUGIN_SOURCES FramePlugin.cpp XMLReader.cpp)

link_directories(${CMAKE_LIBRARY_OUTPUT_DIRECTORY} ${Boost_LIBRARY_DIRS})

add_library(frame_plugin SHARED ${MONPLUGIN_HEADERS} ${MONPLUGIN_SOURCES})
target_link_libraries (frame_plugin ${Qt5Core_LIBRARIES} ${Qt5Widgets_LIBRARIES}  ${Qt5Network_LIBRARIES}
                                      mongo_controller_v3 db_ctrl common_widgets frame_converter socket_rpc ${Boost_LIBRARIES} ${LIBMONGOCXX_LIBRARIES} ${ADDITIONAL_LIBS}) 

if(WIN32)
  qt5_use_modules(frame_plugin Core Widgets Network)
endif()
