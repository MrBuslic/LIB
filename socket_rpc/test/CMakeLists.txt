
project(RPC_TEST)
cmake_minimum_required(VERSION 2.8)

#enable_language(C)
set(CMAKE_AUTOMOC ON)
set(UNMDS32_SOURCES unmds32.cpp)
include_directories($ENV{LOKI_HOME}/include)	

find_package(Qt5Core)
find_package(Qt5Gui)
find_package(Qt5Widgets)
find_package(Qt5Network)
include_directories(${Qt5Core_INCLUDES})
include_directories(${Qt5Test_INCLUDES})
include_directories(${Qt5Gui_INCLUDES})
include_directories(${Qt5Widgets_INCLUDES})
include_directories(${Qt5Network_INCLUDES})
include_directories(${RPC_TEST_SOURCE_DIR}/../include)        
include_directories(${RPC_TEST_SOURCE_DIR}/../../interfaces)        
add_definitions(${Qt5Core_DEFINITIONS})
add_definitions(${Qt5Gui_DEFINITIONS})
add_definitions(${Qt5Test_DEFINITIONS})
add_definitions(${Qt5Widgets_DEFINITIONS})
add_definitions(${Qt5Network_DEFINITIONS})

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${Qt5Core_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${Qt5Gui_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${Qt5Test_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${Qt5Widgets_EXECUTABLE_COMPILE_FLAGS}")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${Qt5Network_EXECUTABLE_COMPILE_FLAGS}")
if(WIN32)
	set(CMAKE_CXX_FLAGS "/MP /EHa /Zc:wchar_t /wd\"4503\"")
endif()

set(TEST_CLIENT_SOURCES test_rpc_client.h test_rpc_client.cpp test_server_rpc.h test_server_rpc.cpp)                                            
include_directories($ENV{VISA_HOME}include)
include_directories(${Boost_INCLUDE_DIRS})
include_directories(../../db_ctrl)
include_directories(../../common_functions)
include_directories(../../mongo_ctrl_v3)
#include_directories($ENV{MONGO_HOME}/include/libmongoc-1.0 $ENV{MONGO_HOME}/include/libbson-1.0 $ENV{MONGO_HOME}/include/mongocxx/v_noabi $ENV{MONGO_HOME}/include/bsoncxx/v_noabi)

###
#if (NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
#    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Werror")
#endif()
find_package(libmongocxx REQUIRED)
include_directories(${LIBMONGOCXX_INCLUDE_DIRS})
###
add_definitions(-DNOMINMAX)

link_directories(${CMAKE_LIBRARY_OUTPUT_DIRECTORY} ${Boost_LIBRARY_DIRS} 
                                                            $ENV{OMNIBUS_HOME}/lib $ENV{MONGO_HOME}/lib
                                                            $ENV{VISA_LIBS})
add_executable(test_rpc_client ${TEST_CLIENT_SOURCES})
target_link_libraries(test_rpc_client ${QT_LIBRARIES}  socket_rpc)                                                        
qt5_use_modules(test_rpc_client Core Widgets Gui Network Test)

set(TEST_SERVER_SOURCES test_rpc_server.h test_rpc_server.cpp test_server_socket_rpc.h test_server_socket_rpc.cpp Operatory_testirovaniya_SPO_AIK.cpp)
add_executable(test_rpc_server WIN32 ${TEST_SERVER_SOURCES})
target_link_libraries(test_rpc_server ${QT_LIBRARIES} socket_rpc ${LIBMONGOCXX_LIBRARIES} common_functions db_ctrl mongo_controller_v3)

qt5_use_modules(test_rpc_server Core Widgets Gui Network)

ADD_CUSTOM_COMMAND(TARGET test_rpc_server
	PRE_BUILD
	COMMAND rpc_parser ${PROJECT_SOURCE_DIR}/test_rpc_server.h ${PROJECT_SOURCE_DIR} test_server
)

add_dependencies(test_rpc_client test_rpc_server)

QT5_ADD_RESOURCES(TEST_SERVER_RESOURCES test_server.qrc)

set (TEST_SERVER_plugin_SOURCES test_server_plugin.h  test_server_plugin.cpp ${PROJECT_SOURCE_DIR}/test_server_rpc.h ${PROJECT_SOURCE_DIR}/test_server_rpc.cpp)
                        


add_library(test_server_plugin SHARED ${TEST_SERVER_plugin_SOURCES} ${TEST_SERVER_RESOURCES} )
target_link_libraries(test_server_plugin ${Qt5Core_LIBRARIES}  ${Qt5Widgets_LIBRARIES} common_functions db_ctrl mongo_controller_v3 socket_rpc)
qt5_use_modules(test_server_plugin Core Widgets)

add_library(test_server_visualize_plugin SHARED test_server_visualize_plugin.h test_server_visualize_plugin.cpp )
target_link_libraries(test_server_visualize_plugin ${Qt5Core_LIBRARIES}  ${Qt5Widgets_LIBRARIES} common_functions db_ctrl mongo_controller_v3 ${LIBMONGOCXX_LIBRARIES})

qt5_use_modules(test_server_visualize_plugin Core Widgets)
