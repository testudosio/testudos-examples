#include "ButtonsClicksPage.h"

#include <QHBoxLayout>

namespace testudos {
namespace examples {

ButtonsClicksPage::ButtonsClicksPage(QWidget *parent)
    : PageBase("pageButtonsClicks", parent)
{
    auto *s1 = new TestSection(tr("Testing 3 button clicks"),
                               tr("Click primary and secondary buttons and verify the visible click counters."));
    auto *primary = makeButton("primaryButton", tr("primary"));
    primary->setStyleSheet(bg("green"));
    auto *primaryCount = makeLabel("primaryButtonClickCount", tr("Primary: 0"));
    auto *secondary = makeButton("secondaryButton", tr("secondary"));
    auto *secondaryCount = makeLabel("secondaryButtonClickCount", tr("Secondary: 0"));
    connect(primary, &QPushButton::clicked, this, [=]() {
        m_primaryGreen = !m_primaryGreen;
        primary->setStyleSheet(bg(m_primaryGreen ? "green" : "steelblue"));
        primaryCount->setText(tr("Primary: %1").arg(++m_primary));
    });
    connect(secondary, &QPushButton::clicked, this,
            [=]() { secondaryCount->setText(tr("Secondary: %1").arg(++m_secondary)); });
    s1->body()->addWidget(primary);
    s1->body()->addWidget(primaryCount);
    s1->body()->addWidget(secondary);
    s1->body()->addWidget(secondaryCount);
    content()->addWidget(s1);

    auto *s2 = new TestSection(tr("Coordinates click target"),
                               tr("Click this target by coordinates and verify its counter."));
    auto *coord = makeButton("coordinateClickButton", tr("Coordinate target"));
    auto *coordCount = makeLabel("coordinateButtonClickCount", tr("Coordinate: 0"));
    connect(coord, &QPushButton::clicked, this,
            [=]() { coordCount->setText(tr("Coordinate: %1").arg(++m_coordinate)); });
    s2->body()->addWidget(coord);
    s2->body()->addWidget(coordCount);
    content()->addWidget(s2);

    auto *s3 = new TestSection(tr("Custom widget"),
                               tr("This is a custom button class. Click it to change its color."));
    auto *custom = new CustomButton;
    custom->setObjectName("customSpyButton");
    custom->setFixedWidth(220);
    custom->setStyleSheet(bg("#7b8ba3"));
    auto *customStatus = makeLabel("customButtonColorStatusLabel", tr("Custom button color: #7b8ba3"));
    connect(custom, &QPushButton::clicked, this, [=]() {
        custom->setStyleSheet(bg("#f59e0b"));
        customStatus->setText(tr("Custom button color: #f59e0b"));
    });
    s3->body()->addWidget(custom);
    s3->body()->addWidget(customStatus);
    content()->addWidget(s3);

    auto *s4 = new TestSection(tr("Twin buttons"),
                               tr("Find both twins by objectName and change their colors."));
    auto *row = new QHBoxLayout;
    auto *twinName = makeButton("twinByName", tr("Twin by objectName"), 240);
    auto *twinId = makeButton("twinById", tr("Twin by id"), 220);
    twinName->setStyleSheet(bg("#7b8ba3"));
    twinId->setStyleSheet(bg("#7b8ba3"));
    twinName->setProperty("twinColor", "#7b8ba3");
    twinId->setProperty("twinColor", "#7b8ba3");
    row->addWidget(twinName);
    row->addWidget(twinId);
    row->addStretch();
    auto *twinStatus = makeLabel("twinColorStatusLabel",
                                 tr("Color change status: objectName=#7b8ba3, id=#7b8ba3"));
    auto recolor = [=](QPushButton *b, const char *color) {
        b->setStyleSheet(bg(color));
        b->setProperty("twinColor", color);
        twinStatus->setText(tr("Color change status: objectName=%1, id=%2")
                                .arg(twinName->property("twinColor").toString(),
                                     twinId->property("twinColor").toString()));
    };
    connect(twinName, &QPushButton::clicked, this, [=]() { recolor(twinName, "#32b768"); });
    connect(twinId, &QPushButton::clicked, this, [=]() { recolor(twinId, "#4f7cff"); });
    s4->body()->addLayout(row);
    s4->body()->addWidget(twinStatus);
    content()->addWidget(s4);
}

} // namespace examples
} // namespace testudos
