#include "intersection_controller.h"
#include "signal_color.h"
#include <chrono>
#include <mutex>
#include <thread>
#include <iostream>



void IntersectionController::logState(const std::string& note) {
  std::cout << "[SIGNAL] N/S: " << toString(northSouthLight)
            << " | E/W: " << toString(eastWestLight);
  if (!note.empty())
    std::cout << " ("<< note << ")";

std::cout <<'\n';
  
}

// Sleeps for `duration` unless interrupted by stop() or emergency toggle
bool