#ifndef GPIO_OUTPUT_H
#define GPIO_OUTPUT_H

#include <string>
#include <gpiod.h>

struct gpiod_chip;
struct gpiod_line;

class GPIO_output {
public:
  GPIO_output(std::string& chip_path, unsigned int pin);
  ~GPIO_output();


  GPIO_output(const GPIO_output&) = delete;
  GPIO_output& operator=(const GPIO_output&) = delete;
  GPIO_output(GPIO_output&& other) noexcept;
  GPIO_output& operator=(GPIO_output&& other) noexcept;

  bool init();

  void set(int value);
  bool get_ready();

  void on();
  void off();


  void debug();

private:
  std::string chip_path_;
  unsigned int pin_;
  gpiod_chip *chip_;
  gpiod_line *line_;
  bool ready_ = false;
  void cleanup();
};

#endif
