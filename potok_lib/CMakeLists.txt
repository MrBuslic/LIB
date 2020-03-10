project(potok_lib)
cmake_minimum_required(VERSION 2.8)

#enable_language(CXX)

#file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
#file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)

	set(CMAKE_AUTOMOC ON)

	include_directories(${Boost_INCLUDE_DIRS})
	find_package(Qt5Core)
        find_package(Qt5Gui)
        find_package(Qt5Widgets)
        find_package(Qt5Network)
        include_directories(${Qt5Gui_INCLUDES})
        include_directories(${Qt5Widgets_INCLUDES})
        include_directories(${Qt5Network_INCLUDES})
	include_directories($ENV{LOKI_HOME}/include)
        include_directories(${Qt5Core_INCLUDES} $ENV{POTOK_HOME}/include ../mongo_ctrl_v3 ../db_ctrl ../common_functions)
	link_directories($ENV{POTOK_HOME}/lib)
	add_definitions(${Qt5Core_DEFINITIONS})
        add_definitions(${Qt5Network_DEFINITIONS})
add_definitions(-DNOMINMAX)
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
		set(CMAKE_CXX_FLAGS "/EHa")
		#set(ADDITIONAL_LIBS BTI1553.LIB BTICARD.LIB)
	else()
		#set(ADDITIONAL_LIBS btiCard bti1553 pthread)
		set(ADDITIONAL_LIBS potok)
	endif()

FILE(GLOB POTOK_LIB_CPP "*.cpp")
FILE(GLOB POTOK_LIB_H "*.h")

add_library(potok_lib ${POTOK_LIB_H} ${POTOK_LIB_CPP})
target_link_libraries (potok_lib ${Qt5Core_LIBRARIES} ${Qt5Network_LIBRARIES} ${ADDITIONAL_LIBS} ${LIBMONGOCXX_LIBRARIES} common_functions)
if(WIN32)
  qt5_use_modules(potok_lib Core Network)
endif()
