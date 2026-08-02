#pragma once

#include <SFML/System/Vector2.hpp>
#include <vector>

#include "conf.h"
#include "file_io.h"

// Holds the landing spot of every disc: loaded from the CSV on the textured
// pass, filled in by the plain pass at the moment it decides the pile is
// settled.
class PositionTracker {
 public:
  PositionTracker() {
    if (conf::read_ending_positions) {
      ending_positions_ =
          FileIO::ReadEndingPositions("output/ending_positions.csv");
    }
    // The plain pass has no CSV to read, and a short or missing one would leave
    // the renderer indexing past the end while sampling texture rects. Always
    // grow to num_objs so every disc has a landing spot to sample.
    if (ending_positions_.size() < static_cast<size_t>(conf::num_objs)) {
      ending_positions_.resize(conf::num_objs);
    }
  }

  const std::vector<sf::Vector2i>& GetEndingPositions() const {
    return ending_positions_;
  }

  std::vector<sf::Vector2i>& GetMutableEndingPositions() {
    return ending_positions_;
  }

 private:
  std::vector<sf::Vector2i> ending_positions_;
};
