project("mongo_controller")
cmake_minimum_required(VERSION 2.8)

set(CMAKE_AUTOMOC ON)
enable_language(CXX)

set(Boost_USE_STATIC_LIBS   ON)
set(Boost_USE_MULTITHREADED ON)
set(BOOST_LIBRARYDIR ${BOOST_ROOT}/stage/lib/)

find_package (Boost 1.55.0 REQUIRED)
find_package(Boost 1.55.0 COMPONENTS thread filesystem system regex REQUIRED)
find_package(Qt5Core)
find_package(Qt5Widgets)   

include_directories(${Boost_INCLUDE_DIRS})
include_directories(${Qt5Core_INCLUDES})
include_directories(${Qt5Widgets_INCLUDES})
include_directories(${DRIVER_HEADERS})
include_directories($ENV{MONGO_HOME}/include)
	
add_definitions(-DSTATIC_LIBMONGOCLIENT)
add_definitions(${Qt5Core_DEFINITIONS})
add_definitions(${Qt5Widgets_DEFINITIONS})
                                                                                 
if (NOT DEFINED CMAKE_BUILD_TYPE)
	SET(CMAKE_BUILD_TYPE "Debug")
endif()

if(NOT DEFINED MONGO_LIB_NAME)
	if(WIN32)
		if (${CMAKE_BUILD_TYPE} MATCHES "Debug")
			set(MONGO_LIB_NAME libmongoclient-gd.lib)
		else()	
			set(MONGO_LIB_NAME libmongoclient.lib)
		endif()
	else()
		set(MONGO_LIB_NAME libmongoclient.a)
	endif()
endif()

set(CMAKE_CXX_FLAGS "${Qt5Widgets_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${Qt5Core_EXECUTABLE_COMPILE_FLAGS}")

if(WIN32)
  set(CMAKE_CXX_FLAGS  "/EHa /Zc:wchar_t-")
	set(ADDITIONAL_LIBS ws2_32.lib)
endif()

link_directories(${Boost_LIBRARY_DIRS} $ENV{MONGO_HOME}/lib)     

add_library(mongo_controller mongo_controller.h mongo_controller.cpp)
target_link_libraries(mongo_controller ${Boost_LIBRARIES} ${Qt5Widgets_LIBRARIES} 
                                ${Qt5Core_LIBRARIES} ${MONGO_LIB_NAME} ${ADDITIONAL_LIBS})
if(WIN32)
	qt5_use_modules(mongo_controller Core Widgets)
endif()