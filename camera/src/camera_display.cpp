#include "camera_display.h"

#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <cstring>
#include <iostream>

namespace display {

Camera::Camera(const Camera_Config& config) : config_(config) {
    open_device();
    init_device();
}

Camera::~Camera() {
    if (capturing_) {
        stop_capture();
    }
    for (auto& buf : buffers_) {
        if (buf.start && buf.start != MAP_FAILED) {
            munmap(buf.start, buf.length);
        }
    }
    if (fd_ >= 0) {
        close(fd_);
    }
}

//  Linux 系统调用，用于与设备驱动对话
void Camera::xioctl(int request, void* arg, const char* msg) {
    int r;
    do {
        r = ioctl(fd_, request, arg);  // 执行系统调用
    } while (r == -1 && errno == EINTR); // 被信号中断则重试
    if (r == -1) {
        throw CameraException(std::string(msg) + " error " + std::to_string(errno)); // 真的失败了抛出异常
    }
}

void Camera::open_device() {
    struct stat st;
    if (stat(config_.device_name.c_str(), &st) == -1) {
        throw CameraException("Cannot identify '" + config_.device_name + "'");
    }
    if (!S_ISCHR(st.st_mode)) {
        throw CameraException(config_.device_name + " is not a device");
    }
    // 获取设备文件描述符
    fd_ = open(config_.device_name.c_str(), O_RDWR | O_CLOEXEC, 0);
    if (fd_ == -1) {
        throw CameraException("Cannot open '" + config_.device_name + "'");
    }
}

// 检查摄像头硬件能力
void Camera::check_capabilities() {
   // 1. 向驱动查询硬件能力，结果存入 cap_ 结构体
    xioctl(VIDIOC_QUERYCAP, &cap_, "VIDIOC_QUERYCAP");
  
    // 2. 检查是否是视频采集设备
    if (!(cap_.capabilities & V4L2_CAP_VIDEO_CAPTURE)) {
        throw CameraException("Not a video capture device");
    }

    // 3. 检查是否支持流式采集（mmap/用户指针方式）
    if (!(cap_.capabilities & V4L2_CAP_STREAMING)) {
        throw CameraException("Does not support streaming");
    }

    // 4. 打印设备名称（cap_.card 是驱动报告的设备名）
    std::cout << "Camera: " << cap_.card << std::endl;
}

void Camera::set_format() {
    struct v4l2_format fmt{};
    fmt.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    fmt.fmt.pix.width = config_.width;
    fmt.fmt.pix.height = config_.height;
    fmt.fmt.pix.pixelformat = config_.pixel_format;
    xioctl(VIDIOC_S_FMT, &fmt, "VIDIOC_S_FMT");

    bool width_mismatch = fmt.fmt.pix.width != static_cast<uint32_t>(config_.width);
    bool height_mismatch = fmt.fmt.pix.height != static_cast<uint32_t>(config_.height);
    bool format_mismatch = fmt.fmt.pix.pixelformat != config_.pixel_format;

    if (format_mismatch) {
        char name[13] = {};
        memcpy(name, &fmt.fmt.pix.pixelformat, 4);
        name[4] = 0;
        throw CameraException(std::string("Pixel format not supported: ")
                            + std::to_string(config_.pixel_format)
                            + " -> " + std::to_string(fmt.fmt.pix.pixelformat)
                            + " (" + name[0] + name[1] + name[2] + name[3] + "). "
                            + "Use YUYV format (e.g., 640x480) for this application.");
    }

    if (width_mismatch || height_mismatch) {
        std::cout << "Resolution adjusted to "
                  << fmt.fmt.pix.width << "x" << fmt.fmt.pix.height << std::endl;
        config_.width = fmt.fmt.pix.width;
        config_.height = fmt.fmt.pix.height;
    }
}

void Camera::init_mmap() {
    struct v4l2_requestbuffers req{};
    req.count = config_.buffer_count;
    req.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    req.memory = V4L2_MEMORY_MMAP;
    xioctl(VIDIOC_REQBUFS, &req, "VIDIOC_REQBUFS");

    buffers_.resize(req.count);
    for (size_t i = 0; i < buffers_.size(); ++i) {
        struct v4l2_buffer buf{};
        buf.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        buf.memory = V4L2_MEMORY_MMAP;
        buf.index = i;
        xioctl(VIDIOC_QUERYBUF, &buf, "VIDIOC_QUERYBUF");

        buffers_[i].length = buf.length;
        buffers_[i].start = mmap(nullptr, buf.length,
                                  PROT_READ | PROT_WRITE,
                                  MAP_SHARED, fd_, buf.m.offset);
        if (buffers_[i].start == MAP_FAILED) {
            throw CameraException("mmap failed");
        }
    }
}

void Camera::init_device() {
    check_capabilities();
    set_format();
    init_mmap();
}

void Camera::start_capture() {
    for (size_t i = 0; i < buffers_.size(); ++i) {
        struct v4l2_buffer buf{};
        buf.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
        buf.memory = V4L2_MEMORY_MMAP;
        buf.index = i;
        xioctl(VIDIOC_QBUF, &buf, "VIDIOC_QBUF");
    }
    enum v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    xioctl(VIDIOC_STREAMON, &type, "VIDIOC_STREAMON");
    capturing_ = true;
}

void Camera::stop_capture() {
    if (!capturing_) return;
    enum v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    xioctl(VIDIOC_STREAMOFF, &type, "VIDIOC_STREAMOFF");
    capturing_ = false;
}

Frame Camera::capture_frame() {
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(fd_, &fds);
    struct timeval tv{5, 0};

    int r = select(fd_ + 1, &fds, nullptr, nullptr, &tv);
    if (r == -1) {
        if (errno == EINTR) return Frame{};
        throw CameraException("select error");
    }
    if (r == 0) {
        throw CameraException("select timeout");
    }

    struct v4l2_buffer buf{};
    buf.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    buf.memory = V4L2_MEMORY_MMAP;
    xioctl(VIDIOC_DQBUF, &buf, "VIDIOC_DQBUF");

    Frame frame;
    frame.size = buf.bytesused;
    frame.width = config_.width;
    frame.height = config_.height;
    frame.data.resize(buf.bytesused);
    memcpy(frame.data.data(), buffers_[buf.index].start, buf.bytesused);

    xioctl(VIDIOC_QBUF, &buf, "VIDIOC_QBUF");
    return frame;
}

} // namespace display
