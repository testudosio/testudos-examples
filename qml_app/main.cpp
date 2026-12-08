#include "CppExposedObject.h"
#ifdef TESTUDOS_AGENT_INLINE
#include <TestudosAgent.h>
#include <quick/QuickUiBackend.h>
#endif
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QtGlobal>
#include <QUrl>
#include <QVariant>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    // All Testudos.TestApp* QML modules use NO_PLUGIN (pure QML, no C++ type
    // registration), so qt_import_qml_plugins() never registers their resource
    // prefix as a searchable import path (it only does that for real plugins).
    // Main.qml itself loads fine via loadFromModule() (which opens its qrc: URL
    // directly), but its own `import Testudos.TestApp.*` statements go through
    // normal import-path search, which needs this added explicitly.
    engine.addImportPath(QStringLiteral("qrc:/qt/qml"));
#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
    engine.loadFromModule(QStringLiteral("Testudos.TestApp"), QStringLiteral("Main"));
#else
    // Qt 6.4 and older (e.g. distro packages): same module layout as qt_add_qml_module RESOURCE_PREFIX /qt/qml
    engine.load(QUrl(QStringLiteral("qrc:/qt/qml/Testudos/TestApp/Main.qml")));
#endif

    if (engine.rootObjects().isEmpty()) {
        return -1;
    }

    QObject *root = engine.rootObjects().first();
    testudos::examples::CppExposedObject *cppExposedObject = new testudos::examples::CppExposedObject(root);
    cppExposedObject->setObjectName("cppExposedObject");
    root->setProperty("cppExposedObject", QVariant::fromValue(cppExposedObject));

#ifdef TESTUDOS_AGENT_INLINE
    testudos::agent::TestudosAgent agent;
    testudos::agent::initializeQuick(agent, &engine);
#endif

    return app.exec();
}
