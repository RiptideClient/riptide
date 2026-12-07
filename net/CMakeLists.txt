# Library
add_library(riptide_net
    src/socket.cpp
    src/types.cpp
)

target_include_directories(riptide_net PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(riptide_net
PRIVATE
    riptide_pch
    tarwi
PUBLIC
    riptide_utils
)

# Testing
add_executable(riptide_net_test
    test/run_tests.cpp
)

target_include_directories(riptide_net_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/test
)

target_link_libraries(riptide_net_test PRIVATE
    riptide_net
    riptide_pch
    tarwi
)

add_test(NAME riptide_net_test COMMAND riptide_net_test)
