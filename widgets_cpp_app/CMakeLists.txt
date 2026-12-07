cmake_minimum_required(VERSION 3.16)

project(testudos-widgets-cpp-test-app LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Network Widgets)

set(CMAKE_AUTOMOC ON)

# Repo layout (examples/common) or package layout (example/common).
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/../common)
    set(COMMON_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../common)
else()
    set(COMMON_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../common)
endif()

include(${COMMON_DIR}/TestudosExampleManifest.cmake)

add_executable(testudos_widgets_cpp_app
    main.cpp
    MainWindow.cpp
    MainWindow.h
    pages/AutArgsPage.cpp
    pages/AutArgsPage.h
    pages/ButtonsClicksPage.cpp
    pages/ButtonsClicksPage.h
    pages/CppPropertiesPage.cpp
    pages/CppPropertiesPage.h
    pages/InputsPage.cpp
    pages/InputsPage.h
    pages/ListViewPage.cpp
    pages/ListViewPage.h
    pages/MouseAndDragPage.cpp
    pages/MouseAndDragPage.h
    pages/ObjectSearchPage.cpp
    pages/ObjectSearchPage.h
    pages/PopupWindowPage.cpp
    pages/PopupWindowPage.h
    pages/SignalsPage.cpp
    pages/SignalsPage.h
    pages/PageHelpers.h
    ${COMMON_DIR}/CppExposedObject.cpp
    ${COMMON_DIR}/CppExposedObject.h
    ${COMMON_DIR}/CustomWidgets.cpp
    ${COMMON_DIR}/CustomWidgets.h
)

target_include_directories(testudos_widgets_cpp_app PRIVATE ${COMMON_DIR} pages)

target_link_libraries(testudos_widgets_cpp_app
    PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets
)

testudos_add_example_manifest(testudos_widgets_cpp_app)

# Generates the plugin list that the Qt deploy script needs.
qt_finalize_executable(testudos_widgets_cpp_app)

include(GNUInstallDirs)

set_target_properties(testudos_widgets_cpp_app PROPERTIES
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

install(TARGETS testudos_widgets_cpp_app
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(Qt6_VERSION VERSION_GREATER_EQUAL "6.5.0")
    qt_generate_deploy_app_script(
        TARGET testudos_widgets_cpp_app
        OUTPUT_SCRIPT deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
    )
else()
    qt_generate_deploy_app_script(
        TARGET testudos_widgets_cpp_app
        FILENAME_VARIABLE deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
    )
endif()

install(SCRIPT ${deploy_script})
