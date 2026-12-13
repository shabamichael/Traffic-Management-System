#ifndef SIGNAL_COLOR_H
#define SIGNAL_COLOR_H

#include <string>

enum class SignalColor {
  RED,
  YELLOW,
  GREEN 
};

std::string toString(SignalColor color);

#endif