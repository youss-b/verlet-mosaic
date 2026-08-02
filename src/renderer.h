#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <vector>

#include "conf.h"
#include "verlet_object.h"

class Renderer {
 public:
  // Draws to any render target. Capturing points this at an off-screen
  // RenderTexture so the output resolution is independent of the display -- a
  // window gets clamped to the screen, which clips the disc and leaves the
  // remaining rows of the capture texture unwritten.
  explicit Renderer(sf::RenderTarget& target) : window_(target) {
    tf_.translate(static_cast<sf::Vector2f>(window_.getSize()) * 0.5f);

    bounding_area_ = sf::CircleShape(conf::bounding_radius);
    bounding_area_.setFillColor(conf::bounding_color);
    bounding_area_.setPointCount(64);
    bounding_area_.setOrigin({conf::bounding_radius, conf::bounding_radius});

    obj_ = sf::CircleShape(conf::radius);
    obj_.setFillColor(sf::Color::White);
    obj_.setOrigin({conf::radius, conf::radius});
    radius_ = static_cast<int>(conf::radius);
  }

  void ResetWindow() const {
    window_.clear(conf::bg_color);
    window_.draw(bounding_area_, tf_);
  }

  bool SetTexture(const std::string& filename, const sf::Vector2i offset) {
    if (!texture_.loadFromFile(filename)) {
      std::cout << "Couldn't load texture file!\n";
      return false;
    }
    texture_.setSmooth(true);
    obj_.setTexture(&texture_);
    offset_ = offset;
    textured_ = true;
    return true;
  }

  void DrawObjs(const std::vector<VerletObject>& objs,
                const std::vector<sf::Vector2i>& ending_positions) {
    for (size_t i = 0; i < objs.size(); ++i) {
      obj_.setPosition(objs[i].position_current);
      if (textured_) {
        obj_.setTextureRect({{offset_.x + ending_positions[i].x - radius_,
                              offset_.y + ending_positions[i].y - radius_},
                             {radius_ * 2, radius_ * 2}});
      }
      window_.draw(obj_, tf_);
    }
  }

 private:
  sf::RenderTarget& window_;
  sf::Transform tf_;

  sf::CircleShape bounding_area_;

  sf::CircleShape obj_;
  int radius_;

  sf::Texture texture_;
  sf::Vector2i offset_;
  bool textured_ = false;
};
