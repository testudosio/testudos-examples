#pragma once

#include "PageHelpers.h"

namespace testudos {
namespace examples {

class ButtonsClicksPage : public PageBase
{
    Q_OBJECT
public:
    explicit ButtonsClicksPage(QWidget *parent = nullptr);

private:
    int m_primary = 0;
    int m_secondary = 0;
    int m_coordinate = 0;
    bool m_primaryGreen = true;
};

} // namespace examples
} // namespace testudos
