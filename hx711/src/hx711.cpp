#include <string>
#include <iostream>
#include <unistd.h>
#include "hx711.h"
#include "gpio_input.h"
#include "gpio_output.h"

// ================= costructor & destructor ========================
HX711::HX711(HX711_Config& config)
  : config_(config)
  , DT_port(config_.DT.chip_path, config_.DT.pin)
  , SCK_port(config_.SCK.chip_path, config.SCK.pin)
{
  ready_ = false;  
}

HX711::~HX711()
{
  cleanup();
}
// ======================     END      ===============================

bool HX711::init()
{
  if ( !DT_port.init() || !SCK_port.init() ) {
    return false;
  }
  std::cout << "HX711 initialize PASS" << std::endl;
  ready_ = true;
  return ready_;
}

unsigned long HX711::read_RAW() {
  if ( !ready_ ) { return 0; }
  int i;
  unsigned long RAW=0;    // Analog-Digit Data
  
  // now is conversion cycle 
  SCK_port.off();

  const int TIMEOUT_MS = 125; // HX711 最大转换时间约100ms，留 25% 余量
  int elapsed_us = 0;
  while (DT_port.isHigh()) {
    usleep(1000);     // 每次休眠 1ms，释放 CPU 给系统调度 
    elapsed_us += 1000;
    if (elapsed_us >= TIMEOUT_MS *1000) {
      std::cout << "Timeout" << std::endl;
      return 0;
    }
  }

  for (i=0; i<24; i++) {
    SCK_port.on();
    RAW = RAW << 1;
    SCK_port.off();
    // std::cout << DT_port.get() << std::endl;
    if ( DT_port.isHigh() ) { 
      RAW++;
    }
  }

  // The 25-th pulse: set Channel A gain.
  SCK_port.on();
  SCK_port.off();
  
  std::cout << "RAW: " << RAW << std::endl;

  return RAW;
}

double HX711::get_Weight_Kg() {
  unsigned long RAW = read_RAW();
  if ( RAW < zero_offset_ ) { RAW = zero_offset_; }
  double net = RAW - zero_offset_;
  double weight_kg = net * scale_factor_;
  std::cout << "Weight(kg): " << weight_kg << std::endl; 
  return weight_kg;
}

void HX711::LED_test() {
  if ( ready_ ) {
    SCK_port.on();
    std::cout << "SCK Open" << std::endl;
    sleep(5);
  }
}

void HX711::cleanup() {
  ready_ = false;
}
