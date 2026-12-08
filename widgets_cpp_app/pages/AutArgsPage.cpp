#include "AutArgsPage.h"

#include <QCoreApplication>

namespace testudos {
namespace examples {

AutArgsPage::AutArgsPage(QWidget *parent)
    : PageBase("pageAutArgs", parent)
{
    auto *s = new TestSection(tr("Testing AUT profile arguments"),
                              tr("Run different AUT profiles and validate arguments shown in this field."));
    auto *args = makeField("autArgsLabel", {}, false, 520);
    args->setText(QCoreApplication::arguments().mid(1).join(' '));
    s->body()->addWidget(args);
    content()->addWidget(s);
}

} // namespace examples
} // namespace testudos
