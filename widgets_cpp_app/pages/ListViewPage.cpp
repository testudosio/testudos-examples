#include "ListViewPage.h"

namespace testudos {
namespace examples {

ListViewPage::ListViewPage(QWidget *parent)
    : PageBase("pageListView", parent)
{
    auto *s = new TestSection(tr("List view with delegates"),
                              tr("Each row widget has a title, a subtitle and a checkbox, all with object names. "
                                 "Use it to check spy mode on repeated items."));
    auto *selected = makeLabel("listSelectedLabel", tr("Selected: none"));
    auto *list = new QListWidget;
    list->setObjectName("testListView");
    list->setFixedHeight(320);
    populateTestList(list);
    auto *count = makeLabel("listCountLabel", tr("Items: %1").arg(list->count()));

    connect(list, &QListWidget::currentRowChanged, this, [=](int row) {
        selected->setText(tr("Selected: %1").arg(row < 0 ? tr("none") : QString::number(row)));
    });

    s->body()->addWidget(selected);
    s->body()->addWidget(list);
    s->body()->addWidget(count);
    content()->addWidget(s);
    content()->addStretch();
}

} // namespace examples
} // namespace testudos
