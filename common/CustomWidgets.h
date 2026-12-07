#pragma once

#include <QFrame>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>

namespace testudos {
namespace examples {

/// Promoted-widget stand-in for QML CustomButton.
class CustomButton : public QPushButton
{
    Q_OBJECT
public:
    explicit CustomButton(QWidget *parent = nullptr);
};

/// QLabel that emits clicked() on left press; stands in for globalTextLabel.
class ClickableLabel : public QLabel
{
    Q_OBJECT
public:
    using QLabel::QLabel;
signals:
    void clicked();

protected:
    void mousePressEvent(QMouseEvent *event) override;
};

/// Counts double clicks.
class DoubleClickZone : public QFrame
{
    Q_OBJECT
public:
    explicit DoubleClickZone(QWidget *parent = nullptr);
signals:
    void doubleClicked();

protected:
    void mouseDoubleClickEvent(QMouseEvent *event) override;
};

/// Counts real Enter events.
class HoverZone : public QFrame
{
    Q_OBJECT
public:
    explicit HoverZone(QWidget *parent = nullptr);
signals:
    void entered();

protected:
    void enterEvent(QEnterEvent *event) override;
};

/// Square that follows the mouse inside its parent while pressed.
class DraggableSquare : public QFrame
{
    Q_OBJECT
public:
    explicit DraggableSquare(QWidget *parent = nullptr);
signals:
    void moved();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void moveEvent(QMoveEvent *event) override;

private:
    QPoint m_grab;
};

/// Group box with a wrapped description label; add content via body().
class TestSection : public QFrame
{
    Q_OBJECT
public:
    TestSection(const QString &title, const QString &description, QWidget *parent = nullptr);
    QVBoxLayout *body() const { return m_body; }

private:
    QVBoxLayout *m_body;
};

/// Fills list with ten rows (title, subtitle, checkbox); names end with the row index.
void populateTestList(QListWidget *list);

} // namespace examples
} // namespace testudos
