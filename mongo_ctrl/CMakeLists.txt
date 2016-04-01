SET_PROPERTY(GLOBAL PROPERTY USE_FOLDERS ON)

project("mongo_controller")

cmake_minimum_required(VERSION 2.8)
	
  add_definitions(-DSTATIC_LIBMONGOCLIENT -DWIN32)
  
	set(Boost_USE_STATIC_LIBS   ON)
	set(Boost_USE_MULTITHREADED ON)
  set(BOOST_LIBRARYDIR ${BOOST_ROOT}/stage/lib/)
  
	find_package (Boost 1.55.0 REQUIRED)
  #find_package( Boost 1.55.0 COMPONENTS thread filesystem system REQUIRED)
	set(CMAKE_AUTOMOC ON)
	find_package(Qt5Core)
	find_package(Qt5Widgets)   

	include_directories(${Boost_INCLUDE_DIRS})
	include_directories(${Qt5Core_INCLUDES})
	include_directories(${Qt5Widgets_INCLUDES})
  include_directories(${DRIVER_HEADERS})
  include_directories(include)
	
	add_definitions(${Qt5Core_DEFINITIONS})
	add_definitions(${Qt5Widgets_DEFINITIONS})
                                                                                 
  if (NOT DEFINED CMAKE_BUILD_TYPE)
	 SET(CMAKE_BUILD_TYPE "Debug")
  endif()
  
	add_definitions(${CTRL_PROPS})
  #message("CMAKE_BINARY_DIR   :  ${CMAKE_BINARY_DIR}")
  
  set(DRIVER_LIB_PATH "$ENV{MONGO_HOME}/${CMAKE_BUILD_TYPE}")
  
  link_directories($ENV{MONGO_HOME}/lib ${Boost_LIBRARY_DIRS} $ENV{MONGO_HOME}/lib)     

	set(CMAKE_CXX_FLAGS "${Qt5Widgets_EXECUTABLE_COMPILE_FLAGS}")
	set(CMAKE_CXX_FLAGS "${Qt5Core_EXECUTABLE_COMPILE_FLAGS}")
	set(CMAKE_CXX_FLAGS  "/EHa /Zc:wchar_t-")
	
	add_library(mongo_controller mongo_controller.h mongo_controller.cpp)
	target_link_libraries(mongo_controller ${Boost_LIBRARIES} ${Qt5Widgets_LIBRARIES} 
                        ${Qt5Core_LIBRARIES} ${MONGO_LIB_NAME} ws2_32.lib)

	qt5_use_modules(mongo_controller Core Widgets)
