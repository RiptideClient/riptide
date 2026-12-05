add_library(net
    src/somestuff.cpp
)

target_include_directories(net PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(net PRIVATE riptide_pch)
