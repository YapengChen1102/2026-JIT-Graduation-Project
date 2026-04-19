#ifndef CAMERA_DISPLAY_H
#define CAMERA_DISPLAY_H

#include "camera_config.hpp"
#include <cstdint>
#include <string>
#include <vector>
#include <linux/videodev2.h>

namespace display {
class Camera {
public:
  explicit Camera(const Camera_Config& config);
  ~Camera();

  void start_capture();
  void stop_capture();
  Frame capture_frame();

private:
  void open_device(); 
  void init_device();   
  void init_mmap();     // 申请 buffers_（4个缓冲区做循环）
  void check_capabilities();
  void set_format();
  void xioctl(int request, void* arg, const char* msg);

  Camera_Config config_;
  int fd_{-1};     // 摄像头的设备文件描述符 -1为未打开
  bool capturing_{false};   // 标志位防止重复start/stop
  std::vector<Buffer> buffers_; // 缓存区
  struct v4l2_capability cap_{};
  struct v4l2_format fmt_{};
 
}; // End define Camera Class

// 自定义异常类，用于摄像头出错时抛出
class CameraException : public std::exception {
public:
  // 构造：接收错误信息
  explicit CameraException(const std::string& msg)
  : msg_(msg)
  {}

  // 重写 what()：返回错误描述（C风格字符串）
  const char* what() const noexcept override {
    return msg_.c_str();
  }

private:
  std::string msg_;
};

} // End namespace display
#endif
