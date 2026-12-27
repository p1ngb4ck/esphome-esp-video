#include "camera.h"

namespace esphome::camera {

// NOLINTNEXTLINE(cppcoreguidelines-avoid-non-const-global-variables)
Camera *Camera::global_camera = nullptr;
Camera *Camera::second_camera = nullptr;

Camera::Camera(bool second) {
  Camera **slot = second ? &second_camera : &global_camera;
  if (*slot != nullptr) {
    this->status_set_error(LOG_STR("Multiple cameras are configured, but only one is supported."));
    this->mark_failed();
    return;
  }

  *slot = this;
}

Camera *Camera::instance() { return global_camera != nullptr ? global_camera : second_camera; }

Camera *Camera::pick(bool second) { return second && second_camera != nullptr ? second_camera : instance(); }

bool Camera::present(const Camera *camera) {
  return camera != nullptr && (camera == global_camera || camera == second_camera);
}

void Camera::listen(CameraListener *listener) {
  for (Camera *camera : {global_camera, second_camera}) {
    if (camera != nullptr)
      camera->add_listener(listener);
  }
}

}  // namespace esphome::camera
