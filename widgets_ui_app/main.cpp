#include "MainWindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    testudos::examples::MainWindow window;
    window.show();
    return app.exec();
}
