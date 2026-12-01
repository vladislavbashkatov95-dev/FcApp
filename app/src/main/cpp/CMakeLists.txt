cmake_minimum_required(VERSION 3.22)

project(fcapp LANGUAGES C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_subdirectory(FcLibs)

if(WIN32)
    add_executable(${PROJECT_NAME} WIN32 src/main.cpp)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND NOT ANDROID)
    add_executable(${PROJECT_NAME} src/main.cpp)
elseif(ANDROID)
    add_library(${PROJECT_NAME} SHARED src/main.cpp)
endif()

target_include_directories(${PROJECT_NAME} PRIVATE FcLibs)

if(ANDROID)
    if(ANDROID_ABI STREQUAL "arm64-v8a")
        target_compile_options(${PROJECT_NAME} PRIVATE -march=armv8-a -O3)
    elseif(ANDROID_ABI STREQUAL "armeabi-v7a")
        target_compile_options(${PROJECT_NAME} PRIVATE -march=armv7-a -mfloat-abi=softfp -mfpu=neon -O3)
    endif()
endif()

if(CMAKE_SYSTEM_PROCESSOR MATCHES "amd64|x86_64|AMD64")
    if(MSVC)
        target_compile_options(${PROJECT_NAME} PRIVATE /arch:AVX2 /O2)
    else()
        target_compile_options(${PROJECT_NAME} PRIVATE -msse4.1 -mavx2 -O3)
    endif()
endif()

if(ANDROID)
    find_package(game-activity REQUIRED CONFIG)

    target_link_options(${PROJECT_NAME} PRIVATE "-Wl,-u,Java_com_google_androidgamesdk_GameActivity_initializeNativeCode")

    target_link_libraries(${PROJECT_NAME} PRIVATE
            FcLibs
            game-activity::game-activity_static
            EGL
            GLESv3
            jnigraphics
            android
            log
    )
elseif(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE 
        FcLibs 
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_link_libraries(${PROJECT_NAME} PRIVATE 
        FcLibs 
        GL 
        X11 
        pthread 
        m
    )
endif()