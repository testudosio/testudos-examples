#include "Pages.h"

#include "PageHelpers.h"
#include "ui_PageMouseAndDrag.h"

namespace testudos {
namespace examples {

MouseAndDragPage::MouseAndDragPage(QWidget *parent)
    : QScrollArea(parent)
    , ui(new Ui::PageMouseAndDrag)
{
    ui->setupUi(this);

    connect(ui->doubleClickZone, &DoubleClickZone::doubleClicked, this,
            [this]() { ui->doubleClickCountLabel->setText(tr("Double clicks: %1").arg(++m_doubleClicks)); });
    connect(ui->hoverZone, &HoverZone::entered, this,
            [this]() { ui->hoverEnterCountLabel->setText(tr("Hover enters: %1").arg(++m_hovers)); });
    connect(ui->draggableSquare, &DraggableSquare::moved, this, [this]() {
        ui->draggableSquarePositionLabel->setText(
            tr("Square position: %1, %2").arg(ui->draggableSquare->x()).arg(ui->draggableSquare->y()));
    });
}

MouseAndDragPage::~MouseAndDragPage()
{
    delete ui;
}

} // namespace examples
} // namespace testudos
