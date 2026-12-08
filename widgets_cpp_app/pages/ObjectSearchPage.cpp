#include "ObjectSearchPage.h"

#include <QHBoxLayout>

namespace testudos {
namespace examples {

ObjectSearchPage::ObjectSearchPage(QWidget *parent)
    : PageBase("pageObjectSearch", parent)
{
    auto *s1 = new TestSection(tr("Type and text lookup targets"),
                               tr("Use one target to find by type and one to find by visible text."));
    auto *okButton = makeButton("okButton", tr("Find by type"), 180);
    okButton->setStyleSheet(bg("#7b8ba3"));
    connect(okButton, &QPushButton::clicked, this, [=]() {
        okButton->setText(tr("Find by type (Found!)"));
        okButton->setStyleSheet(bg("#2e7d32"));
    });
    auto *textLabel = new ClickableLabel(tr("Find By Text"));
    textLabel->setObjectName("globalTextLabel");
    textLabel->setFixedSize(180, okButton->sizeHint().height());
    textLabel->setAlignment(Qt::AlignCenter);
    textLabel->setStyleSheet("background-color: #7b8ba3; color: #ffffff; border-radius: 4px;");
    connect(textLabel, &ClickableLabel::clicked, this, [=]() {
        textLabel->setText(tr("Find By Text (Found!)"));
        textLabel->setStyleSheet("background-color: #2e7d32; color: #ffffff; border-radius: 4px;");
    });
    s1->body()->addWidget(okButton);
    s1->body()->addWidget(textLabel);
    content()->addWidget(s1);

    auto *s2 = new TestSection(tr("Children targets"),
                               tr("These two labels are direct children of childrenContainer."));
    auto *container = new QWidget;
    container->setObjectName("childrenContainer");
    container->setFixedHeight(40);
    auto *row = new QHBoxLayout(container);
    auto *one = makeLabel("childOne", tr("ChildOne (left)"));
    auto *two = makeLabel("childTwo", tr("ChildTwo (right)"));
    one->setStyleSheet(kUnsetColor);
    two->setStyleSheet(kUnsetColor);
    row->addWidget(one);
    row->addStretch();
    row->addWidget(two);
    s2->body()->addWidget(container);
    content()->addWidget(s2);

    auto *s3 = new TestSection(tr("List-like item targets"),
                               tr("Nested labels inside myList are searched by item text."));
    auto *list = new QWidget;
    list->setObjectName("myList");
    list->setFixedHeight(60);
    auto *settings = makeLabel("itemSettings", tr("SettingsCardItem"));
    auto *other = makeLabel("itemOther", tr("OtherBadgeItem"));
    settings->setParent(list);
    other->setParent(list);
    settings->move(4, 4);
    other->move(4, 24);
    settings->setStyleSheet(kUnsetColor);
    other->setStyleSheet(kUnsetColor);
    s3->body()->addWidget(list);
    content()->addWidget(s3);
}

} // namespace examples
} // namespace testudos
