#pragma once

#include <QScrollArea>
#include <QString>

namespace Ui {
class PageButtonsClicks;
class PageSignals;
class PageInputs;
class PageObjectSearch;
class PageMouseAndDrag;
class PageAutArgs;
class PagePopupWindow;
class PageCppProperties;
class PageListView;
}

namespace testudos {
namespace examples {

class CppExposedObject;

// Each page is a .ui form (QScrollArea root); behavior is wired in the matching .cpp.
class ButtonsClicksPage : public QScrollArea
{
    Q_OBJECT
public:
    explicit ButtonsClicksPage(QWidget *parent = nullptr);
    ~ButtonsClicksPage() override;

private:
    Ui::PageButtonsClicks *ui;
    int m_primary = 0;
    int m_secondary = 0;
    int m_coordinate = 0;
    bool m_primaryGreen = true;
};

class SignalsPage : public QScrollArea
{
    Q_OBJECT
public:
    explicit SignalsPage(QWidget *parent = nullptr);
    ~SignalsPage() override;

private:
    Ui::PageSignals *ui;
    int m_clicks = 0;
};

class InputsPage : public QScrollArea
{
    Q_OBJECT
public:
    explicit InputsPage(QWidget *parent = nullptr);
    ~InputsPage() override;

private:
    Ui::PageInputs *ui;
};

class ObjectSearchPage : public QScrollArea
{
    Q_OBJECT
public:
    explicit ObjectSearchPage(QWidget *parent = nullptr);
    ~ObjectSearchPage() override;

private:
    Ui::PageObjectSearch *ui;
};

class MouseAndDragPage : public QScrollArea
{
    Q_OBJECT
public:
    explicit MouseAndDragPage(QWidget *parent = nullptr);
    ~MouseAndDragPage() override;

private:
    Ui::PageMouseAndDrag *ui;
    int m_doubleClicks = 0;
    int m_hovers = 0;
};

class AutArgsPage : public QScrollArea
{
    Q_OBJECT
public:
    explicit AutArgsPage(QWidget *parent = nullptr);
    ~AutArgsPage() override;

private:
    Ui::PageAutArgs *ui;
};

class PopupWindowPage : public QScrollArea
{
    Q_OBJECT
public:
    explicit PopupWindowPage(QWidget *parent = nullptr);
    ~PopupWindowPage() override;

private:
    Ui::PagePopupWindow *ui;
};

class CppPropertiesPage : public QScrollArea
{
    Q_OBJECT
public:
    explicit CppPropertiesPage(QWidget *parent = nullptr);
    ~CppPropertiesPage() override;
    void setCppObject(CppExposedObject *cppObject);

private:
    Ui::PageCppProperties *ui;
    CppExposedObject *m_cppObject = nullptr;
    QString m_namePrefix;
    QString m_addrPrefix;
};

class ListViewPage : public QScrollArea
{
    Q_OBJECT
public:
    explicit ListViewPage(QWidget *parent = nullptr);
    ~ListViewPage() override;

private:
    Ui::PageListView *ui;
};

} // namespace examples
} // namespace testudos
