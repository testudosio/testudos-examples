#include "CustomWidgets.h"

#include <QCheckBox>
#include <QHBoxLayout>
#include <QMouseEvent>

namespace testudos {
namespace examples {

CustomButton::CustomButton(QWidget *parent)
    : QPushButton(tr("Custom"), parent)
{}

void ClickableLabel::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        emit clicked();
    }
    QLabel::mousePressEvent(event);
}

DoubleClickZone::DoubleClickZone(QWidget *parent)
    : QFrame(parent)
{
    setStyleSheet("background: #e0e0e0; border-radius: 4px;");
    setFixedSize(200, 54);
}

void DoubleClickZone::mouseDoubleClickEvent(QMouseEvent *)
{
    emit doubleClicked();
}

HoverZone::HoverZone(QWidget *parent)
    : QFrame(parent)
{
    setStyleSheet("background: #ddeeff; border-radius: 4px;");
    setFixedSize(200, 54);
}

void HoverZone::enterEvent(QEnterEvent *event)
{
    QFrame::enterEvent(event);
    emit entered();
}

DraggableSquare::DraggableSquare(QWidget *parent)
    : QFrame(parent)
{
    setFixedSize(40, 40);
    setStyleSheet("background: #e74c3c; border-radius: 4px;");
}

void DraggableSquare::mousePressEvent(QMouseEvent *event)
{
    m_grab = event->position().toPoint();
}

void DraggableSquare::mouseMoveEvent(QMouseEvent *event)
{
    if (!(event->buttons() & Qt::LeftButton) || parentWidget() == nullptr) {
        return;
    }
    QPoint target = mapToParent(event->position().toPoint() - m_grab);
    const QSize room = parentWidget()->size() - size();
    target.setX(qBound(0, target.x(), qMax(0, room.width())));
    target.setY(qBound(0, target.y(), qMax(0, room.height())));
    move(target);
}

void DraggableSquare::moveEvent(QMoveEvent *event)
{
    QFrame::moveEvent(event);
    emit moved();
}

TestSection::TestSection(const QString &title, const QString &description, QWidget *parent)
    : QFrame(parent)
{
    setStyleSheet("TestSection { background: #ffffff; border: 1px solid #d8e0ed; border-radius: 8px; }");
    auto *layout = new QVBoxLayout(this);
    auto *titleLabel = new QLabel(title, this);
    QFont bold = titleLabel->font();
    bold.setBold(true);
    titleLabel->setFont(bold);
    titleLabel->setStyleSheet("color: #1f2a44; border: none;");
    auto *descLabel = new QLabel(description, this);
    descLabel->setWordWrap(true);
    descLabel->setStyleSheet("color: #4f5d75; border: none;");
    layout->addWidget(titleLabel);
    layout->addWidget(descLabel);
    m_body = new QVBoxLayout;
    layout->addLayout(m_body);
}

void populateTestList(QListWidget *list)
{
    static const char *const kTitles[] = {"Alpha", "Bravo", "Charlie", "Delta", "Echo",
                                          "Foxtrot", "Golf", "Hotel", "India", "Juliett"};
    static const char *const kOrdinals[] = {"First", "Second", "Third", "Fourth", "Fifth",
                                            "Sixth", "Seventh", "Eighth", "Ninth", "Tenth"};
    list->setSpacing(4);
    for (int i = 0; i < 10; ++i) {
        auto *row = new QFrame;
        row->setObjectName(QString("listDelegate%1").arg(i));
        row->setFixedHeight(56);
        row->setStyleSheet(QString("QFrame#listDelegate%1 { background: #f5f8fd; border: 1px solid #c5d2ea; "
                                   "border-radius: 6px; }").arg(i));
        auto *title = new QLabel(kTitles[i]);
        title->setObjectName(QString("listDelegateTitle%1").arg(i));
        title->setStyleSheet("font-weight: bold; border: none;");
        auto *subtitle = new QLabel(QString("%1 item").arg(kOrdinals[i]));
        subtitle->setObjectName(QString("listDelegateSubtitle%1").arg(i));
        subtitle->setStyleSheet("color: #7b8ba3; border: none;");
        auto *check = new QCheckBox(QObject::tr("Done"));
        check->setObjectName(QString("listDelegateCheck%1").arg(i));
        check->setFixedWidth(90);
        auto *texts = new QVBoxLayout;
        texts->setSpacing(0);
        texts->addWidget(title);
        texts->addWidget(subtitle);
        auto *layout = new QHBoxLayout(row);
        layout->setContentsMargins(8, 8, 8, 8);
        layout->addLayout(texts, 1);
        layout->addWidget(check);

        auto *item = new QListWidgetItem(list);
        item->setSizeHint(QSize(row->sizeHint().width(), row->height()));
        list->setItemWidget(item, row);
    }
}

} // namespace examples
} // namespace testudos
