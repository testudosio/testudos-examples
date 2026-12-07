add_library(test_app_pages STATIC)

qt_add_qml_module(test_app_pages
    URI Testudos.TestApp.Pages
    VERSION 1.0
    NO_PLUGIN
    RESOURCE_PREFIX "/qt/qml"
    OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/Testudos/TestApp/Pages"
    QML_FILES
        AutArgsPage.qml
        ButtonsClicksPage.qml
        CppPropertiesPage.qml
        InputsPage.qml
        ListViewPage.qml
        MouseAndDragPage.qml
        ObjectSearchPage.qml
        SignalsPage.qml
        PopupWindowPage.qml
)

target_link_libraries(test_app_pages
    PUBLIC
        test_app_components
        test_app_helpers
        Qt6::Qml
        Qt6::Quick
)

add_library(Testudos::TestAppPages ALIAS test_app_pages)
