cmake_minimum_required(VERSION 3.13)
project(FcLibs LANGUAGES C CXX)

set(linkLibs)
set(includeLibs)


file(GLOB sourceList LIST_DIRECTORIES true ${CMAKE_CURRENT_SOURCE_DIR}/*)


add_library(${PROJECT_NAME} STATIC ${sourceList} FcLibs.h FcLibs/FcLibs.cpp)



if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

#FOREACH(dir ${sourceList})
#  IF(IS_DIRECTORY ${dir})
#    get_filename_component(nameDir ${dir} NAME)
#	  MESSAGE("${nameDir} ${nameDir} ${dir}")
#    
#    list(APPEND linkLibs ${nameDir})
#    list(APPEND includeLibs ${dir})
#    IF (NOT TARGET ${nameDir})
#      add_subdirectory(${dir})
#    ENDIF()
#  ENDIF()
#ENDFOREACH()

file(MAKE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/FcUI/BINARY")
file(MAKE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/FcUI/GL")
file(GLOB_RECURSE SHADER_OPENGL_FILE "${CMAKE_CURRENT_SOURCE_DIR}/FcUI/*.vert" "${CMAKE_CURRENT_SOURCE_DIR}/FcUI/*.frag" HEX)
foreach (shader ${SHADER_OPENGL_FILE})
    file(READ ${shader} HEX_SHADER_OPENGL_FILE  HEX)
    string(REGEX MATCHALL "([A-Za-z0-9][A-Za-z0-9])" SEPARATED_HEX_SHADER_OPENGL_FILE "${HEX_SHADER_OPENGL_FILE}")
    list(JOIN SEPARATED_HEX_SHADER_OPENGL_FILE ", 0x" FORMATTED_HEX)
    message("HEX_CONTENTS: ${SEPARATED_HEX_SHADER_OPENGL_FILE}")
    string(PREPEND FORMATTED_HEX "0x")
    get_filename_component (name ${shader} NAME)
    file(WRITE ${CMAKE_CURRENT_SOURCE_DIR}/FcUI/BINARY/${name}.bin "${FORMATTED_HEX}")
    message("HEX_CONTENTS: ${FORMATTED_HEX}")
endforeach()

if(ANDROID)
  find_package(game-activity REQUIRED CONFIG)
  set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -u Java_com_google_androidgamesdk_GameActivity_initializeNativeCode")
  list(APPEND linkLibs log android game-activity::game-activity_static EGL GLESv3 dl m c)
endif()

target_include_directories(${PROJECT_NAME} PRIVATE ${includeLibs} ${CMAKE_CURRENT_SOURCE_DIR} FcWindow/FcPlatform/ FcUI)
target_link_libraries(${PROJECT_NAME} PUBLIC ${linkLibs})
target_sources(${PROJECT_NAME} PUBLIC ${PROJECT_SOURCES})

message("FcLibs libs: ${linkLibs}")
message("FcLibs path: ${includeLibs}")
