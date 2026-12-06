add_executable(riptide_client
    src/main.cpp
    src/client.cpp
)

target_include_directories(riptide_client PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(riptide_client PRIVATE
    riptide_pch
    tarwi
    json
    riptide_net
    riptide_utils
)