project(common_functions)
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
	find_package (Qt5Script)
	find_package (Qt5ScriptTools)

		include_directories(${Boost_INCLUDE_DIRS})
include_directories(${Qt5Core_INCLUDES})
include_directories(${Qt5Gui_INCLUDES})
include_directories(${Qt5Widgets_INCLUDES})
include_directories(${Qt5Network_INCLUDES})
	include_directories(${Qt5Script_INCLUDES})
	include_directories(../../tools/QScintilla/core/Qt4)
	include_directories(${QT_QTSCRIPTTOOLS_INCLUDE_DIR})
	include_directories($ENV{MONGO_HOME}/include ../mongo_ctrl ../db_ctrl)

	add_definitions(-DSTATIC_LIBMONGOCLIENT)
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

file(GLOB COMMON_SOURCES *.cpp)
file(GLOB COMMON_HEADERS *.h *.hpp)

QT5_ADD_RESOURCES(RESOURCES common_functions.qrc)

add_library(common_functions ${COMMON_SOURCES} ${COMMON_HEADERS} ${RESOURCES})
target_link_libraries (common_functions ${Boost_LIBRARIES} ${Qt5Core_LIBRARIES} ${Qt5Gui_LIBRARIES} ${Qt5Widgets_LIBRARIES} ${Qt5Network_LIBRARIES} ${Qt5Script_LIBRARIES} qscintilla db_ctrl)


