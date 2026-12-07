#include "SignalsPage.h"

namespace testudos {
namespace examples {

SignalsPage::SignalsPage(QWidget *parent)
    : PageBase("pageSignals", parent)
{
    auto *s = new TestSection(tr("Testing signal clicked subscription"),
                              tr("The test sets the subscription id and emits clicked() over RPC. "
                                 "The button stays disabled intentionally."));
    s->body()->addWidget(makeField("signalSubscriptionIdField", tr("Subscription id from test"), false));
    auto *btn = makeButton("signalTestButton", tr("Disabled signal source button"));
    btn->setEnabled(false);
    auto *clickCount = makeLabel("signalTestButtonClickCountLabel", tr("Clicked count: 0"));
    auto *emissions = makeLabel("signalEmissionCountLabel", tr("Signal emissions: 0"));
    connect(btn, &QPushButton::clicked, this, [=]() {
        ++m_clicks;
        clickCount->setText(tr("Clicked count: %1").arg(m_clicks));
        emissions->setText(tr("Signal emissions: %1").arg(m_clicks));
    });
    s->body()->addWidget(btn);
    s->body()->addWidget(clickCount);
    s->body()->addWidget(emissions);
    content()->addWidget(s);
}

} // namespace examples
} // namespace testudos
