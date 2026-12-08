#include "Pages.h"

#include "PageHelpers.h"
#include "ui_PageButtonsClicks.h"

namespace testudos {
namespace examples {

ButtonsClicksPage::ButtonsClicksPage(QWidget *parent)
    : QScrollArea(parent)
    , ui(new Ui::PageButtonsClicks)
{
    ui->setupUi(this);

    connect(ui->primaryButton, &QPushButton::clicked, this, [this]() {
        m_primaryGreen = !m_primaryGreen;
        ui->primaryButton->setStyleSheet(bg(m_primaryGreen ? "green" : "steelblue"));
        ui->primaryButtonClickCount->setText(tr("Primary: %1").arg(++m_primary));
    });
    connect(ui->secondaryButton, &QPushButton::clicked, this,
            [this]() { ui->secondaryButtonClickCount->setText(tr("Secondary: %1").arg(++m_secondary)); });
    connect(ui->coordinateClickButton, &QPushButton::clicked, this,
            [this]() { ui->coordinateButtonClickCount->setText(tr("Coordinate: %1").arg(++m_coordinate)); });
    connect(ui->customSpyButton, &QPushButton::clicked, this, [this]() {
        ui->customSpyButton->setStyleSheet(bg("#f59e0b"));
        ui->customButtonColorStatusLabel->setText(tr("Custom button color: #f59e0b"));
    });

    auto recolor = [this](QPushButton *b, const char *color) {
        b->setStyleSheet(bg(color));
        b->setProperty("twinColor", color);
        ui->twinColorStatusLabel->setText(tr("Color change status: objectName=%1, id=%2")
                                              .arg(ui->twinByName->property("twinColor").toString(),
                                                   ui->twinById->property("twinColor").toString()));
    };
    connect(ui->twinByName, &QPushButton::clicked, this, [=]() { recolor(ui->twinByName, "#32b768"); });
    connect(ui->twinById, &QPushButton::clicked, this, [=]() { recolor(ui->twinById, "#4f7cff"); });
}

ButtonsClicksPage::~ButtonsClicksPage()
{
    delete ui;
}

} // namespace examples
} // namespace testudos
