cmake_minimum_required(VERSION 3.16)

project(testudos-widgets-ui-form-test-app LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Network Widgets)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOUIC_SEARCH_PATHS forms)

# Repo layout (examples/common) or package layout (example/common).
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/../common)
    set(COMMON_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../common)
else()
    set(COMMON_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../common)
endif()

include(${COMMON_DIR}/TestudosExampleManifest.cmake)

# Custom widgets and the exposed C++ object are shared with the other example apps.
add_executable(testudos_widgets_ui_app
    main.cpp
    MainWindow.cpp
    MainWindow.h
    PageHelpers.h
    forms/MainWindow.ui
    forms/PageAutArgs.ui
    forms/PageButtonsClicks.ui
    forms/PageCppProperties.ui
    forms/PageInputs.ui
    forms/PageListView.ui
    forms/PageMouseAndDrag.ui
    forms/PageObjectSearch.ui
    forms/PagePopupWindow.ui
    forms/PageSignals.ui
    forms/PopupDialog.ui
    forms/ExtraWindow.ui
    pages/AutArgsPage.cpp
    pages/ButtonsClicksPage.cpp
    pages/CppPropertiesPage.cpp
    pages/InputsPage.cpp
    pages/ListViewPage.cpp
    pages/MouseAndDragPage.cpp
    pages/ObjectSearchPage.cpp
    pages/PopupWindowPage.cpp
    pages/SignalsPage.cpp
    pages/Pages.h
    ${COMMON_DIR}/CustomWidgets.cpp
    ${COMMON_DIR}/CustomWidgets.h
    ${COMMON_DIR}/CppExposedObject.cpp
    ${COMMON_DIR}/CppExposedObject.h
)

target_include_directories(testudos_widgets_ui_app PRIVATE
    .
    pages
    ${COMMON_DIR}
)

target_link_libraries(testudos_widgets_ui_app
    PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets
)

testudos_add_example_manifest(testudos_widgets_ui_app)

# Generates the plugin list that the Qt deploy script needs.
qt_finalize_executable(testudos_widgets_ui_app)

include(GNUInstallDirs)

set_target_properties(testudos_widgets_ui_app PROPERTIES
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

install(TARGETS testudos_widgets_ui_app
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(Qt6_VERSION VERSION_GREATER_EQUAL "6.5.0")
    qt_generate_deploy_app_script(
        TARGET testudos_widgets_ui_app
        OUTPUT_SCRIPT deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
    )
else()
    qt_generate_deploy_app_script(
        TARGET testudos_widgets_ui_app
        FILENAME_VARIABLE deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
    )
endif()

install(SCRIPT ${deploy_script})
