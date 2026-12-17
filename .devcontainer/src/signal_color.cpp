#include <string>
#include "signal_color.h"

std::string toString(SignalColor color) {
  switch (color) {
  case SignalColor::RED:
    return "\033[31mRED\033[0m";
  case SignalColor::YELLOW:
    return "\033[33mYELLOW\033[0m";
  case SignalColor::GREEN:
    return "\033[92mGREEN\033[0m";
    }
    return "UNKNOWN";
}