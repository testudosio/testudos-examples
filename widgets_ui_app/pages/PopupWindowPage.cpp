#include "Pages.h"

#include "PageHelpers.h"
#include "ui_ExtraWindow.h"
#include "ui_PagePopupWindow.h"
#include "ui_PopupDialog.h"

#include <QDialog>

namespace testudos {
namespace examples {

namespace {

// Form-backed dialog standing in for the QML Popup (non-modal).
class PopupDialog : public QDialog
{
public:
    explicit PopupDialog(QWidget *parent)
        : QDialog(parent)
    {
        ui.setupUi(this);
        connect(ui.counterButton, &QPushButton::clicked, this, [this]() {
            const int n = ui.counterButton->property("clickCount").toInt() + 1;
            ui.counterButton->setProperty("clickCount", n);
            ui.counterText->setText(tr("Button clicked: %1").arg(n));
        });
    }

private:
    Ui::PopupDialog ui;
};

// Separate top-level window with the big custom button.
class ExtraWindow : public QWidget
{
public:
    explicit ExtraWindow(QWidget *parent)
        : QWidget(parent, Qt::Window)
    {
        ui.setupUi(this);
        // Designer fonts have no pixel size, so it is set here.
        auto setPixelSize = [this](int px) {
            QFont f = ui.bigButton->font();
            f.setPixelSize(px);
            ui.bigButton->setFont(f);
        };
        setPixelSize(10);
        connect(ui.bigButton, &QPushButton::clicked, this, [=]() {
            setPixelSize(30);
            ui.buttonFontPixelSizeText->setText(
                tr("Button pixel size: %1").arg(ui.bigButton->font().pixelSize()));
        });
    }

private:
    Ui::ExtraWindow ui;
};

} // namespace

PopupWindowPage::PopupWindowPage(QWidget *parent)
    : QScrollArea(parent)
    , ui(new Ui::PagePopupWindow)
{
    ui->setupUi(this);

    auto *popup = new PopupDialog(this);
    auto *window = new ExtraWindow(this);
    connect(ui->openPopupButton, &QPushButton::clicked, popup, &QDialog::show);
    connect(ui->openWindowButton, &QPushButton::clicked, window, &QWidget::show);
}

PopupWindowPage::~PopupWindowPage()
{
    delete ui;
}

} // namespace examples
} // namespace testudos
