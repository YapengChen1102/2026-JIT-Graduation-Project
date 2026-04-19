#ifndef YUYV_TO_RGB_HPP
#define YUYV_TO_RGB_HPP

#include <cstdint>
#include <vector>

namespace display {

// YUYV 交错 → RGB24
// YUYV 每 4 字节: Y0 U0 Y1 V0 → 2 个 RGB 像素 (6 字节)
inline std::vector<uint8_t> yuyv_to_rgb(const uint8_t* yuyv, int width, int height) {
    std::vector<uint8_t> rgb(width * height * 3);

    for (int row = 0; row < height; ++row) {
        for (int col = 0; col < width / 2; ++col) {
            int src_idx = row * width * 2 + col * 4;  // 每对像素 4 字节

            int y0 = yuyv[src_idx + 0];
            int u  = yuyv[src_idx + 1];
            int y1 = yuyv[src_idx + 2];
            int v  = yuyv[src_idx + 3];

            // YUV → RGB 标准转换
            int c  = y0 - 16;
            int d  = u  - 128;
            int e  = v  - 128;
            int r0 = std::max(0, std::min(255, (298 * c + 409 * e + 128) >> 8));
            int g0 = std::max(0, std::min(255, (298 * c - 100 * d - 208 * e + 128) >> 8));
            int b0 = std::max(0, std::min(255, (298 * c + 516 * d + 128) >> 8));

            c  = y1 - 16;
            int r1 = std::max(0, std::min(255, (298 * c + 409 * e + 128) >> 8));
            int g1 = std::max(0, std::min(255, (298 * c - 100 * d - 208 * e + 128) >> 8));
            int b1 = std::max(0, std::min(255, (298 * c + 516 * d + 128) >> 8));

            int dst_idx = (row * width + col * 2) * 3;
            rgb[dst_idx + 0] = r0;
            rgb[dst_idx + 1] = g0;
            rgb[dst_idx + 2] = b0;
            rgb[dst_idx + 3] = r1;
            rgb[dst_idx + 4] = g1;
            rgb[dst_idx + 5] = b1;
        }
    }

    return rgb;
}

// 保存为 PPM 文件（P6 格式，可直接用 eog/feh 查看）
inline bool save_ppm(const std::string& filename, const uint8_t* rgb, int width, int height) {
    FILE* fp = fopen(filename.c_str(), "wb");
    if (!fp) return false;

    fprintf(fp, "P6\n%d %d\n255\n", width, height);
    fwrite(rgb, 1, width * height * 3, fp);
    fclose(fp);
    return true;
}

} // namespace display

#endif // YUYV_TO_RGB_HPP
