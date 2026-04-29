add_library(tbs STATIC non.cpp interface.cpp build.cpp)

target_include_directories(tbs PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)
