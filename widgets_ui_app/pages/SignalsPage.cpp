#include "Pages.h"

#include "PageHelpers.h"
#include "ui_PageSignals.h"

namespace testudos {
namespace examples {

SignalsPage::SignalsPage(QWidget *parent)
    : QScrollArea(parent)
    , ui(new Ui::PageSignals)
{
    ui->setupUi(this);
    wireFieldColors(this);

    connect(ui->signalTestButton, &QPushButton::clicked, this, [this]() {
        ++m_clicks;
        ui->signalTestButtonClickCountLabel->setText(tr("Clicked count: %1").arg(m_clicks));
        ui->signalEmissionCountLabel->setText(tr("Signal emissions: %1").arg(m_clicks));
    });
}

SignalsPage::~SignalsPage()
{
    delete ui;
}

} // namespace examples
} // namespace testudos
