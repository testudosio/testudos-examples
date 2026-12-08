#pragma once

#include <QLineEdit>
#include <QString>

namespace testudos {
namespace examples {

inline const char *kSetColor = "color: #0d47a1";
inline const char *kUnsetColor = "color: #7b8ba3";

inline QString bg(const QString &color)
{
    return QStringLiteral("background-color: %1").arg(color);
}

// Makes every line edit under root switch its styleSheet color when it gains or loses text.
inline void wireFieldColors(QWidget *root)
{
    const auto edits = root->findChildren<QLineEdit *>();
    for (QLineEdit *e : edits) {
        QObject::connect(e, &QLineEdit::textChanged, e, [e](const QString &t) {
            e->setStyleSheet(t.isEmpty() ? kUnsetColor : kSetColor);
        });
    }
}

} // namespace examples
} // namespace testudos
