#pragma once

// Writes one PNG per frame, for turning a run into a video.
//
// Pulling frames off the render target rather than screen-recording decouples
// the capture from wall-clock time: the O(n^2) collision pass can crawl at a
// few frames per second on a full pile and still yield a smooth video, because
// every frame is written regardless of how long it took to compute.

#include <SFML/Graphics.hpp>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <sstream>

#include "conf.h"

class FrameCapture {
 public:
  FrameCapture() {
    if (!conf::capture_frames) return;
    std::filesystem::create_directories(conf::capture_dir);
  }

  // Reads back the off-screen target directly, so the saved frame is always the
  // full capture_size regardless of the display or window state.
  void Grab(const sf::RenderTexture& target) {
    std::ostringstream name;
    name << conf::capture_dir << "/frame_" << std::setw(5) << std::setfill('0')
         << frame_ << ".png";
    if (!target.getTexture().copyToImage().saveToFile(name.str())) {
      std::cerr << "Failed to write " << name.str() << "\n";
      return;
    }
    if (++frame_ % 100 == 0) {
      std::cout << "\rCaptured " << frame_ << " frames" << std::flush;
    }
  }

  int frames() const { return frame_; }

 private:
  int frame_ = 0;
};
