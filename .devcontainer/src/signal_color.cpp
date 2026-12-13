#include <string>
#include "signal_color.h"

std::string toString(SignalColor color) {
  switch (color) {
  case SignalColor::RED:
    return "RED";
  case SignalColor::YELLOW:
    return "YELLOW";
  case SignalColor::GREEN:
    return "GREEN";
    }
    return "UNKNOWN";
}