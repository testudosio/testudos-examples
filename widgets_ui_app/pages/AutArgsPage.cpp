#include "Pages.h"

#include "PageHelpers.h"
#include "ui_PageAutArgs.h"

#include <QCoreApplication>

namespace testudos {
namespace examples {

AutArgsPage::AutArgsPage(QWidget *parent)
    : QScrollArea(parent)
    , ui(new Ui::PageAutArgs)
{
    ui->setupUi(this);
    wireFieldColors(this);
    ui->autArgsLabel->setText(QCoreApplication::arguments().mid(1).join(' '));
}

AutArgsPage::~AutArgsPage()
{
    delete ui;
}

} // namespace examples
} // namespace testudos
