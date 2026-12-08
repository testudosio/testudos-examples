#include "CppPropertiesPage.h"

namespace testudos {
namespace examples {

CppPropertiesPage::CppPropertiesPage(CppExposedObject *cppObject, QWidget *parent)
    : PageBase("pageCppProperties", parent)
    , m_cppObject(cppObject)
{
    auto *s = new TestSection(tr("C++ object properties and methods in one section"),
                              tr("Calls executed from tests: customProperty set, add(2, 3), "
                                 "concat(\"foo\", \"bar\"), and passing an object parameter."));

    auto *custom = makeField("cppExposedObjectCustomPropertyField",
                             tr("cppExposedObject.customProperty result here"), false);
    connect(m_cppObject, &CppExposedObject::customPropertyChanged, this,
            [=]() { custom->setText(m_cppObject->customProperty()); });
    auto *add = makeField("cppExposedObjectAddResultField", tr("add() result appears here"), false);
    auto *concat = makeField("cppExposedObjectConcatResultField", tr("concat(foo, bar) result appears here"), false);

    // cppTargetParamObject is a hidden zero-size widget.
    auto *targetObject = new QWidget;
    targetObject->setObjectName("cppTargetParamObject");
    targetObject->setFixedSize(0, 0);
    targetObject->hide();

    const QString namePrefix = tr("cppExposedObject.lastTargetName: ");
    const QString addrPrefix = tr("cppExposedObject.lastTargetAddress: ");
    auto *nameField = makeField("cppExposedObjectLastTargetNameLabel", {}, false);
    auto *addrField = makeField("cppExposedObjectLastTargetAddressLabel", {}, false);
    nameField->setText(namePrefix);
    addrField->setText(addrPrefix);
    // The prefix alone counts as unset, so color follows the value part only.
    auto setPrefixed = [](QLineEdit *e, const QString &prefix, const QString &value) {
        e->setText(prefix + value);
        e->setStyleSheet(value.isEmpty() ? kUnsetColor : kSetColor);
    };
    connect(m_cppObject, &CppExposedObject::lastTargetNameChanged, this,
            [=]() { setPrefixed(nameField, namePrefix, m_cppObject->lastTargetName()); });
    connect(m_cppObject, &CppExposedObject::lastTargetAddressChanged, this,
            [=]() { setPrefixed(addrField, addrPrefix, m_cppObject->lastTargetAddress()); });

    s->body()->addWidget(makeLabel("cppCustomPropertyHint", tr("Test action: cppExposedObject.customProperty = ...")));
    s->body()->addWidget(custom);
    s->body()->addWidget(makeLabel("cppAddHint", tr("Test action: cppExposedObject.add(2, 3)")));
    s->body()->addWidget(add);
    s->body()->addWidget(makeLabel("cppConcatHint", tr("Test action: cppExposedObject.concat(\"foo\", \"bar\")")));
    s->body()->addWidget(concat);
    s->body()->addWidget(makeLabel("cppTargetHint", tr("Test action: cppExposedObject.setTarget(<Object>)")));
    s->body()->addWidget(targetObject);
    s->body()->addWidget(nameField);
    s->body()->addWidget(addrField);
    content()->addWidget(s);
}

} // namespace examples
} // namespace testudos
