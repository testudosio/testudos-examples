#include "MainWindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    testudos::examples::MainWindow window(app.arguments().contains(QStringLiteral("--jsengine-only")));
    window.show();
    return app.exec();
}
