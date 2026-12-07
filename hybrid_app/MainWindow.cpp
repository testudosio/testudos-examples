#include "MainWindow.h"

#include <QJSEngine>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QQuickView>
#include <QQuickWidget>
#include <QScrollArea>
#include <QTabWidget>
#include <QVBoxLayout>

namespace testudos::examples {

namespace {

QUrl scene(const QString &name)
{
    return QUrl(QStringLiteral("qrc:/hybrid/%1.qml").arg(name));
}

} // namespace

MainWindow::MainWindow(bool jsEngineOnly, QWidget *parent)
    : QMainWindow(parent)
{
    setObjectName(QStringLiteral("hybridMainWindow"));
    setWindowTitle(QStringLiteral("Testudos Hybrid App"));
    resize(640, 480);

    m_tabs = new QTabWidget(this);
    m_tabs->setObjectName(QStringLiteral("hybridTabs"));
    m_tabs->addTab(createWidgetsPage(), QStringLiteral("Widgets"));
    setCentralWidget(m_tabs);

    // A Widgets app that loads Qt Qml only for scripting: no Qt Quick content at all.
    if (jsEngineOnly) {
        auto *engine = new QJSEngine(this);
        engine->setObjectName(QStringLiteral("scriptEngine"));
        engine->evaluate(QStringLiteral("1 + 1"));
        return;
    }

    m_tabs->addTab(createQuickWidgetPage(), QStringLiteral("QQuickWidget"));
    m_containerView = createSceneView(QStringLiteral("ContainerScene"), QStringLiteral("containerView"));
    m_tabs->addTab(createContainer(m_containerView, QStringLiteral("quickContainer"), m_tabs),
                   QStringLiteral("Container"));
    m_lazyPage = new QWidget(m_tabs);
    m_lazyPage->setObjectName(QStringLiteral("lazyPage"));
    new QVBoxLayout(m_lazyPage);
    m_tabs->addTab(m_lazyPage, QStringLiteral("Lazy QQuickWidget"));
    connect(m_tabs, &QTabWidget::currentChanged, this, [this](int index) {
        if (m_tabs->widget(index) == m_lazyPage) {
            createLazyQuickWidget();
        }
    });

    // A second container page shares the first one's rect while both are hidden.
    QQuickView *secondView = createSceneView(QStringLiteral("SecondContainerScene"),
                                             QStringLiteral("secondContainerView"));
    m_tabs->addTab(createContainer(secondView, QStringLiteral("secondQuickContainer"), m_tabs),
                   QStringLiteral("Second container"));

    auto *scrollButton = new QPushButton(QStringLiteral("Open scroll window"), m_tabs->widget(0));
    scrollButton->setObjectName(QStringLiteral("scrollWindowButton"));
    qobject_cast<QVBoxLayout *>(m_tabs->widget(0)->layout())->insertWidget(3, scrollButton);
    connect(scrollButton, &QPushButton::clicked, this, &MainWindow::showScrollWindow);
}

QWidget *MainWindow::createWidgetsPage()
{
    auto *page = new QWidget(m_tabs);
    page->setObjectName(QStringLiteral("widgetsPage"));
    auto *layout = new QVBoxLayout(page);
    auto *button = new QPushButton(QStringLiteral("Widget button"), page);
    button->setObjectName(QStringLiteral("widgetButton"));
    auto *lineEdit = new QLineEdit(page);
    lineEdit->setObjectName(QStringLiteral("widgetLineEdit"));
    auto *counter = new QLabel(QStringLiteral("Clicks: 0"), page);
    counter->setObjectName(QStringLiteral("widgetCounter"));
    connect(button, &QPushButton::clicked, counter, [counter]() {
        static int clicks = 0;
        counter->setText(QStringLiteral("Clicks: %1").arg(++clicks));
    });
    layout->addWidget(button);
    layout->addWidget(lineEdit);
    layout->addWidget(counter);
    layout->addStretch();
    return page;
}

QWidget *MainWindow::createQuickWidgetPage()
{
    m_quickWidget = new QQuickWidget(m_tabs);
    m_quickWidget->setObjectName(QStringLiteral("quickWidget"));
    m_quickWidget->setResizeMode(QQuickWidget::SizeRootObjectToView);
    m_quickWidget->setSource(scene(QStringLiteral("QuickWidgetScene")));
    return m_quickWidget;
}

QQuickView *MainWindow::createSceneView(const QString &sceneName, const QString &objectName)
{
    auto *view = new QQuickView;
    view->setObjectName(objectName);
    view->setResizeMode(QQuickView::SizeRootObjectToView);
    view->setSource(scene(sceneName));
    return view;
}

QWidget *MainWindow::createContainer(QQuickView *view, const QString &objectName, QWidget *parent)
{
    QWidget *container = QWidget::createWindowContainer(view, parent);
    container->setObjectName(objectName);
    return container;
}

// Qt makes a container in a scroll area native, and its sibling widgets too. In the main window
// that would move the scenes of containers already shown, so it gets a window of its own.
void MainWindow::showScrollWindow()
{
    if (m_scrollWindow == nullptr) {
        m_scrollWindow = new QWidget(this, Qt::Window);
        m_scrollWindow->setObjectName(QStringLiteral("scrollWindow"));
        m_scrollWindow->setWindowTitle(QStringLiteral("Scroll window"));
        m_scrollWindow->resize(400, 300);
        auto *scrollArea = new QScrollArea(m_scrollWindow);
        scrollArea->setObjectName(QStringLiteral("scrollArea"));
        scrollArea->setWidgetResizable(true);
        QQuickView *view = createSceneView(QStringLiteral("ScrollContainerScene"),
                                           QStringLiteral("scrollContainerView"));
        scrollArea->setWidget(
            createContainer(view, QStringLiteral("scrollQuickContainer"), scrollArea));
        (new QVBoxLayout(m_scrollWindow))->addWidget(scrollArea);
    }
    m_scrollWindow->show();
}

void MainWindow::createLazyQuickWidget()
{
    if (m_lazyQuickWidget != nullptr) {
        return;
    }
    m_lazyQuickWidget = new QQuickWidget(m_lazyPage);
    m_lazyQuickWidget->setObjectName(QStringLiteral("lazyQuickWidget"));
    m_lazyQuickWidget->setResizeMode(QQuickWidget::SizeRootObjectToView);
    m_lazyQuickWidget->setSource(scene(QStringLiteral("LazyScene")));
    m_lazyPage->layout()->addWidget(m_lazyQuickWidget);
}

} // namespace testudos::examples
