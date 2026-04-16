cmake_minimum_required(VERSION 3.21)
project(PlasmaFirewall VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(GNUInstallDirs)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Network)

qt_standard_project_setup()

add_subdirectory(shared)
add_subdirectory(daemon)
add_subdirectory(gui)

# systemd service unit
install(FILES packaging/systemd/plasmafirewalld.service
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/systemd/system)

# CPack: DEB + ZIP artifacts
set(CPACK_PACKAGE_NAME "plasmafirewall")
set(CPACK_PACKAGE_VENDOR "PlasmaFirewall")
set(CPACK_PACKAGE_CONTACT "maintainer@example.com")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Qt6-based firewall daemon and GUI")
set(CPACK_GENERATOR "DEB;ZIP")

set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)
set(CPACK_DEBIAN_PACKAGE_SECTION "net")
set(CPACK_DEBIAN_PACKAGE_DEPENDS "libc6 (>= 2.31), libstdc++6 (>= 10)")

include(CPack)
