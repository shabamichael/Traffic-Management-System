# Traffic-Management-System
Here is a complete, modern C++ implementation of a Traffic Management System using std::chrono for signal timing and std::thread with std::mutex and std::condition_variable to run the traffic controller concurrently alongside user controls or traffic sensors.


System Architecture

• Signal State Machine: Uses a strongly typed enum class (RED, YELLOW, GREEN) to prevent invalid states.

• Background Controller Thread: Runs the intersection timing loop independently using std::chrono::seconds and std::condition_variable::wait_for (which allows immediate shutdown or emergency overrides without waiting for a full sleep cycle to finish).

• Thread-Safe Logging & State: Uses std::mutex and std::atomic to ensure safe communication between the main thread and the signal worker thread.