add_subdirectory(helpers)
add_subdirectory(components)
add_subdirectory(pages)

add_library(test_app_ui STATIC)

qt_add_qml_module(test_app_ui
    URI Testudos.TestApp
    VERSION 1.0
    NO_PLUGIN
    RESOURCE_PREFIX "/qt/qml"
    OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/Testudos/TestApp"
    QML_FILES
        Main.qml
)

target_link_libraries(test_app_ui
    PUBLIC
        test_app_pages
        test_app_helpers
        Qt6::Qml
        Qt6::Quick
)

add_library(Testudos::TestAppUi ALIAS test_app_ui)
