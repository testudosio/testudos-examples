cmake_minimum_required(VERSION 3.16)

project(testudos-hybrid-test-app LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Network Qml Quick QuickWidgets Widgets)

set(CMAKE_AUTOMOC ON)

# Repo layout (examples/common) or package layout (example/common).
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/../common)
    set(COMMON_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../common)
else()
    set(COMMON_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../common)
endif()

include(${COMMON_DIR}/TestudosExampleManifest.cmake)

# Widgets main window embedding QML through QQuickWidget and createWindowContainer.
add_executable(testudos_hybrid_app
    main.cpp
    MainWindow.cpp
    MainWindow.h
)

qt_add_resources(testudos_hybrid_app hybrid_qml
    PREFIX /hybrid
    BASE ui
    FILES
        ui/QuickWidgetScene.qml
        ui/ContainerScene.qml
        ui/LazyScene.qml
        ui/SecondContainerScene.qml
        ui/ScrollContainerScene.qml
)

target_link_libraries(testudos_hybrid_app
    PRIVATE Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::QuickWidgets Qt6::Widgets
)

# Links the QML plugins that the scenes import (Qt Quick Controls).
qt_import_qml_plugins(testudos_hybrid_app)

testudos_add_example_manifest(testudos_hybrid_app)

# Generates the plugin list that the Qt deploy script needs.
qt_finalize_executable(testudos_hybrid_app)

include(GNUInstallDirs)

set_target_properties(testudos_hybrid_app PROPERTIES
    INSTALL_RPATH "$ORIGIN/../${CMAKE_INSTALL_LIBDIR}"
)

# The agent loads Qt Network from the application's own Qt, but this app does not use it.
if(WIN32)
    install(FILES $<TARGET_FILE:Qt6::Network> DESTINATION ${CMAKE_INSTALL_BINDIR})
else()
    # The real file and the soname symlink that the agent loads.
    install(FILES $<TARGET_FILE:Qt6::Network> $<TARGET_SONAME_FILE:Qt6::Network>
        DESTINATION ${CMAKE_INSTALL_LIBDIR})
endif()

install(TARGETS testudos_hybrid_app
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# The QML deploy script also copies the Qt Quick modules and Qt Quick Widgets.
if(Qt6_VERSION VERSION_GREATER_EQUAL "6.5.0")
    qt_generate_deploy_qml_app_script(
        TARGET testudos_hybrid_app
        OUTPUT_SCRIPT deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
    )
else()
    qt_generate_deploy_qml_app_script(
        TARGET testudos_hybrid_app
        FILENAME_VARIABLE deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
    )
endif()

install(SCRIPT ${deploy_script})
