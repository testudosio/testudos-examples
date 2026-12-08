#pragma once

#include "PageHelpers.h"

namespace testudos {
namespace examples {

class SignalsPage : public PageBase
{
    Q_OBJECT
public:
    explicit SignalsPage(QWidget *parent = nullptr);

private:
    int m_clicks = 0;
};

} // namespace examples
} // namespace testudos
