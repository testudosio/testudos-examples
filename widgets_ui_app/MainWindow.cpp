#include "MainWindow.h"

#include "CppExposedObject.h"
#include "Pages.h"
#include "ui_MainWindow.h"

namespace testudos {
namespace examples {

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    auto *cppObject = new CppExposedObject(this);
    cppObject->setObjectName("cppExposedObject");
    ui->pageCppProperties->setCppObject(cppObject);
}

MainWindow::~MainWindow()
{
    delete ui;
}

} // namespace examples
} // namespace testudos
