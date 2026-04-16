qt_add_executable(plasmafirewall-gui
    main.cpp
    mainwindow.cpp
    mainwindow.h
)

target_link_libraries(plasmafirewall-gui PRIVATE Qt6::Core Qt6::Widgets Qt6::Network pf_shared)

install(TARGETS plasmafirewall-gui RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
