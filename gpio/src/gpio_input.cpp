#include <iostream>
#include <string>
#include <gpiod.h>
#include "gpio_input.h"

GPIO_input::GPIO_input(std::string& chip_path, unsigned int pin)
  : chip_path_(chip_path)
  , pin_(pin)
  , chip_(nullptr)
  , line_(nullptr)
  {}

GPIO_input::~GPIO_input() {
  std::cout << "GPIO input close" << std::endl;
  cleanup();
}

GPIO_input::GPIO_input(GPIO_input&& other) noexcept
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

GPIO_input& GPIO_input::operator=(GPIO_input&& other) noexcept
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

bool GPIO_input::init() {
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
  int rel = gpiod_line_request_input(line_, "GPIO port");
  if (rel<0) {
    std::cout << "GPIO requested failure" << std::endl;
    gpiod_chip_close(chip_);
    chip_ = nullptr;
    return false;
  }

  ready_ = true;
  return ready_;
}

int GPIO_input::get() {
 if (!ready_) {
    std::cout << "GPIO not Initial" << std::endl;
    return -1;
 } 
 return gpiod_line_get_value(line_);
}

bool GPIO_input::get_ready() {
  return ready_;
}

bool GPIO_input::isHigh() {
  return get() == 1;
}

bool GPIO_input::isLow() {
  return get() == 0;
}

void GPIO_input::cleanup() {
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


