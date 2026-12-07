#include "Pages.h"

#include "PageHelpers.h"
#include "ui_PageObjectSearch.h"

namespace testudos {
namespace examples {

ObjectSearchPage::ObjectSearchPage(QWidget *parent)
    : QScrollArea(parent)
    , ui(new Ui::PageObjectSearch)
{
    ui->setupUi(this);

    connect(ui->okButton, &QPushButton::clicked, this, [this]() {
        ui->okButton->setText(tr("Find by type (Found!)"));
        ui->okButton->setStyleSheet(bg("#2e7d32"));
    });
    connect(ui->globalTextLabel, &ClickableLabel::clicked, this, [this]() {
        ui->globalTextLabel->setText(tr("Find By Text (Found!)"));
        ui->globalTextLabel->setStyleSheet("background-color: #2e7d32; color: #ffffff; border-radius: 4px;");
    });
}

ObjectSearchPage::~ObjectSearchPage()
{
    delete ui;
}

} // namespace examples
} // namespace testudos
