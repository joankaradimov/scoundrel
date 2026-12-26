# Star Wars: Rogue Squadron 3D, written again. README.md says how to build it.
cmake_minimum_required(VERSION 3.21)
set(CMAKE_CONFIGURATION_TYPES Release Debug CACHE STRING "Release; Debug is the same code with debug information")
project(scoundrel LANGUAGES C)

if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
  message(FATAL_ERROR "This needs Microsoft's C compiler for x86: use one of the presets (cmake --list-presets), "
                      "with a new build folder.")
endif()

set(SCOUNDREL_ORIGINAL "" CACHE FILEPATH "Your own copy of the original program file, Rogue Squadron.EXE, version 1.2")
set(SCOUNDREL_CODE_OPTIONS "/Od;/Oi-;/arch:IA32;/fp:fast;/GS-" CACHE STRING
    "How the code is made. With these options each function's object code is the code that was compared with the original's")
option(SCOUNDREL_DISC_CHECK "Look for the game's CD-ROM at the start, as the original does" ON)
option(SCOUNDREL_WARNINGS "Compile with every warning on" OFF)

# CMake's own choices are for programs that begin today; everything that matters here is said below
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "")
set(CMAKE_C_STANDARD_LIBRARIES "")
foreach(flags CMAKE_C_FLAGS CMAKE_EXE_LINKER_FLAGS)
  set(${flags} "")
  set(${flags}_RELEASE "")
  set(${flags}_DEBUG "")
endforeach()
add_compile_options("$<$<CONFIG:Debug>:/Zi>")
add_link_options("$<$<CONFIG:Debug>:/DEBUG>")

# ---- zlib and the JPEG library of the Independent JPEG Group, in the versions that are in the original. CMake downloads them
# when it runs for the first time; -DFETCHCONTENT_SOURCE_DIR_ZLIB=<folder> and ..._JPEG=<folder> name copies you already have
include(FetchContent)
if(POLICY CMP0135)
  cmake_policy(SET CMP0135 NEW)
endif()
FetchContent_Declare(zlib URL https://zlib.net/fossils/zlib-1.0.9.tar.gz
                     URL_HASH SHA256=af0aa8eb33e1d0a9a6a16dd4b71eb3ba7931a6212f77f098504e3dd52adbe39e)
FetchContent_Declare(jpeg URL https://www.ijg.org/files/jpegsrc.v6b.tar.gz
                     URL_HASH SHA256=75c3ec241e9996504fe02a9ed4d12f16b74ade713972f3db9e65ce95cd27e35d)
FetchContent_MakeAvailable(zlib jpeg)

function(add_published_library name)                         # neither has a CMakeLists.txt of its own
  list(TRANSFORM ARGN REPLACE "(.+)" "${${name}_SOURCE_DIR}/\\1.c" OUTPUT_VARIABLE files)
  add_library(${name} STATIC ${files})
  # /GS- and the definition: they are linked with the C runtime of 1998, which has nothing that today's headers ask for
  target_compile_options(${name} PRIVATE /w /O2 /GS- /arch:IA32)
  target_compile_definitions(${name} PRIVATE _NO_CRT_STDIO_INLINE)
endfunction()
add_published_library(zlib adler32 crc32 deflate gzio infblock infcodes inffast inflate inftrees infutil trees zutil)
add_published_library(jpeg jcomapi jdapimin jdapistd jdatasrc jdcoefct jdcolor jddctmgr jdhuff jdinput jdmainct jdmarker
                      jdmaster jdmerge jdphuff jdpostct jdsample jerror jidctflt jidctfst jidctint jidctred jmemmgr jmemnobs
                      jquant1 jquant2 jutils)
# both read through the game's own files: lib/services.c
target_compile_definitions(zlib PRIVATE fopen=gz_file_open fclose=gz_file_close fread=gz_file_read fwrite=gz_file_write
                                        fputc=gz_file_putc ftell=gz_file_tell fseek=gz_file_seek fflush=gz_file_flush
                                        ferror=gz_file_error)
target_compile_definitions(jpeg PRIVATE fread=jpeg_file_read malloc=jpeg_memory_alloc free=jpeg_memory_free
                                        fprintf=jpeg_message __acrt_iob_func=jpeg_message_stream)
# the JPEG library's settings for this compiler, with one change: a boolean is an int, as in the game
file(READ ${jpeg_SOURCE_DIR}/jconfig.vc jconfig)
string(REPLACE "typedef unsigned char boolean" "typedef int boolean" jconfig "${jconfig}")
file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/jpeg/jconfig.h "${jconfig}")
target_include_directories(jpeg PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/jpeg)

# ---- the game's code
include(src/sources.cmake)
add_library(game OBJECT ${SCOUNDREL_SOURCES} lib/services.c)
target_include_directories(game PRIVATE include)
target_compile_options(game PRIVATE /utf-8 /Zc:preprocessor ${SCOUNDREL_CODE_OPTIONS})
if(SCOUNDREL_WARNINGS)
  target_compile_options(game PRIVATE /W4 /wd4100 /we4013 /we4020 /we4022 /we4024 /we4028 /we4029 /we4047 /we4057 /we4087
                                      /we4098 /we4113 /we4133 /we4700 /we4715 /we4716)
else()
  target_compile_options(game PRIVATE /w)
