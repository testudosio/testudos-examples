#include "Pages.h"

#include "PageHelpers.h"
#include "ui_PageInputs.h"

#include <QApplication>

namespace testudos {
namespace examples {

InputsPage::InputsPage(QWidget *parent)
    : QScrollArea(parent)
    , ui(new Ui::PageInputs)
{
    ui->setupUi(this);
    wireFieldColors(this);

    connect(ui->textInput, &QLineEdit::textChanged, this,
            [this](const QString &t) { ui->textInputValueLabel->setText(tr("TextInput value: ") + t); });
    connect(ui->textPasteInput, &QLineEdit::textChanged, this,
            [this](const QString &t) { ui->pasteInputValueLabel->setText(tr("Paste target value: ") + t); });
    connect(qApp, &QApplication::focusChanged, this, [this](QWidget *, QWidget *now) {
        QString name = now == nullptr ? QStringLiteral("<none>")
                                      : (now->objectName().isEmpty() ? QStringLiteral("QWidget") : now->objectName());
        ui->activeFocusObjectNameLabel->setText(tr("Active focus: ") + name);
    });
}

InputsPage::~InputsPage()
{
    delete ui;
}

} // namespace examples
} // namespace testudos
