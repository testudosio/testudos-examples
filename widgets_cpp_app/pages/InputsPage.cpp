#include "InputsPage.h"

#include <QApplication>

namespace testudos {
namespace examples {

InputsPage::InputsPage(QWidget *parent)
    : PageBase("pageInputs", parent)
{
    auto *s1 = new TestSection(tr("Input fields and focus"),
                               tr("Tests type text and verify focus changes. Ctrl+A, Ctrl+X from one "
                                  "field, Ctrl+V into another."));
    auto *source = makeField("textInput", tr("Ctrl+A, Ctrl+X source field"));
    auto *paste = makeField("textPasteInput", tr("Ctrl+V target field"));
    auto *sourceValue = makeLabel("textInputValueLabel", tr("TextInput value: "));
    auto *pasteValue = makeLabel("pasteInputValueLabel", tr("Paste target value: "));
    auto *focusLabel = makeLabel("activeFocusObjectNameLabel", tr("Active focus: <none>"));
    connect(source, &QLineEdit::textChanged, this,
            [=](const QString &t) { sourceValue->setText(tr("TextInput value: ") + t); });
    connect(paste, &QLineEdit::textChanged, this,
            [=](const QString &t) { pasteValue->setText(tr("Paste target value: ") + t); });
    connect(qApp, &QApplication::focusChanged, this, [=](QWidget *, QWidget *now) {
        QString name = now == nullptr ? QStringLiteral("<none>")
                                      : (now->objectName().isEmpty() ? QStringLiteral("QWidget") : now->objectName());
        focusLabel->setText(tr("Active focus: ") + name);
    });
    s1->body()->addWidget(makeField("mainTextField", tr("Main text")));
    s1->body()->addWidget(makeField("secondaryTextField", tr("Secondary text")));
    s1->body()->addWidget(source);
    s1->body()->addWidget(paste);
    s1->body()->addWidget(sourceValue);
    s1->body()->addWidget(pasteValue);
    s1->body()->addWidget(focusLabel);
    content()->addWidget(s1);

    auto *s2 = new TestSection(tr("Disabled fields controlled from tests"),
                               tr("This field is disabled in the UI, but tests can still set its value."));
    s2->body()->addWidget(makeField("rpcControlledField", tr("initial-disabled-value"), false));
    content()->addWidget(s2);
}

} // namespace examples
} // namespace testudos
