#include "PopupWindowPage.h"

#include <QDialog>
#include <QHBoxLayout>

namespace testudos {
namespace examples {

PopupWindowPage::PopupWindowPage(QWidget *parent)
    : PageBase("pagePopupWindow", parent)
{
    auto *row = new QHBoxLayout;
    auto *openPopup = new QPushButton(tr("Open Popup"));
    openPopup->setObjectName("openPopupButton");
    auto *openWindow = new QPushButton(tr("Open Window"));
    openWindow->setObjectName("openWindowButton");
    row->addWidget(openPopup);
    row->addWidget(openWindow);
    row->addStretch();
    content()->addLayout(row);

    // Separate top-level window.
    auto *window = new QWidget(this, Qt::Window);
    window->setObjectName("window");
    window->resize(500, 500);
    auto *wl = new QVBoxLayout(window);
    wl->setAlignment(Qt::AlignCenter);
    auto *fontText = makeLabel("buttonFontPixelSizeText", tr("Button pixel size: 10"));
    auto *big = new CustomButton;
    big->setObjectName("bigButton");
    big->setText(tr("bigButton"));
    auto setPixelSize = [big](int px) {
        QFont f = big->font();
        f.setPixelSize(px);
        big->setFont(f);
    };
    setPixelSize(10);
    auto *closeWindow = new QPushButton(tr("close Window"));
    closeWindow->setObjectName("closeWindowButton");
    wl->addWidget(fontText, 0, Qt::AlignHCenter);
    wl->addWidget(big, 0, Qt::AlignHCenter);
    wl->addWidget(closeWindow, 0, Qt::AlignHCenter);
    connect(big, &QPushButton::clicked, this, [=]() {
        setPixelSize(30);
        fontText->setText(tr("Button pixel size: %1").arg(big->font().pixelSize()));
    });
    connect(closeWindow, &QPushButton::clicked, window, &QWidget::close);
    connect(openWindow, &QPushButton::clicked, window, &QWidget::show);

    // Non-modal dialog stands in for the QML Popup.
    auto *popup = new QDialog(this);
    popup->setObjectName("popup");
    popup->setModal(false);
    popup->resize(500, 500);
    auto *pl = new QVBoxLayout(popup);
    pl->setAlignment(Qt::AlignCenter);
    auto *counterRow = new QHBoxLayout;
    auto *counter = new QPushButton(tr("default"));
    counter->setObjectName("counterButton");
    counter->setFixedSize(200, 80);
    counter->setProperty("clickCount", 0);
    auto *counterText = makeLabel("counterText", tr("Button clicked: 0"));
    connect(counter, &QPushButton::clicked, this, [=]() {
        const int n = counter->property("clickCount").toInt() + 1;
        counter->setProperty("clickCount", n);
        counterText->setText(tr("Button clicked: %1").arg(n));
    });
    counterRow->addWidget(counter);
    counterRow->addWidget(counterText);
    auto *closePopup = new QPushButton(tr("close Popup"));
    closePopup->setObjectName("closePopupButton");
    pl->addLayout(counterRow);
    pl->addWidget(closePopup, 0, Qt::AlignHCenter);
    connect(closePopup, &QPushButton::clicked, popup, &QDialog::close);
    connect(openPopup, &QPushButton::clicked, popup, &QDialog::show);
}

} // namespace examples
} // namespace testudos
