cmake_minimum_required(VERSION 3.5)

project(FcWindow)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_CONFIGURATION_TYPES Release Debug MinSizeRel RelWithDebInfo)
endif()

set( CMAKE_GENERATOR_PLATFORM x64)
set( CMAKE_BUILD_TYPE Debug)
set( OpenGL_GL_PREFERENCE "GLVND")

if (LINUX)
set( CMAKE_CXX_FLAGS  "${CMAKE_CXX_FLAGS} -Wall -Wextra -fPIC -march=native" )
set( CMAKE_C_FLAGS  "${CMAKE_C_FLAGS} -Wall -Wextra -fPIC -march=native" )
endif(LINUX)

message("CMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}")
message("CMAKE_CONFIGURATION_TYPES=${CMAKE_CONFIGURATION_TYPES}")
message("CMAKE_CURRENT_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}")

if (NOT ANDROID)
#add_definitions(-DGL_GLEXT_PROTOTYPES=1)
find_package(OpenGL)
#add_definitions(${OPENGL_DEFINITIONS})
if(OPENGL_FOUND)
    message(STATUS "OPENGL_INCLUDE_DIR:= ${OPENGL_INCLUDE_DIR}")
    message(STATUS "OPENGL_LIBRARY:= ${OPENGL_LIBRARY}")
    message(STATUS "OPENGL_LIBRARIES:= ${OPENGL_LIBRARIES}")
endif(OPENGL_FOUND)
endif()

file(GLOB_RECURSE SRC_PLATFORM      src/FcPlatform/*.h)
file(GLOB_RECURSE SRC_GL            src/FcGL/*.h)
file(GLOB_RECURSE SRC_WINDOWGL      src/FcWindowGL/*.h)
file(GLOB_RECURSE SRC_WINDOW        src/FcWindow/*.h)
file(GLOB_RECURSE SRC_ERROR         src/FcError/*.h)
file(GLOB_RECURSE SRC_STATIC        src/FcStatic/*.c  	src/FcStatic/*.h)
file(GLOB_RECURSE SRC_ALGO          src/FcAlgo/*.h      src/FcAlgo/*.c)
#file(GLOB_RECURSE SRC_UI            src/FcUI/*.h    	src/FcUI/*.c)
#file(GLOB_RECURSE SRC_PARSER        src/FcParser/*.h    src/FcParser/*.c)

add_library(${PROJECT_NAME} STATIC
		${SRC_ALGO}
		${SRC_WINDOW}
		${SRC_WINDOWGL}
		${SRC_PLATFORM}
		${SRC_GL}
		${SRC_ERROR}
		${SRC_STATIC}
#		${SRC_UI}
#		${SRC_PARSER}
)

source_group("Platform"  FILES ${SRC_PLATFORM})
source_group("GL"        FILES ${SRC_GL})
source_group("WindowGL"  FILES ${SRC_WINDOWGL})
source_group("Error"     FILES ${SRC_ERROR})
source_group("Static"    FILES ${SRC_STATIC})
source_group("Algo"      FILES ${SRC_ALGO})
source_group("UI"      	 FILES ${SRC_UI})
source_group("Parser"    FILES ${SRC_PARSER})


target_include_directories(${PROJECT_NAME} PUBLIC   src/FcError/include/
                                                    src/FcWindow/include/
                                                    src/FcWindow/
                                                    src/FcPlatform/)

set(INCLUDE_DIR)

if (NOT TARGET FcLib)
    list(APPEND INCLUDE_DIR ${FcLib})
endif ()
if (NOT TARGET FcThread)
    list(APPEND INCLUDE_DIR ${FcThread})
endif ()
if (NOT TARGET FcMath)
    list(APPEND INCLUDE_DIR ${FcMath})
endif ()


target_include_directories(${PROJECT_NAME} PUBLIC ${INCLUDE_DIR})


#if (UNIX)
#    target_link_libraries(${PROJECT_NAME} -lm)
#endif(UNIX)