endif()
if(NOT SCOUNDREL_DISC_CHECK)
  set_source_files_properties(src/RoguePC/fett_data.c PROPERTIES COMPILE_DEFINITIONS CD_CHECK_ENABLED=0)
endif()
if(CMAKE_GENERATOR MATCHES "Visual Studio")
  target_compile_options(game PRIVATE /MP)
endif()

if(NOT SCOUNDREL_ORIGINAL)
  message(WARNING "SCOUNDREL_ORIGINAL is not set, so the sources are compiled and nothing is linked: the parts that are not written "
                  "again are cut out of your own copy of the program file. Give -DSCOUNDREL_ORIGINAL=<path of Rogue Squadron.EXE>.")
  return()
endif()
if(NOT EXISTS "${SCOUNDREL_ORIGINAL}")
  message(FATAL_ERROR "SCOUNDREL_ORIGINAL: there is no file ${SCOUNDREL_ORIGINAL}")
endif()

# ---- the parts that are not written again, cut out of the original program file (README.md, "What lib/ is")
add_executable(cut lib/cut.c)
target_compile_definitions(cut PRIVATE _CRT_SECURE_NO_WARNINGS)
set(parts "")
function(cut_part list made)
  add_custom_command(OUTPUT ${made}
    COMMAND cut "${SCOUNDREL_ORIGINAL}" ${CMAKE_CURRENT_SOURCE_DIR}/lib/${list}.txt ${CMAKE_CURRENT_BINARY_DIR}/${made}
    DEPENDS cut "${SCOUNDREL_ORIGINAL}" lib/${list}.txt
    COMMENT "Cutting ${made} out of the original program file" VERBATIM)
  set(parts ${parts} ${CMAKE_CURRENT_BINARY_DIR}/${made} PARENT_SCOPE)
endfunction()
foreach(part pad other crt stream musyx)       # pad has to stay the first
  cut_part(${part} ${part}.obj)
endforeach()
cut_part(rsrc rsrc.res)

# ---- the import libraries the Windows SDK has no more
add_library(imports OBJECT lib/imports.c)
set(import_libraries "")
foreach(dll dinput iforce2)
  add_custom_command(OUTPUT ${dll}.lib
    COMMAND ${CMAKE_AR} /NOLOGO /MACHINE:X86 /DEF:${CMAKE_CURRENT_SOURCE_DIR}/lib/${dll}.def
            /OUT:${CMAKE_CURRENT_BINARY_DIR}/${dll}.lib $<TARGET_OBJECTS:imports>
    DEPENDS imports lib/${dll}.def $<TARGET_OBJECTS:imports>
    VERBATIM)
  list(APPEND import_libraries ${CMAKE_CURRENT_BINARY_DIR}/${dll}.lib)
endforeach()

# ---- the program
set(link_options
  /BASE:0x400000 /ENTRY:WinMainCRTStartup /NODEFAULTLIB /SAFESEH:NO /INCREMENTAL:NO /OPT:REF /OPT:NOICF /DYNAMICBASE:NO
  /NXCOMPAT:NO /MANIFEST:NO
  # what today's compiler calls, by the function of the program's own runtime that does the same with the same registers
  /ALTERNATENAME:__ftol2_sse=__ftol /ALTERNATENAME:__ftol2=__ftol /ALTERNATENAME:__ftol3=__ftol
  /ALTERNATENAME:__allmul=__allmul@16 /ALTERNATENAME:__aulldiv=__aulldiv@16 /ALTERNATENAME:__aullrem=__aullrem@16)
set(objects ${parts} ${import_libraries} $<TARGET_OBJECTS:game>)
set(libraries zlib jpeg dsound kernel32 ${import_libraries} ${CMAKE_CURRENT_BINARY_DIR}/rsrc.res)

add_executable(scoundrel WIN32 ${objects})
set_target_properties(scoundrel PROPERTIES LINKER_LANGUAGE C)
target_link_libraries(scoundrel PRIVATE advapi32 gdi32 ole32 user32 winmm ddraw ${libraries})
target_link_options(scoundrel PRIVATE ${link_options} "/MAP:$<TARGET_FILE_DIR:scoundrel>/scoundrel.map")

# cmake --install build --prefix <the game's ROGUE folder>
install(TARGETS scoundrel RUNTIME DESTINATION .)
install(PROGRAMS run/start.cmd DESTINATION .)

# ---- the same program in a window: window/dshim.c takes DirectDraw's place
add_library(dshim SHARED window/dshim.c window/dshim.def)
target_compile_definitions(dshim PRIVATE _CRT_SECURE_NO_WARNINGS)
target_compile_options(dshim PRIVATE /O2)
target_link_libraries(dshim PRIVATE gdi32 user32 winmm)
add_executable(scoundrel-window WIN32 ${objects})
set_target_properties(scoundrel-window PROPERTIES LINKER_LANGUAGE C)
target_link_libraries(scoundrel-window PRIVATE advapi32 gdi32 ole32 user32 winmm dshim ${libraries})
target_link_options(scoundrel-window PRIVATE ${link_options} "/MAP:$<TARGET_FILE_DIR:scoundrel-window>/scoundrel-window.map")
add_dependencies(scoundrel-window scoundrel)       # so that the parts are cut once, not twice at the same time
install(TARGETS scoundrel-window RUNTIME DESTINATION .)
install(PROGRAMS $<TARGET_FILE:dshim> run/start-window.cmd run/start-full-screen.cmd DESTINATION .)
