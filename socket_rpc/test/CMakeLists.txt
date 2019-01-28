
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
include_directories(${Qt5Gui_INCLUDES})
include_directories(${Qt5Widgets_INCLUDES})
include_directories(${Qt5Network_INCLUDES})
include_directories(${RPC_TEST_SOURCE_DIR}/../include)        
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

set(TEST_CLIENT_SOURCES test_rpc_client.cpp test_server_rpc.h test_server_rpc.cpp)                                            
include_directories($ENV{VISA_HOME}include)

add_executable(test_rpc_client WIN32 ${TEST_CLIENT_SOURCES})
set_target_properties(test_rpc_client PROPERTIES COMPILE_FLAGS "/MP /EHa /Zc:wchar_t /wd\"4503\"" )
target_link_libraries(test_rpc_client ${QT_LIBRARIES}  socket_rpc)                                                        
qt5_use_modules(test_rpc_client Core Widgets Gui Network)

set(TEST_SERVER_SOURCES test_rpc_server.h test_rpc_server.cpp test_server_socket_rpc.h test_server_socket_rpc.cpp)
add_executable(test_rpc_server WIN32 ${TEST_SERVER_SOURCES})
set_target_properties(test_rpc_server PROPERTIES COMPILE_FLAGS "/MP /EHa /Zc:wchar_t /wd\"4503\"" )
target_link_libraries(test_rpc_server ${QT_LIBRARIES} socket_rpc)
qt5_use_modules(test_rpc_server Core Widgets Gui Network)

ADD_CUSTOM_COMMAND(TARGET test_rpc_server
	PRE_BUILD
	COMMAND rpc_parser ${PROJECT_SOURCE_DIR}/test_rpc_server.h ${PROJECT_SOURCE_DIR} test_server
)

add_dependencies(test_rpc_client test_rpc_server)