#pragma once

#include <SFML/System/Vector2.hpp>

// A single disc. Verlet integration stores no velocity: the last two positions
// are the state.
struct VerletObject {
  float radius;
  sf::Vector2f position_current;
  sf::Vector2f position_old;
  sf::Vector2f acceleration;

  void updatePosition(float dt) {
    const auto velocity = position_current - position_old;
    position_old = position_current;
    position_current = position_current + velocity + acceleration * dt * dt;
    acceleration = {};
  }

  void accelerate(const sf::Vector2f& force) { acceleration += force; }

  // Clamp back inside the circular wall. Only position_current moves, so the
  // implied velocity absorbs the difference and the disc settles against the
  // wall rather than bouncing off it.
  void applyConstraint(float bounding_radius) {
    const float dist = position_current.length();
    if (dist + radius > bounding_radius) {
      const sf::Vector2f n = position_current / dist;
      position_current = n * (bounding_radius - radius);
    }
  }

  // There is no velocity to set directly -- displace the previous position.
  void setVelocity(const sf::Vector2f& velocity, float dt) {
    position_old = position_current - velocity * dt;
  }
};
