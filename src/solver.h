#pragma once

#include <cmath>
#include <cstdlib>
#include <numbers>

#include "conf.h"
#include "verlet_object.h"

class Solver {
 public:
  Solver()
      : dt_(1.0f / conf::framerate_limit),
        sub_dt_(dt_ / static_cast<float>(conf::substeps)) {
    Reset();
  }

  void Reset() {
    std::srand(conf::random_seed);
    objs_.clear();
  }

  void addObject() {
    // Roll for the spawn arc before drawing it, so the random sequence is the
    // same length either way. Both passes run this identical code path, which
    // is what keeps the recorded landing spots valid for the textured pass.
    const float fill = static_cast<float>(objs_.size()) / conf::num_objs;
    const bool deep =
        randf() <
        conf::deep_spawn_prob * std::pow(1.0f - fill, conf::deep_spawn_falloff);
    const float arc =
        deep ? 2.0f * std::numbers::pi_v<float> : std::numbers::pi_v<float>;

    float theta = arc * randf();
    float r = std::sqrt(randf());
    auto& new_obj = add({r * std::cos(-theta) * conf::bounding_radius,
                         r * std::sin(-theta) * conf::bounding_radius},
                        conf::radius);
    new_obj.setVelocity(conf::initial_velocity, sub_dt_);
  }

  int numObjs() const { return objs_.size(); }

  void update() {
    for (int i = 0; i < conf::substeps; ++i) {
      for (auto& obj : objs_) {
        obj.accelerate(conf::gravity);
        obj.applyConstraint(conf::bounding_radius);
      }

      solveCollisions();

      for (auto& obj : objs_) {
        obj.updatePosition(sub_dt_);
      }
    }
  }

  void solveCollisions() {
    for (int i = 0; i < objs_.size(); ++i) {
      for (int j = i + 1; j < objs_.size(); ++j) {
        auto& obj_1 = objs_[i];
        auto& obj_2 = objs_[j];
        const auto from = obj_2.position_current - obj_1.position_current;
        const auto overlap = 2 * conf::radius - from.length();
        if (overlap > 0) {
          const auto dir = from.normalized();
          obj_2.position_current += dir * 0.5f * overlap;
          obj_1.position_current -= dir * 0.5f * overlap;
        }
      }
    }
  }

  const std::vector<VerletObject>& getObjects() const { return objs_; }

 private:
  static float randf() {
    return static_cast<float>(std::rand()) /
           (static_cast<float>(RAND_MAX) + 1.0f);
  }

  std::vector<VerletObject> objs_;

  const float dt_;
  const float sub_dt_;

  VerletObject& add(const sf::Vector2f& position, float radius) {
    return objs_.emplace_back(radius, position, position);
  }
};
