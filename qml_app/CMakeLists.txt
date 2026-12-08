cmake_minimum_required(VERSION 3.16)

project(testudos-test-app
    LANGUAGES CXX
    DESCRIPTION "Testudos example test application"
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

if(COMMAND qt_policy)
    qt_policy(SET QTP0001 NEW)
    if(QT_KNOWN_POLICY_QTP0004)
        qt_policy(SET QTP0004 NEW)
    endif()
endif()

# When ON, qml_app links the agent and creates it in main (no injection needed).
# When OFF (default), qml_app has no agent code; run via testudos-inject to inject the agent.
option(TESTUDOS_AGENT_INLINE "Build qml_app with agent in-process (no injection)" OFF)

# Repo layout (examples/common) or package layout (example/common).
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/../common)
    set(COMMON_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../common)
else()
    set(COMMON_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../common)
endif()

include(${COMMON_DIR}/TestudosExampleManifest.cmake)

add_executable(testudos_qml_app
    main.cpp
    ${COMMON_DIR}/CppExposedObject.cpp
    ${COMMON_DIR}/CppExposedObject.h
)

target_include_directories(testudos_qml_app PRIVATE ${COMMON_DIR})

add_subdirectory(ui)

target_link_libraries(testudos_qml_app
    PRIVATE
        Testudos::TestAppUi
        Qt6::Core
        Qt6::Gui
        Qt6::Qml
        Qt6::Quick
)

qt_import_qml_plugins(testudos_qml_app)

testudos_add_example_manifest(testudos_qml_app)

if(TESTUDOS_AGENT_INLINE)
    target_compile_definitions(testudos_qml_app PRIVATE TESTUDOS_AGENT_INLINE)
    target_link_libraries(testudos_qml_app PRIVATE testudos-agent-quick)
endif()

qt_finalize_executable(testudos_qml_app)

include(GNUInstallDirs)

set_target_properties(testudos_qml_app PROPERTIES
    INSTALL_RPATH "$ORIGIN/../${CMAKE_INSTALL_LIBDIR}"
)

install(TARGETS testudos_qml_app
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(Qt6_VERSION VERSION_GREATER_EQUAL "6.5.0")
    qt_generate_deploy_qml_app_script(
        TARGET testudos_qml_app
        OUTPUT_SCRIPT deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
    )
else()
    qt_generate_deploy_qml_app_script(
        TARGET testudos_qml_app
        FILENAME_VARIABLE deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
    )
endif()

install(SCRIPT ${deploy_script})
