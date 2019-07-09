project(common_functions)
cmake_minimum_required(VERSION 2.8)

set(CMAKE_AUTOMOC ON)
include_directories($ENV{LOKI_HOME}/include)	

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
	include_directories(../mongo_ctrl ../mongo_ctrl_v3 ../db_ctrl)
#	include_directories($ENV{MONGO_HOME}/include/libmongoc-1.0 $ENV{MONGO_HOME}/include/libbson-1.0 $ENV{MONGO_HOME}/include/mongocxx/v_noabi $ENV{MONGO_HOME}/include/bsoncxx/v_noabi)
include_directories(${PROJECT_SOURCE_DIR})

add_definitions(${Qt5Core_DEFINITIONS})
add_definitions(${Qt5Gui_DEFINITIONS})
add_definitions(${Qt5Widgets_DEFINITIONS})
add_definitions(${Qt5Network_DEFINITIONS})
add_definitions(-DNOMINMAX)
###
#if (NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
#    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Werror")
#endif()
find_package(libmongocxx-static REQUIRED)
include_directories(${LIBMONGOCXX_STATIC_INCLUDE_DIRS})
###

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${Qt5Core_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${Qt5Gui_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${Qt5Widgets_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${Qt5Network_EXECUTABLE_COMPILE_FLAGS}")
if(WIN32)
	set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /EHa")
endif()

file(GLOB COMMON_SOURCES *.cpp)
file(GLOB COMMON_HEADERS *.h *.hpp)

QT5_ADD_RESOURCES(RESOURCES common_functions.qrc)

add_library(common_functions ${COMMON_SOURCES} ${COMMON_HEADERS} ${RESOURCES})
target_link_libraries (common_functions ${Boost_LIBRARIES} ${Qt5Core_LIBRARIES} ${Qt5Gui_LIBRARIES} ${Qt5Widgets_LIBRARIES} ${Qt5Network_LIBRARIES} ${Qt5Script_LIBRARIES} qscintilla db_ctrl ${LIBMONGOCXX_STATIC_LIBRARIES})
target_compile_definitions(common_functions PRIVATE ${LIBMONGOCXX_STATIC_DEFINITIONS})


