#pragma once

#include <QMainWindow>

namespace Ui {
class MainWindow;
}

namespace testudos {
namespace examples {

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;
};

} // namespace examples
} // namespace testudos
