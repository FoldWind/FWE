cmake_minimum_required(VERSION 3.12)
project(services CXX)

if(NOT DEFINED DEFAULT_SOURCE_EXTENSION)
    set(DEFAULT_SOURCE_EXTENSION "cc" CACHE STRING "Default source file extension (e.g., cc, cpp, cxx)")
endif()
if(NOT DEFINED DEFAULT_HEADER_EXTENSION)
    set(DEFAULT_HEADER_EXTENSION "h" CACHE STRING "Default header file extension (e.g., h, hpp, hxx)")
endif()

include(CheckIncludeFileCXX)

set(CYR_MAP
    "А=A" "Б=B" "В=V" "Г=G" "Д=D" "Е=E" "Ё=Yo" "Ж=Zh" "З=Z" "И=I" "Й=I"
    "К=K" "Л=L" "М=M" "Н=N" "О=O" "П=P" "Р=R" "С=S" "Т=T" "У=U" "Ф=F"
    "Х=H" "Ц=Ts" "Ч=Ch" "Ш=Sh" "Щ=Sch" "Ъ=" "Ы=Y" "Ь=" "Э=E" "Ю=Yu" "Я=Ya"
    "а=a" "б=b" "в=v" "г=g" "д=d" "е=e" "ё=yo" "ж=zh" "з=z" "и=i" "й=i"
    "к=k" "л=l" "м=m" "н=n" "о=o" "п=p" "р=r" "с=s" "т=t" "у=u" "ф=f"
    "х=h" "ц=ts" "ч=ch" "ш=sh" "щ=sch" "ъ=" "ы=y" "ь=" "э=e" "ю=yu" "я=ya"
)

function(csp_classname csp out_var)
    get_filename_component(base "${csp}" NAME_WE)
    set(name "${base}")
    foreach(pair ${CYR_MAP})
        string(REPLACE "=" ";" kv "${pair}")
        list(GET kv 0 cyr)
        list(GET kv 1 lat)
        string(REPLACE "${cyr}" "${lat}" name "${name}")
    endforeach()
    string(REGEX REPLACE "[^A-Za-z0-9_]" "_" name "${name}")
    string(REGEX REPLACE "_+" "_" name "${name}")
    string(REGEX REPLACE "^_" "" name "${name}")
    string(REGEX REPLACE "^([0-9])" "v\\1" name "${name}")
    set(${out_var} "${name}" PARENT_SCOPE)
endfunction()

check_include_file_cxx(any HAS_ANY)
check_include_file_cxx(string_view HAS_STRING_VIEW)
check_include_file_cxx(coroutine HAS_COROUTINE)
if (NOT "${CMAKE_CXX_STANDARD}" STREQUAL "")
elseif (HAS_ANY AND HAS_STRING_VIEW AND HAS_COROUTINE)
    set(CMAKE_CXX_STANDARD 20)
elseif (HAS_ANY AND HAS_STRING_VIEW)
    set(CMAKE_CXX_STANDARD 17)
else ()
    set(CMAKE_CXX_STANDARD 14)
endif ()

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(${PROJECT_NAME} main.${DEFAULT_SOURCE_EXTENSION})

find_package(Drogon CONFIG REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE Drogon::Drogon)

file(GLOB_RECURSE SCP_LIST CONFIGURE_DEPENDS
     ${CMAKE_CURRENT_SOURCE_DIR}/views/*.csp)

find_program(DROGON_CTL_EXECUTABLE NAMES drogon_ctl dg_ctl
    HINTS "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/tools/drogon"
          "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/tools")
if(NOT DROGON_CTL_EXECUTABLE)
    message(FATAL_ERROR "drogon_ctl не найден: проверь feature drogon[ctl] в vcpkg или PATH")
endif()

set(VIEWSRC "")
set(seen "")
foreach(cspFile ${SCP_LIST})
    csp_classname("${cspFile}" classname)
    if(classname IN_LIST seen)
        message(FATAL_ERROR "Коллизия имён классов: ${classname} для ${cspFile}")
    endif()
    list(APPEND seen "${classname}")

    set(csp_copy "${CMAKE_CURRENT_BINARY_DIR}/${classname}.csp")
    add_custom_command(
        OUTPUT "${classname}.h" "${classname}.cc"
        COMMAND ${CMAKE_COMMAND} -E copy "${cspFile}" "${csp_copy}"
        COMMAND ${DROGON_CTL_EXECUTABLE} create view "${classname}.csp"
        WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
        DEPENDS "${cspFile}" VERBATIM)
    list(APPEND VIEWSRC "${classname}.cc")
endforeach()

if (CMAKE_CXX_STANDARD LESS 17)
    message(FATAL_ERROR "c++17 or higher is required")
elseif (CMAKE_CXX_STANDARD LESS 20)
    message(STATUS "use c++17")
else ()
    message(STATUS "use c++20")
endif ()

file(GLOB_RECURSE CTL_SRC    CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/controllers/*.cc)
file(GLOB_RECURSE FILTER_SRC CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/filters/*.cc)
file(GLOB_RECURSE PLUGIN_SRC CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/plugins/*.cc)
file(GLOB_RECURSE MODEL_SRC  CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/models/*.cc)

target_include_directories(${PROJECT_NAME}
                           PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}
                                   ${CMAKE_CURRENT_SOURCE_DIR}/models)
target_sources(${PROJECT_NAME}
               PRIVATE
               ${VIEWSRC}
               ${CTL_SRC}
               ${FILTER_SRC}
               ${PLUGIN_SRC}
               ${MODEL_SRC})

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /utf-8)
endif()

add_subdirectory(test)