#include "intersection_controller.h"
#include <iostream>

int main()
{
  IntersectionController intersection;
  std::cout << "Starting Traffic Management System...\n"
            << "Commands: [e] Toggle Emergency All-Red | [q] Quit\n\n";

  intersection.start();

  char command;
  while (std::cin >> command) {
    if (command == 'e' || command == 'E') {
      intersection.toggleEmergency();
    } else if (command == 'q' || command == 'Q') {
      std::cout << "Shutting sown system...\n";
      intersection.stop();
      break;
    }
  }

  return 0;
}