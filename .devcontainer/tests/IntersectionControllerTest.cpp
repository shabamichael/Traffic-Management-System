#include <gtest/gtest.h>
#include "intersection_controller.h"

TEST(IntersectionControllerTest, StartAndStop) {
  IntersectionController controller;

  EXPECT_NO_FATAL_FAILURE(controller.start());
  EXPECT_NO_FATAL_FAILURE(controller.stop());
}

TEST(IntersectionControllerTest, RepeatedStartIsSafe) {
  IntersectionController controller;

  controller.start();
  EXPECT_NO_FATAL_FAILURE(controller.start());
  EXPECT_NO_FATAL_FAILURE(controller.stop());
}

TEST(IntersectionControllerTest, EmergencyToggleAndStop) {
  IntersectionController controller;

  controller.start();
  EXPECT_NO_FATAL_FAILURE(controller.toggleEmergency());
  EXPECT_NO_FATAL_FAILURE(controller.toggleEmergency());
  EXPECT_NO_FATAL_FAILURE(controller.stop());
}

TEST(IntersectionControllerTest, DestructorStopsController) {
  EXPECT_NO_FATAL_FAILURE({
    IntersectionController controller;
    controller.start();
  });
}
