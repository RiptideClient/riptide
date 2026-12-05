# Library
add_library(riptide_utils
    src/empty.cpp
)

target_include_directories(riptide_utils PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(riptide_utils PRIVATE
    riptide_pch
    tarwi
)

# Testing
add_executable(riptide_utils_test
    test/run_tests.cpp
)

target_include_directories(riptide_utils_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/test
)

target_link_libraries(riptide_utils_test PRIVATE
    riptide_utils
    riptide_pch
    tarwi
)

add_test(NAME riptide_utils_test COMMAND riptide_utils_test)
