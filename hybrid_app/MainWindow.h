#pragma once

#include <QMainWindow>

class QQuickView;
class QQuickWidget;
class QTabWidget;

namespace testudos::examples {

/**
 * @brief Widgets window with QML in a QQuickWidget, in window containers and on a lazy tab,
 *        plus a separate window with a container in a scroll area.
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(bool jsEngineOnly, QWidget *parent = nullptr);

    QTabWidget *tabs() const { return m_tabs; }
    QQuickWidget *quickWidget() const { return m_quickWidget; }
    QQuickView *containerView() const { return m_containerView; }
    QQuickWidget *lazyQuickWidget() const { return m_lazyQuickWidget; }

private:
    QWidget *createWidgetsPage();
    QWidget *createQuickWidgetPage();
    QQuickView *createSceneView(const QString &sceneName, const QString &objectName);
    QWidget *createContainer(QQuickView *view, const QString &objectName, QWidget *parent);
    void showScrollWindow();
    void createLazyQuickWidget();

    QTabWidget *m_tabs = nullptr;
    QQuickWidget *m_quickWidget = nullptr;
    QQuickView *m_containerView = nullptr;
    QQuickWidget *m_lazyQuickWidget = nullptr;
    QWidget *m_lazyPage = nullptr;
    QWidget *m_scrollWindow = nullptr;
};

} // namespace testudos::examples
