add_executable(client
    src/main.cpp
    src/test.cpp
)

target_include_directories(client PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(client PRIVATE
    riptide_pch
    math
)