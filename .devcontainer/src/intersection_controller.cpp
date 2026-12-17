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
bool IntersectionController::waitInterruptible(
    std::unique_lock<std::mutex> &lock, std::chrono::seconds duration) {
  return !cv.wait_for(lock, duration, [this] {
    return !running.load() || IntersectionController::emergencyMode.load();
  });
}

void IntersectionController::controlLoop() {
  std::unique_lock<std::mutex> lock(mtx);

  while (running.load()) {
    if (emergencyMode.load()) {
      northSouthLight = SignalColor::RED;
      eastWestLight = SignalColor::RED;
      logState("EMERGENCY OVERRIDE - ALL RED");

      cv.wait(lock,
              [this] { return !running.load() || !emergencyMode.load(); });

      if (!running.load())
        break;
      logState("Resuming normal cycle");
    }

    // Phase 1: North/South GREEN, East/West RED
    northSouthLight = SignalColor::GREEN;
    eastWestLight = SignalColor::RED;
    logState();
    if (!waitInterruptible(lock, greenDuration))
      continue;

    // Phase 2: North/South YELLOW, East/West RED
    northSouthLight = SignalColor::YELLOW;
    logState();
    if (!waitInterruptible(lock, yellowDuration))
      continue;

    // Phase 3: North/South RED, East/West GREEN
    northSouthLight = SignalColor::RED;
    eastWestLight = SignalColor::GREEN;
    logState();
    if (!waitInterruptible(lock, greenDuration))
      continue;

    // Phase 4: North/South RED, East/West YELLOW
    eastWestLight = SignalColor::YELLOW;
    logState();
    if (!waitInterruptible(lock, yellowDuration))
      continue;
  }
}

IntersectionController::~IntersectionController() { stop(); }

void IntersectionController::start() {
  if (running.exchange(true))
    return;
  workerThread = std::thread(&IntersectionController::controlLoop, this);
}

void IntersectionController::stop() {
  if (!running.exchange(false))
    return;
  cv.notify_all();
  if (workerThread.joinable()) {
    workerThread.join();
  }
}

void IntersectionController::toggleEmergency() {
  {
    std::lock_guard<std::mutex> lock(mtx);
    emergencyMode = !emergencyMode.load();
  }
  cv.notify_all();
}
