#include "Pages.h"

#include "PageHelpers.h"
#include "CppExposedObject.h"
#include "ui_PageCppProperties.h"

namespace testudos {
namespace examples {

CppPropertiesPage::CppPropertiesPage(QWidget *parent)
    : QScrollArea(parent)
    , ui(new Ui::PageCppProperties)
{
    ui->setupUi(this);
    wireFieldColors(this);
    // The form's prefix-only text counts as unset, so color follows the value part only.
    m_namePrefix = ui->cppExposedObjectLastTargetNameLabel->text();
    m_addrPrefix = ui->cppExposedObjectLastTargetAddressLabel->text();
}

void CppPropertiesPage::setCppObject(CppExposedObject *cppObject)
{
    m_cppObject = cppObject;
    auto setPrefixed = [](QLineEdit *e, const QString &prefix, const QString &value) {
        e->setText(prefix + value);
        e->setStyleSheet(value.isEmpty() ? kUnsetColor : kSetColor);
    };
    connect(m_cppObject, &CppExposedObject::customPropertyChanged, this,
            [this]() { ui->cppExposedObjectCustomPropertyField->setText(m_cppObject->customProperty()); });
    connect(m_cppObject, &CppExposedObject::lastTargetNameChanged, this, [=]() {
        setPrefixed(ui->cppExposedObjectLastTargetNameLabel, m_namePrefix, m_cppObject->lastTargetName());
    });
    connect(m_cppObject, &CppExposedObject::lastTargetAddressChanged, this, [=]() {
        setPrefixed(ui->cppExposedObjectLastTargetAddressLabel, m_addrPrefix, m_cppObject->lastTargetAddress());
    });
}

CppPropertiesPage::~CppPropertiesPage()
{
    delete ui;
}

} // namespace examples
} // namespace testudos
