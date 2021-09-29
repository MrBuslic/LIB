project("db_ctrl")
cmake_minimum_required(VERSION 2.8)

set(CMAKE_AUTOMOC ON)
enable_language(CXX)

find_package(Qt5Core)
find_package(Qt5Gui)
find_package(Qt5Widgets)
find_package(Qt5Network)
	find_package (Qt5Script)
	find_package (Qt5ScriptTools)

add_definitions(${Qt5Core_DEFINITIONS})
add_definitions(${Qt5Network_DEFINITIONS})
add_definitions(-DNOMINMAX)

include_directories(${Qt5Core_INCLUDES})
include_directories(${Qt5Gui_INCLUDES}) 
include_directories(${Qt5Widgets_INCLUDES})
include_directories(${Qt5Network_INCLUDES})
	include_directories(${Qt5Script_INCLUDES})

include_directories(${Boost_INCLUDE_DIRS})
include_directories(../mongo_ctrl ../mongo_ctrl_v3 ../common_functions ${PROJECT_SOURCE_DIR})
#include_directories($ENV{MONGO_HOME}/include/libmongoc-1.0 $ENV{MONGO_HOME}/include/libbson-1.0 $ENV{MONGO_HOME}/include/mongocxx/v_noabi $ENV{MONGO_HOME}/include/bsoncxx/v_noabi)


set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${Qt5Core_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${Qt5Widgets_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${Qt5Network_EXECUTABLE_COMPILE_FLAGS}")

###
#if (NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
#    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Werror")
#endif()
find_package(libmongocxx REQUIRED)
include_directories(${LIBMONGOCXX_INCLUDE_DIRS})
###

if(WIN32)
	set(MY_WIN_FLAG WIN32)
	set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /EHa /Zc:wchar_t")
	set(ADDITIONAL_LIBS ws2_32)
else()
	set(ADDITIONAL_LIBS pthread)
endif()

file(GLOB DBCTRL_SOURCES *.cpp)
file(GLOB DBCTRL_HEADERS *.h *.hpp)
file(GLOB DBCTRL_MONGO_SOURCES mongo/*.cpp)
file(GLOB DBCTRL_MONGO_HEADERS mongo/*.h mongo/*.hpp)

file(GLOB DBCTRL_MONGO_V3_SOURCES mongo_v3/*.cpp)
file(GLOB DBCTRL_MONGO_V3_HEADERS mongo_v3/*.h mongo_v3/*.hpp)


source_group(mongo FILES ${DBCTRL_MONGO_SOURCES} ${DBCTRL_MONGO_HEADERS})
source_group(mongo_v3 FILES ${DBCTRL_MONGO_V3_SOURCES} ${DBCTRL_MONGO_V3_HEADERS})


link_directories(${CMAKE_LIBRARY_OUTPUT_DIRECTORY} ${Boost_LIBRARY_DIRS} $ENV{MONGO_HOME}/lib)

add_library(db_ctrl ${DBCTRL_SOURCES} ${DBCTRL_HEADERS} ${DBCTRL_MONGO_V3_SOURCES} ${DBCTRL_MONGO_V3_HEADERS})
target_link_libraries (db_ctrl ${Qt5Core_LIBRARIES} ${Qt5Network_LIBRARIES} ${Qt5Script_LIBRARIES} common_functions mongo_controller_v3 ${LIBMONGOCXX_LIBRARIES} ${Boost_LIBRARIES} ${ADDITIONAL_LIBS} )

if(WIN32)
  qt5_use_modules(db_ctrl Core Network)
endif()

add_subdirectory(MonitorPlugin)
add_subdirectory(ProtocolPlugin)
add_subdirectory(FramePlugin)
add_subdirectory(ATPlugin)
add_subdirectory(MTPlugin)
add_subdirectory(TMPlugin)
add_subdirectory(M2Plugin)
add_subdirectory(EFTSPlugin)
add_subdirectory(IKSPlugin)
add_subdirectory(Narabotka_iksaPlugin)