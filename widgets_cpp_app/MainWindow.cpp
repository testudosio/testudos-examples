#include "MainWindow.h"

#include "CppExposedObject.h"
#include "pages/AutArgsPage.h"
#include "pages/ButtonsClicksPage.h"
#include "pages/CppPropertiesPage.h"
#include "pages/InputsPage.h"
#include "pages/ListViewPage.h"
#include "pages/MouseAndDragPage.h"
#include "pages/ObjectSearchPage.h"
#include "pages/PopupWindowPage.h"
#include "pages/SignalsPage.h"

#include <QLabel>
#include <QTabWidget>
#include <QVBoxLayout>

namespace testudos {
namespace examples {

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setObjectName("mainWindow");
    setWindowTitle(tr("Testudos Test App"));
    resize(1120, 750);

    auto *central = new QWidget(this);
    auto *layout = new QVBoxLayout(central);
    auto *header = new QLabel(tr("Test app for E2E scenarios - tabbed layout"), central);
    QFont bold = header->font();
    bold.setBold(true);
    header->setFont(bold);
    layout->addWidget(header);

    auto *tabs = new QTabWidget(central);
    tabs->setObjectName("mainTabBar");
    layout->addWidget(tabs);
    setCentralWidget(central);

    auto *cppObject = new CppExposedObject(this);
    cppObject->setObjectName("cppExposedObject");

    tabs->addTab(new ButtonsClicksPage(tabs), tr("Buttons"));
    tabs->addTab(new SignalsPage(tabs), tr("Signals"));
    tabs->addTab(new InputsPage(tabs), tr("Inputs"));
    tabs->addTab(new ObjectSearchPage(tabs), tr("Object Search"));
    // "&&" shows a literal "&"; a single "&" is hidden and underlines the next letter (keyboard shortcut).
    tabs->addTab(new MouseAndDragPage(tabs), tr("Mouse && Drag"));
    tabs->addTab(new CppPropertiesPage(cppObject, tabs), tr("C++ Objects"));
    tabs->addTab(new AutArgsPage(tabs), tr("AUT Args"));
    tabs->addTab(new PopupWindowPage(tabs), tr("Popup && Window"));
    tabs->addTab(new ListViewPage(tabs), tr("List View"));
}

} // namespace examples
} // namespace testudos
