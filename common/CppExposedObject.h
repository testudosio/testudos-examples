#pragma once

#include <QObject>
#include <QString>

namespace testudos {
namespace examples {

/**
 * @brief Example C++ object exposed to QML with invokable methods for
 *        testing method invocation with parameters and custom object references.
 */
class CppExposedObject : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString customProperty READ customProperty WRITE setCustomProperty NOTIFY customPropertyChanged)
    Q_PROPERTY(QString lastValidationError READ lastValidationError NOTIFY lastValidationErrorChanged)
    Q_PROPERTY(QString lastSignalPayload READ lastSignalPayload NOTIFY lastSignalPayloadChanged)
    Q_PROPERTY(int customSignalCount READ customSignalCount NOTIFY customSignalCountChanged)
    Q_PROPERTY(QString lastTargetAddress READ lastTargetAddress NOTIFY lastTargetAddressChanged)
    Q_PROPERTY(QString lastTargetName READ lastTargetName NOTIFY lastTargetNameChanged)

public:
    explicit CppExposedObject(QObject *parent = nullptr);

    /**
     * @brief Adds two values and returns their sum.
     */
    Q_INVOKABLE int add(int a, int b);

    /**
     * @brief Concatenates two strings and returns the combined value.
     */
    Q_INVOKABLE QString concat(const QString &a, const QString &b);

    /**
     * @brief Stores information about the provided QObject target.
     */
    Q_INVOKABLE void setTarget(QObject *obj);

    /**
     * @brief Returns this object's QObject parent.
     */
    Q_INVOKABLE QObject *something();

    /**
     * @brief Builds a status string used in method invocation tests.
     */
    Q_INVOKABLE QString composeStatus(const QString &prefix, int value) const;

    /**
     * @brief Validates that input is not empty.
     * @return true when valid, otherwise false and updates lastValidationError.
     */
    Q_INVOKABLE bool validateNonEmpty(const QString &value);

    /**
     * @brief Emits a custom signal payload and updates emission counters.
     * @return true when the payload is valid.
     */
    Q_INVOKABLE bool triggerCustomSignal(const QString &payload);

    /**
     * @brief Resets object state used by test scenarios.
     */
    Q_INVOKABLE void resetState();

    QString customProperty() const { return m_customProperty; }
    void setCustomProperty(const QString &value);

    QString lastValidationError() const { return m_lastValidationError; }

    QString lastSignalPayload() const { return m_lastSignalPayload; }

    int customSignalCount() const { return m_customSignalCount; }

    QString lastTargetAddress() const { return m_lastTargetAddress; }

    QString lastTargetName() const { return m_lastTargetName; }

signals:
    void customPropertyChanged();
    void lastValidationErrorChanged();
    void lastSignalPayloadChanged();
    void customSignalCountChanged();
    void lastTargetAddressChanged();
    void lastTargetNameChanged();
    void customSignalTriggered(const QString &payload);

private:
    QString m_customProperty;
    QString m_lastValidationError;
    QString m_lastSignalPayload;
    int m_customSignalCount = 0;
    QString m_lastTargetAddress;
    QString m_lastTargetName;
};

} // namespace examples
} // namespace testudos
