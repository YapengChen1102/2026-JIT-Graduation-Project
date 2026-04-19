#include <iostream>
#include <string>
#include <gpiod.h>
#include "gpio_output.h"

GPIO_output::GPIO_output(std::string& chip_path, unsigned int pin) 
  : chip_path_(chip_path)
  , pin_(pin)
  , chip_(nullptr)
  , line_(nullptr)
  {}

void GPIO_output::debug()
{
  std::cout << "chip path: " << chip_path_ << std::endl;
  std::cout << "line offset: " << pin_ << std::endl;
}

GPIO_output::GPIO_output(GPIO_output&& other) noexcept
  : chip_path_(std::move(other.chip_path_))
  , pin_(other.pin_)
  , chip_(other.chip_)
  , line_(other.line_)
  , ready_(other.ready_)
{
  other.chip_ = nullptr;
  other.line_ = nullptr;
  other.ready_ = false;
}

GPIO_output& GPIO_output::operator=(GPIO_output&& other) noexcept
{
  if (this != &other) {
    cleanup();
    chip_path_ = std::move(other.chip_path_);
    pin_ = other.pin_;
    chip_ = other.chip_;
    line_ = other.line_;
    ready_ = other.ready_;

    other.chip_ = nullptr;
    other.line_ = nullptr;
    other.ready_ = false;
  }
  return *this;
}

bool GPIO_output::init() {
  // step 1
  chip_ = gpiod_chip_open(chip_path_.c_str());

  if (!chip_) {
    std::cout << "no chip, path: " << chip_path_ << std::endl;
    return false;
  }
  
  // step 2
  line_ = gpiod_chip_get_line(chip_, pin_);
  if (!line_) {
    std::cout << "no line, num: " << pin_ << std::endl;
    gpiod_chip_close(chip_);
    chip_ = nullptr;
    return false;
  }

  // step 3
  int rel = gpiod_line_request_output(line_, "GPIO port", 0);
  if (rel<0) {
    std::cout << "GPIO requested failure " << std::endl;
    gpiod_chip_close(chip_);
    chip_ = nullptr;
    return false;
  }

  ready_ = true;
  return true;
}

void GPIO_output::set(int value) {
  if (!ready_) {
    std::cout << "GPIO not Initial" << std::endl;
    return;
  }
  gpiod_line_set_value(line_, value);
} 

bool GPIO_output::get_ready() {
  return ready_;
}

void GPIO_output::on() {
  set(1);
}

void GPIO_output::off() {
  set(0);
}


GPIO_output::~GPIO_output() {
  std::cout << "GPIO output close" << std::endl;
  cleanup();
}

void GPIO_output::cleanup() {
  if (line_) {
    gpiod_line_release(line_);
    line_ = nullptr;
  }
  if (chip_) {
    gpiod_chip_close(chip_);
    chip_ = nullptr;
  }
  ready_ = false;
}
