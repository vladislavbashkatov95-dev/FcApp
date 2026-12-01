cmake_minimum_required(VERSION 3.6)
project(FcLib)

file(GLOB PROJECT_SOURCES
        src/FcLib.h
        src/FcLib_Errors.h
        src/FcLib_DLFCN.h
        src/FcLib_WINAPI.h
        src/FcLib_DLFCN_Definition.h
        src/FcLib_WINAPI_Definition.h
        )

add_library(${PROJECT_NAME} INTERFACE )

if (MSVC)
    add_compile_options(/W4)
else ()
    add_compile_options(-Wall)
endif ()

if(UNIX)
    target_link_libraries(${PROJECT_NAME} INTERFACE dl)
endif()


target_include_directories( ${PROJECT_NAME} INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/src/)
#target_compile_definitions( ${PROJECT_NAME} INTERFACE ${PROJECT_SOURCES})
#target_compile_options(     ${PROJECT_NAME} INTERFACE )
#target_compile_features(    ${PROJECT_NAME} INTERFACE )
target_sources(             ${PROJECT_NAME} INTERFACE ${PROJECT_SOURCES})
#target_link_libraries(      ${PROJECT_NAME} INTERFACE ${CMAKE_DL_LIBS})
#target_link_options(        ${PROJECT_NAME} INTERFACE )



