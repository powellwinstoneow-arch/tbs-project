cmake_minimum_required(VERSION 3.28.3)
project(tbs-project)

# 実行ファイル (.exe / バイナリ) の出力先を指定
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# スタティックライブラリ (.lib / .a) の出力先
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 共有ライブラリ (.dll / .so) の出力先
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

add_subdirectory(src)
add_subdirectory(app)