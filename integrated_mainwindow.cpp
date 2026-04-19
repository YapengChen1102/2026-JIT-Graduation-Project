#include "integrated_mainwindow.h"
#include "ui_integrated_mainwindow.h"
#include <QDebug>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , camera_view_(nullptr)
    , weight_sensor_(nullptr)
    , weight_timer_(nullptr)
{
    ui->setupUi(this);

    // Initialize camera view
    camera_view_ = new display::CameraView(this);

    // Get the camera widget from UI and add camera view to it
    QWidget *cameraWidget = findChild<QWidget*>("cameraWidget");
    if (cameraWidget) {
        QVBoxLayout *layout = new QVBoxLayout(cameraWidget);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->addWidget(camera_view_);
        cameraWidget->setLayout(layout);
    }

    // Connect camera buttons
    connect(ui->startCameraButton, &QPushButton::clicked, this, &MainWindow::onStartCameraClicked);
    connect(ui->stopCameraButton, &QPushButton::clicked, this, &MainWindow::onStopCameraClicked);

    // Initialize weight sensor
    initWeightSensor();

    // Connect weight button
    connect(ui->weightButton, &QPushButton::clicked, this, &MainWindow::onMeasureWeightClicked);

    // Setup timer for continuous weight measurement
    weight_timer_ = new QTimer(this);
    connect(weight_timer_, &QTimer::timeout, this, &MainWindow::updateWeightDisplay);
}

MainWindow::~MainWindow()
{
    if (weight_timer_) {
        weight_timer_->stop();
    }

    if (weight_sensor_) {
        delete weight_sensor_;
    }

    delete ui;
}

void MainWindow::onStartCameraClicked()
{
    if (camera_view_) {
        camera_view_->startCamera("/dev/video0", 640, 480);
    }
}

void MainWindow::onStopCameraClicked()
{
    if (camera_view_) {
        camera_view_->stopCamera();
    }
}

void MainWindow::onMeasureWeightClicked()
{
    // Toggle continuous weight measurement
    if (weight_timer_->isActive()) {
        weight_timer_->stop();
        ui->weightButton->setText("Measure Weight");
    } else {
        weight_timer_->start(1000); // Update every 1 second
        ui->weightButton->setText("Stop Measurement");
    }
}

void MainWindow::updateWeightDisplay()
{
    if (!weight_sensor_) return;

    double weightKg = weight_sensor_->get_Weight_Kg();
    ui->weightLabel->setText(QString::number(weightKg, 'f', 2) + " Kg");
}

void MainWindow::initWeightSensor()
{
    // Initialize HX711 weight sensor
    HX711_Config config(
        GPIO_Pin_Config("/dev/gpiochip1", 8),   // DT pin
        GPIO_Pin_Config("/dev/gpiochip1", 12)   // SCK pin
    );

    weight_sensor_ = new HX711(config);
    if (!weight_sensor_->init()) {
        qDebug() << "HX711 initialize failed!";
    }
}