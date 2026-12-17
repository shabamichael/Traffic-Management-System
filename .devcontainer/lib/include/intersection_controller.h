
#include "signal_color.h"
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <string>
#include <thread>

class IntersectionController  {

private:
  SignalColor northSouthLight{SignalColor::GREEN};
  SignalColor eastWestLight{SignalColor::RED};

// Prevent data race when accessing the  running variable through atomic operations
  std::atomic<bool> running{false}; // provides atomic (indivisible and thread-safe) operations.
  std::atomic<bool> emergencyMode{false};
  std::thread workerThread;

  std::mutex mtx;
  std::condition_variable cv;

  // Signal durations
  const std::chrono::seconds greenDuration{5};
  const std::chrono::seconds yellowDuration{2};

  void logState(const std::string &note = "");

  // Sleeps for `duration` unless interrupted by stop() or emergency toggle
  bool waitInterruptible(std::unique_lock<std::mutex> &lock,
                         std::chrono::seconds duration);

  void controlLoop();

public:
  ~IntersectionController();

  void start();

  void stop();

  void toggleEmergency();
};
