#pragma once
#include "hx711_config.hpp"     // 传给 类-HX711 的是一个结构体指针(Pin配置)

#include "gpio_input.h"
#include "gpio_output.h"


class HX711 {
public:
  // 禁止编译器进行隐式类型转换
  explicit HX711(HX711_Config& config);
  ~HX711();

  bool init();
  unsigned long read_RAW();          // 读原始数据
  double get_Weight_Kg();   // 原始数据是无量纲的，成上一个物理转换系数

  void LED_test();          // 测试SCK口是否输出3.3V

private:
  // 保存配置
  HX711_Config config_;
  
  // GPIO 加入私有成员和HX711同生命周期
  // 不用手动释放 *chip_ *line_ 资源
  GPIO_input DT_port;
  GPIO_output SCK_port;
  
  bool ready_;

  unsigned long zero_offset_ = 501623;        // 零点偏移量
  double scale_factor_ = 0.5/(617394.0 - zero_offset_);     // 转换系数

  void cleanup();
};


