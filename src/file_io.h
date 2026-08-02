#pragma once

#include <cmath>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "verlet_object.h"

// Reads and writes the landing-spot CSV that links the two passes: one
// "x,y" line per disc, in spawn order, in simulation coordinates (the origin is
// the centre of the circle).
namespace FileIO {

std::vector<sf::Vector2i> ReadEndingPositions(const std::string& filename) {
  std::vector<sf::Vector2i> positions;
  std::ifstream positions_file(filename);
  if (!positions_file) {
    std::cerr << "Could not read positions file!\n";
    return positions;
  }

  std::string buffer;
  while (std::getline(positions_file, buffer)) {
    const size_t comma = buffer.find(',');
    if (comma >= buffer.length()) continue;
    sf::Vector2i pos;
    pos.x = static_cast<int>(std::round(std::stof(buffer.substr(0, comma))));
    pos.y = static_cast<int>(std::round(std::stof(buffer.substr(comma + 1))));
    positions.push_back(pos);
  }
  return positions;
}

void WriteEndingPositions(const std::string& filename,
                          const std::vector<VerletObject>& objs,
                          std::vector<sf::Vector2i>& ending_positions) {
  std::ofstream positions_file(filename);
  if (!positions_file) {
    std::cerr << "Could not write to CSV file!\n";
    return;
  }
  for (size_t i = 0; i < objs.size(); ++i) {
    const auto& pos = objs[i].position_current;
    positions_file << pos.x << "," << pos.y << "\n";
    const sf::Vector2i pos_int{static_cast<int>(pos.x),
                               static_cast<int>(pos.y)};
    if (i < ending_positions.size()) {
      ending_positions[i] = pos_int;
    } else {
      ending_positions.push_back(pos_int);
    }
  }
  std::cout << "Wrote " << objs.size() << " ending positions to " << filename
            << "\n";
}

}  // namespace FileIO
