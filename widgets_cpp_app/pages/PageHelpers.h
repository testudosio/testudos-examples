#pragma once

#include "CustomWidgets.h"

#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QVBoxLayout>

namespace testudos {
namespace examples {

inline const char *kSetColor = "color: #0d47a1";
inline const char *kUnsetColor = "color: #7b8ba3";

// Colors are exposed through styleSheet, so tests compare these strings.
inline QString bg(const QString &color)
{
    return QStringLiteral("background-color: %1").arg(color);
}

/// Scrollable tab page; add sections to content().
class PageBase : public QScrollArea
{
public:
    explicit PageBase(const char *name, QWidget *parent = nullptr)
        : QScrollArea(parent)
    {
        setObjectName(name);
        setWidgetResizable(true);
        auto *inner = new QWidget;
        m_content = new QVBoxLayout(inner);
        m_content->setAlignment(Qt::AlignTop);
        setWidget(inner);
    }
    QVBoxLayout *content() const { return m_content; }

private:
    QVBoxLayout *m_content;
};

inline QPushButton *makeButton(const char *name, const QString &text, int width = 220)
{
    auto *b = new QPushButton(text);
    b->setObjectName(name);
    b->setFixedWidth(width);
    return b;
}

inline QLabel *makeLabel(const char *name, const QString &text)
{
    auto *l = new QLabel(text);
    l->setObjectName(name);
    return l;
}

// Line edit whose styleSheet color follows whether it holds text.
inline QLineEdit *makeField(const char *name, const QString &placeholder = {}, bool enabled = true,
                            int width = 420)
{
    auto *e = new QLineEdit;
    e->setObjectName(name);
    e->setPlaceholderText(placeholder);
    e->setEnabled(enabled);
    e->setFixedWidth(width);
    e->setStyleSheet(kUnsetColor);
    QObject::connect(e, &QLineEdit::textChanged, e, [e](const QString &t) {
        e->setStyleSheet(t.isEmpty() ? kUnsetColor : kSetColor);
    });
    return e;
}

} // namespace examples
} // namespace testudos
