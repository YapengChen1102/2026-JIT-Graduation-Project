#ifndef CAMERA_CONFIG_HPP
#define CAMERA_CONFIG_HPP

#include <cstdint>
#include <string>
#include <vector>
#include <linux/videodev2.h>  // 添加V4L2头文件以支持像素格式定义

struct Buffer {
  void* start{nullptr};
  size_t length{0};
};

// 摄像头配置文件
struct Camera_Config {
  std::string device_name;
  int width{640};
  int height{480};
  uint32_t pixel_format{V4L2_PIX_FMT_YUYV};  // 默认使用YUYV格式
  uint32_t buffer_count{4};

  // 默认构造函数
  Camera_Config()
    : device_name("/dev/video0")
    , width(640)
    , height(480)
    , pixel_format(V4L2_PIX_FMT_YUYV)
    , buffer_count(4)
  {}

  // 参数化构造函数
  Camera_Config(
      std::string device_name_,
      int width_,
      int height_,
      uint32_t pixel_format_,
      uint32_t buffer_count_
    )
  : device_name(device_name_)
  , width(width_)
  , height(height_)
  , pixel_format(pixel_format_)
  , buffer_count(buffer_count_)
  {}
};

// 图像帧数据
struct Frame {
  std::vector<uint8_t> data;
  size_t size{0};
  int width{0};
  int height{0};
};
#endif
