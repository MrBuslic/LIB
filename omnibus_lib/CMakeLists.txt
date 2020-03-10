project(omnibus_lib)
cmake_minimum_required(VERSION 2.8)

#enable_language(CXX)

#file(TO_NATIVE_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${CMAKE_BUILD_TYPE}" COMMON_BIN_DIR)
#file(TO_NATIVE_PATH "${PROJECT_SOURCE_DIR}" COMMON_PR_DIR)

	set(CMAKE_AUTOMOC ON)

	include_directories(${Boost_INCLUDE_DIRS})
	find_package(Qt5Core)
	include_directories($ENV{LOKI_HOME}/include)
        include_directories(${Qt5Core_INCLUDES})

	add_definitions(${Qt5Core_DEFINITIONS})

	set(CMAKE_CXX_FLAGS "${Qt5Core_EXECUTABLE_COMPILE_FLAGS}")
	if(WIN32)
		set(CMAKE_CXX_FLAGS "/EHa")
                include_directories( $ENV{OMNIBUS_HOME}/include )
                link_directories($ENV{OMNIBUS_HOME}/lib)
		set(ADDITIONAL_LIBS BTI1553.LIB BTICARD.LIB)
	else()
                include_directories( $ENV{OMNIBUS_HOME} )
                link_directories($ENV{OMNIBUS_HOME})

		set(ADDITIONAL_LIBS btiCard bti1553 pthread)
	endif()
	
FILE(GLOB MON_LIB_CPP "*.cpp")
FILE(GLOB MON_LIB_H "*.h")

add_library(omnibus_lib ${MON_LIB_H} ${MON_LIB_CPP})
target_link_libraries (omnibus_lib ${Qt5Core_LIBRARIES} ${ADDITIONAL_LIBS})
