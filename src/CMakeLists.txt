add_library(tbs STATIC asm_build.cpp)

target_include_directories(tbs PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)
