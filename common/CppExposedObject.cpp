#include "CppExposedObject.h"

namespace testudos {
namespace examples {

CppExposedObject::CppExposedObject(QObject *parent)
    : QObject(parent)
{}

int CppExposedObject::add(int a, int b)
{
    return a + b;
}

QString CppExposedObject::concat(const QString &a, const QString &b)
{
    return a + b;
}

void CppExposedObject::setTarget(QObject *obj)
{
    QString address;
    QString name;
    if (obj != nullptr) {
        address = "0x" + QString::number(reinterpret_cast<quintptr>(obj), 16);
        name = obj->objectName();
    }
    if (m_lastTargetAddress != address) {
        m_lastTargetAddress = address;
        emit lastTargetAddressChanged();
    }
    if (m_lastTargetName != name) {
        m_lastTargetName = name;
        emit lastTargetNameChanged();
    }
}

QObject *CppExposedObject::something()
{
    return parent();
}

QString CppExposedObject::composeStatus(const QString &prefix, int value) const
{
    return prefix + ":" + QString::number(value);
}

bool CppExposedObject::validateNonEmpty(const QString &value)
{
    const bool isValid = !value.trimmed().isEmpty();
    const QString error = isValid ? QString() : QStringLiteral("value must not be empty");

    if (m_lastValidationError != error) {
        m_lastValidationError = error;
        emit lastValidationErrorChanged();
    }

    return isValid;
}

bool CppExposedObject::triggerCustomSignal(const QString &payload)
{
    if (!validateNonEmpty(payload)) {
        return false;
    }

    m_customSignalCount += 1;
    emit customSignalCountChanged();

    if (m_lastSignalPayload != payload) {
        m_lastSignalPayload = payload;
        emit lastSignalPayloadChanged();
    }

    emit customSignalTriggered(payload);
    return true;
}

void CppExposedObject::resetState()
{
    setCustomProperty(QString());

    if (!m_lastValidationError.isEmpty()) {
        m_lastValidationError.clear();
        emit lastValidationErrorChanged();
    }

    if (!m_lastSignalPayload.isEmpty()) {
        m_lastSignalPayload.clear();
        emit lastSignalPayloadChanged();
    }

    if (m_customSignalCount != 0) {
        m_customSignalCount = 0;
        emit customSignalCountChanged();
    }

    setTarget(nullptr);
}

void CppExposedObject::setCustomProperty(const QString &value)
{
    if (m_customProperty == value) {
        return;
    }

    m_customProperty = value;
    emit customPropertyChanged();
}

} // namespace examples
} // namespace testudos
