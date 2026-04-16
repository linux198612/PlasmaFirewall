add_library(pf_shared STATIC
    protocol.cpp
)

target_include_directories(pf_shared PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(pf_shared PUBLIC Qt6::Core)
