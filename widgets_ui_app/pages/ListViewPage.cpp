#include "Pages.h"

#include "CustomWidgets.h"
#include "ui_PageListView.h"

namespace testudos {
namespace examples {

ListViewPage::ListViewPage(QWidget *parent)
    : QScrollArea(parent)
    , ui(new Ui::PageListView)
{
    ui->setupUi(this);

    populateTestList(ui->testListView);
    ui->listCountLabel->setText(tr("Items: %1").arg(ui->testListView->count()));

    connect(ui->testListView, &QListWidget::currentRowChanged, this, [this](int row) {
        ui->listSelectedLabel->setText(tr("Selected: %1").arg(row < 0 ? tr("none") : QString::number(row)));
    });
}

ListViewPage::~ListViewPage()
{
    delete ui;
}

} // namespace examples
} // namespace testudos
