add_library(test_app_helpers STATIC)

set_source_files_properties(
    AppTheme.qml
    PROPERTIES QT_QML_SINGLETON_TYPE TRUE
)

qt_add_qml_module(test_app_helpers
    URI Testudos.TestApp.Helpers
    VERSION 1.0
    NO_PLUGIN
    RESOURCE_PREFIX "/qt/qml"
    OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/Testudos/TestApp/Helpers"
    QML_FILES
        AppTheme.qml
)

target_link_libraries(test_app_helpers
    PUBLIC
        Qt6::Qml
        Qt6::Quick
)

add_library(Testudos::TestAppHelpers ALIAS test_app_helpers)
