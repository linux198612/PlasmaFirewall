qt_add_executable(plasmafirewalld
    main.cpp
    daemoncontroller.cpp
    daemoncontroller.h

    webfilterproxy.cpp
    webfilterproxy.h

)

target_link_libraries(plasmafirewalld PRIVATE Qt6::Core Qt6::Network pf_shared)

install(TARGETS plasmafirewalld RUNTIME DESTINATION ${CMAKE_INSTALL_SBINDIR})
