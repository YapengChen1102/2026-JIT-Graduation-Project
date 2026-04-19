#ifndef CAMERA_VIEW_H
#define CAMERA_VIEW_H

#include <QWidget>
#include <QLabel>
#include <QTimer>
#include <QThread>
#include <QMutex>
#include <QImage>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QString>
#include "camera_display.h"
#include "yuyv_to_rgb.h"

namespace display {

// 摄像头捕获线程类 - 处理摄像头数据采集
class CameraCaptureThread : public QThread
{
    Q_OBJECT

public:
    explicit CameraCaptureThread(QObject *parent = nullptr);
    ~CameraCaptureThread();

    void setCameraConfig(const Camera_Config& config);
    void stopCapture();

signals:
    void frameCaptured(const QImage& image);  // 捕获到图像信号
    void errorOccurred(const QString& error);  // 错误信号

protected:
    void run() override;

private:
    Camera_Config camera_config_;
    bool running_{false};
    QMutex mutex_;
};

// 摄像头视图组件 - 在Qt界面中显示摄像头画面
class CameraView : public QWidget
{
    Q_OBJECT

public:
    explicit CameraView(QWidget *parent = nullptr);
    ~CameraView();

    void startCamera(const std::string& device_name = "/dev/video0",
                     int width = 640, int height = 480);
    void stopCamera();

private slots:
    void onFrameCaptured(const QImage& image);
    void onErrorOccurred(const QString& error);

private:
    QLabel *image_label_;           // 显示图像的标签
    QPushButton *start_button_;     // 开始按钮
    QPushButton *stop_button_;      // 停止按钮
    QVBoxLayout *layout_;           // 布局管理器

    CameraCaptureThread *capture_thread_;  // 摄像头捕获线程
};

} // namespace display

#endif // CAMERA_VIEW_H