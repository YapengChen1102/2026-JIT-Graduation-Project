#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include "hx711.h"
#include "camera_view.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Camera slots
    void onStartCameraClicked();
    void onStopCameraClicked();

    // Weight slots
    void onMeasureWeightClicked();
    void updateWeightDisplay();

private:
    Ui::MainWindow *ui;

    // Camera components
    display::CameraView *camera_view_;

    // Weight components
    HX711* weight_sensor_;
    QTimer* weight_timer_;

    // Initialize weight sensor
    void initWeightSensor();
};
#endif // MAINWINDOW_H