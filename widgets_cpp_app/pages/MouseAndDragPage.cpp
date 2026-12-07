#include "MouseAndDragPage.h"

namespace testudos {
namespace examples {

MouseAndDragPage::MouseAndDragPage(QWidget *parent)
    : PageBase("pageMouseAndDrag", parent)
{
    auto *s1 = new TestSection(tr("Synthetic mouse input"),
                               tr("Double-click and hover are counted in labels for E2E assertions."));
    auto *dbl = new DoubleClickZone;
    dbl->setObjectName("doubleClickZone");
    auto *dblLabel = makeLabel("doubleClickCountLabel", tr("Double clicks: 0"));
    connect(dbl, &DoubleClickZone::doubleClicked, this,
            [=]() { dblLabel->setText(tr("Double clicks: %1").arg(++m_doubleClicks)); });
    auto *hover = new HoverZone;
    hover->setObjectName("hoverZone");
    auto *hoverLabel = makeLabel("hoverEnterCountLabel", tr("Hover enters: 0"));
    connect(hover, &HoverZone::entered, this,
            [=]() { hoverLabel->setText(tr("Hover enters: %1").arg(++m_hovers)); });
    s1->body()->addWidget(dbl);
    s1->body()->addWidget(dblLabel);
    s1->body()->addWidget(hover);
    s1->body()->addWidget(hoverLabel);
    content()->addWidget(s1);

    auto *s2 = new TestSection(tr("Draggable square playground"),
                               tr("Drag the square inside the playfield. The right target is fixed."));
    auto *playfield = new QFrame;
    playfield->setObjectName("dragPlayfield");
    playfield->setFixedSize(500, 180);
    playfield->setStyleSheet("#dragPlayfield { background: #f4f4f4; border: 2px solid #666; }");
    auto *square = new DraggableSquare(playfield);
    square->setObjectName("draggableSquare");
    square->move(16, (180 - square->height()) / 2);
    auto *target = new QFrame(playfield);
    target->setObjectName("dragRightTarget");
    target->setFixedSize(18, 18);
    target->setStyleSheet("background: #9aa4b2; border-radius: 9px;");
    target->move(500 - 28, (180 - 18) / 2);
    auto *posLabel = makeLabel("draggableSquarePositionLabel", tr("Square position: 16, 70"));
    connect(square, &DraggableSquare::moved, this,
            [=]() { posLabel->setText(tr("Square position: %1, %2").arg(square->x()).arg(square->y())); });
    s2->body()->addWidget(playfield);
    s2->body()->addWidget(posLabel);
    content()->addWidget(s2);
}

} // namespace examples
} // namespace testudos
