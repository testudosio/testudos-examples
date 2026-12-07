#pragma once

#include <QMainWindow>

namespace testudos {
namespace examples {

class CppExposedObject;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
};

} // namespace examples
} // namespace testudos
