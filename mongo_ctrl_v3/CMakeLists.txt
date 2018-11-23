project("mongo_controller")
cmake_minimum_required(VERSION 2.8)

set(CMAKE_AUTOMOC ON)
enable_language(CXX)


find_package(Qt5Core)
find_package(Qt5Widgets)   

include_directories(${Boost_INCLUDE_DIRS})
include_directories(${Qt5Core_INCLUDES})
include_directories(${Qt5Widgets_INCLUDES})
include_directories(${DRIVER_HEADERS})
include_directories($ENV{MONGO_HOME}/include/libmongoc-1.0 $ENV{MONGO_HOME}/include/libbson-1.0 $ENV{MONGO_HOME}/include/mongocxx/v_noabi $ENV{MONGO_HOME}/include/bsoncxx/v_noabi)

add_definitions(${Qt5Core_DEFINITIONS})
add_definitions(${Qt5Widgets_DEFINITIONS})
add_definitions(-DNOMINMAX)
                                                                                 
if (NOT DEFINED CMAKE_BUILD_TYPE)
	SET(CMAKE_BUILD_TYPE "Debug")
endif()

set(CMAKE_CXX_FLAGS "${Qt5Widgets_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${Qt5Core_EXECUTABLE_COMPILE_FLAGS}")

if(WIN32)
  set(CMAKE_CXX_FLAGS  "/EHa /Zc:wchar_t")
	set(ADDITIONAL_LIBS ws2_32.lib Secur32.lib Crypt32.lib BCrypt.lib Dnsapi.lib)
endif()

link_directories(${Boost_LIBRARY_DIRS} $ENV{MONGO_HOME}/lib)     

add_library(mongo_controller_v3 mongo_controller_v3.h mongo_controller_v3.cpp)
target_link_libraries(mongo_controller_v3 ${Boost_LIBRARIES} ${Qt5Widgets_LIBRARIES} 
                                ${Qt5Core_LIBRARIES} bsoncxx-static mongocxx-static bson-static-1.0 mongoc-static-1.0 ${ADDITIONAL_LIBS})
if(WIN32)
	qt5_use_modules(mongo_controller_v3 Core Widgets)
endif()