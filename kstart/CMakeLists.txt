add_executable(kstart main.cpp)

option()

target_include_directories(kstart PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_options(kstart PRIVATE
    -Wall
    -Wextra
)