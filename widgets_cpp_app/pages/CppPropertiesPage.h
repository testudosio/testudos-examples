#pragma once

#include "PageHelpers.h"

#include "CppExposedObject.h"

namespace testudos {
namespace examples {

class CppPropertiesPage : public PageBase
{
    Q_OBJECT
public:
    explicit CppPropertiesPage(CppExposedObject *cppObject, QWidget *parent = nullptr);

private:
    CppExposedObject *m_cppObject;
};

} // namespace examples
} // namespace testudos
