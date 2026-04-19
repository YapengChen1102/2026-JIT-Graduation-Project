#include "camera_view.h"
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QApplication>
#include <QPainter>
#include <QPixmap>
#include <QDebug>

namespace display {

// CameraCaptureThread 实现
CameraCaptureThread::CameraCaptureThread(QObject *parent)
    : QThread(parent)
    , running_(false)
{
    // 初始化默认摄像头配置
    camera_config_ = Camera_Config("/dev/video0", 640, 480, V4L2_PIX_FMT_YUYV, 4);
}

CameraCaptureThread::~CameraCaptureThread()
{
    stopCapture();
    wait();  // 等待线程结束
}

void CameraCaptureThread::setCameraConfig(const Camera_Config& config)
{
    QMutexLocker locker(&mutex_);
    camera_config_ = config;
}

void CameraCaptureThread::stopCapture()
{
    QMutexLocker locker(&mutex_);
    running_ = false;
}

void CameraCaptureThread::run()
{
    Camera_Config config;
    {
        QMutexLocker locker(&mutex_);
        config = camera_config_;
        running_ = true;
    }

    try {
        // 创建摄像头实例
        Camera camera(config);

        // 开始捕获
        camera.start_capture();

        while (true) {
            {
                QMutexLocker locker(&mutex_);
                if (!running_) {
                    break;
                }
            }

            // 捕获一帧图像
            Frame frame = camera.capture_frame();

            if (frame.data.empty()) {
                continue;
            }

            // 将YUYV格式转换为RGB格式 - 这个操作比较耗时，放在工作线程中执行
            // 注意: rgb_data 必须在 emit 之后才析构，因为 image 持有其原始数据的指针
            std::vector<uint8_t> rgb_data = yuyv_to_rgb(frame.data.data(),
                                                        frame.width,
                                                        frame.height);

            // 创建QImage对象（不拷贝数据，直接使用 rgb_data 的缓冲区）
            QImage image(rgb_data.data(),
                         frame.width,
                         frame.height,
                         QImage::Format_RGB888);

            // 发送信号更新UI - 通过queued connection自动跨线程传递
            emit frameCaptured(QImage(image));  // 构造时深拷贝数据，之后 rgb_data 才能安全析构

            // 控制帧率 - 简单延迟，可根据实际需求调整
            msleep(33); // 约30fps
        }

        camera.stop_capture();
    } catch (const CameraException& e) {
        emit errorOccurred(QString::fromStdString(std::string("Camera error: ") + e.what()));
    } catch (const std::exception& e) {
        emit errorOccurred(QString::fromStdString(std::string("General error: ") + e.what()));
    }
}


// CameraView 实现
CameraView::CameraView(QWidget *parent)
    : QWidget(parent)
    , image_label_(nullptr)
    , start_button_(nullptr)
    , stop_button_(nullptr)
    , layout_(nullptr)
    , capture_thread_(nullptr)
{
    // 设置界面布局
    layout_ = new QVBoxLayout(this);

    // 创建图像显示标签
    image_label_ = new QLabel(this);
    image_label_->setAlignment(Qt::AlignCenter);
    image_label_->setText("No camera feed");
    image_label_->setMinimumSize(640, 480);     // default: 640x480
    image_label_->setStyleSheet("QLabel { background-color: black; color: white; border: 1px solid gray; }");

    // 创建按钮布局
    QHBoxLayout *button_layout = new QHBoxLayout();
    start_button_ = new QPushButton("Start Camera", this);
    stop_button_ = new QPushButton("Stop Camera", this);
    stop_button_->setEnabled(false);

    button_layout->addWidget(start_button_);
    button_layout->addWidget(stop_button_);
    button_layout->addStretch(); // 添加弹性空间

    // 将组件添加到主布局
    layout_->addWidget(image_label_);
    layout_->addLayout(button_layout);

    // 连接信号槽
    connect(start_button_, &QPushButton::clicked, [this]() {
        startCamera("/dev/video0", 640, 480);
    });

    connect(stop_button_, &QPushButton::clicked, [this]() {
        stopCamera();
    });

    // 初始化摄像头线程
    capture_thread_ = new CameraCaptureThread(this);

    // 使用QueuedConnection确保信号在接收者所在线程中执行，保证线程安全
    connect(capture_thread_, &CameraCaptureThread::frameCaptured,
            this, &CameraView::onFrameCaptured, Qt::QueuedConnection);
    connect(capture_thread_, &CameraCaptureThread::errorOccurred,
            this, &CameraView::onErrorOccurred, Qt::QueuedConnection);
}

CameraView::~CameraView()
{
    stopCamera();
    if (capture_thread_) {
        capture_thread_->deleteLater();
    }
}

void CameraView::startCamera(const std::string& device_name, int width, int height)
{
    // 防止重复启动
    if (capture_thread_->isRunning()) {
        return;
    }

    // 配置摄像头参数
    Camera_Config config(
        device_name,
        width,
        height,
        V4L2_PIX_FMT_YUYV,  // 假设摄像头使用YUYV格式
        4                   // 使用4个缓冲区
    );

    // 设置摄像头配置
    capture_thread_->setCameraConfig(config);

    // 更新按钮状态
    start_button_->setEnabled(false);
    stop_button_->setEnabled(true);

    // 启动捕获线程
    capture_thread_->start();
}

void CameraView::stopCamera()
{
    // 停止捕获线程
    capture_thread_->stopCapture();

    // 等待线程结束（最多等待3秒）
    if (capture_thread_->wait(3000)) {
        qDebug() << "Camera thread stopped successfully";
    } else {
        qDebug() << "Camera thread did not stop in time, terminating...";
        capture_thread_->terminate();
        capture_thread_->wait();
    }

    // 更新按钮状态
    start_button_->setEnabled(true);
    stop_button_->setEnabled(false);

    // 清空图像显示
    image_label_->setText("No camera feed");
    image_label_->setStyleSheet("QLabel { background-color: black; color: white; border: 1px solid gray; }");
}

void CameraView::onFrameCaptured(const QImage& image)
{
    // 此函数在UI线程中执行，可以直接更新UI元素
    QPixmap pixmap = QPixmap::fromImage(image);
    // 按比例缩放图像以适应标签大小，保持宽高比，使用高质量变换
    QSize label_size = image_label_->size();
    QPixmap scaled_pixmap = pixmap.scaled(label_size, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    image_label_->setPixmap(scaled_pixmap);
}

void CameraView::onErrorOccurred(const QString& error)
{
    // 在主线程中显示错误消息
    QMetaObject::invokeMethod(this, [this, error]() {
        QMessageBox::critical(this, "Camera Error", error);
        stopCamera();  // 出错时停止摄像头
    });
}

} // namespace display
