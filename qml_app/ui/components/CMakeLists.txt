add_library(test_app_components STATIC)

qt_add_qml_module(test_app_components
    URI Testudos.TestApp.Components
    VERSION 1.0
    NO_PLUGIN
    RESOURCE_PREFIX "/qt/qml"
    OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/Testudos/TestApp/Components"
    QML_FILES
        CustomButton.qml
        TestSection.qml
)

target_link_libraries(test_app_components
    PUBLIC
        test_app_helpers
        Qt6::Qml
        Qt6::Quick
)

add_library(Testudos::TestAppComponents ALIAS test_app_components)
