#pragma once

#include <string>

/* Intro: HX711的Pin配置，主要就是配置DT和SCK
 * 
 * 初始化:
 * HX711_Config config(
 *  GPIO_Pin_Config("/dev/gpiochip1", 12),
 *  GPIO_Pin_Config("/dev/gpiochip1", 8 )
 * );
 *
 * 访问：
 * DT_chip = config.DT.chip_path;   // DT的gpiochip
 * DT_pin  = config.DT.pin;         // DT的pin offset
 */

struct GPIO_Pin_Config{
  std::string chip_path;
  unsigned int pin;
  GPIO_Pin_Config(const std::string& chip_path_, unsigned int pin_)
  : chip_path(chip_path_)
  , pin(pin_)
  {}
};

struct HX711_Config{
  GPIO_Pin_Config DT;
  GPIO_Pin_Config SCK;
  HX711_Config(const GPIO_Pin_Config& dt, const GPIO_Pin_Config& sck)
  : DT(dt)
  , SCK(sck)
  {}
};
