project("db_ctrl")
cmake_minimum_required(VERSION 2.8)

set(CMAKE_AUTOMOC ON)
enable_language(CXX)

find_package (Boost 1.55.0 REQUIRED)
if(NOT DEFINED WIN32)
  find_package(Boost 1.55.0 COMPONENTS thread filesystem system regex REQUIRED)
 endif()
find_package(Qt5Core)
find_package(Qt5Network)

add_definitions(-DSTATIC_LIBMONGOCLIENT)
add_definitions(${Qt5Core_DEFINITIONS})
add_definitions(${Qt5Network_DEFINITIONS})

include_directories(${Qt5Core_INCLUDES})
include_directories(${Qt5Network_INCLUDES})

include_directories(${Boost_INCLUDE_DIRS})
include_directories($ENV{LOKI_HOME}/include)
include_directories($ENV{MONGO_HOME}/include ../mongo_ctrl ../common_functions ${PROJECT_SOURCE_DIR})

set(CMAKE_CXX_FLAGS "${Qt5Core_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${Qt5Widgets_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${Qt5Network_EXECUTABLE_COMPILE_FLAGS}")

if(WIN32)
	set(MY_WIN_FLAG WIN32)
	set(CMAKE_CXX_FLAGS "/EHa /Zc:wchar_t-")
	set(ADDITIONAL_LIBS ws2_32)
else()
	set(ADDITIONAL_LIBS pthread mongoclient)
endif()

file(GLOB DBCTRL_SOURCES *.cpp)
file(GLOB DBCTRL_HEADERS *.h *.hpp)
file(GLOB DBCTRL_MONGO_SOURCES mongo/*.cpp)
file(GLOB DBCTRL_MONGO_HEADERS mongo/*.h mongo/*.hpp)

source_group(mongo FILES ${DBCTRL_MONGO_SOURCES} ${DBCTRL_MONGO_HEADERS})

link_directories(${CMAKE_LIBRARY_OUTPUT_DIRECTORY} ${Boost_LIBRARY_DIRS} $ENV{MONGO_HOME}/lib)

add_library(db_ctrl ${DBCTRL_SOURCES} ${DBCTRL_HEADERS} ${DBCTRL_MONGO_SOURCES} ${DBCTRL_MONGO_HEADERS})
target_link_libraries (db_ctrl ${Qt5Core_LIBRARIES} ${Qt5Network_LIBRARIES} mongo_controller common_functions ${Boost_LIBRARIES} ${ADDITIONAL_LIBS} )

if(WIN32)
  qt5_use_modules(db_ctrl Core Network)
endif()

