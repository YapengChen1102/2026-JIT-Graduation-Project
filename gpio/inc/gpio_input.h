#ifndef GPIO_INPUT_H
#define GPIO_INPUT_H

#include <string>
#include <gpiod.h>

struct gpiod_chip;
struct gpiod_line;

class GPIO_input {
public:
  GPIO_input(std::string& chip_path, unsigned int pin);
  ~GPIO_input();

  GPIO_input(const GPIO_input&) = delete;
  GPIO_input& operator=(const GPIO_input&) = delete;
  GPIO_input(GPIO_input&& other) noexcept;
  GPIO_input& operator=(GPIO_input&& other) noexcept;

  bool init();
  bool get_ready();
  int get();
  bool isHigh();
  bool isLow();


private:
  std::string chip_path_;
  unsigned int pin_;
  gpiod_chip *chip_;
  gpiod_line *line_;
  bool ready_ = false;
  void cleanup();
};
#endif
