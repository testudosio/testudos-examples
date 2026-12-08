#pragma once

#include "PageHelpers.h"

namespace testudos {
namespace examples {

class MouseAndDragPage : public PageBase
{
    Q_OBJECT
public:
    explicit MouseAndDragPage(QWidget *parent = nullptr);

private:
    int m_doubleClicks = 0;
    int m_hovers = 0;
};

} // namespace examples
} // namespace testudos
