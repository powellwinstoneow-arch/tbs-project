# 実行ファイルを作成
add_executable(my_program main.cpp)

target_compile_definitions(my_program PRIVATE
    $<$<CONFIG:Debug>:DEBUG_MODE>
)

# 他のディレクトリで定義された my_math をリンクする
target_link_libraries(my_program PRIVATE tbs)