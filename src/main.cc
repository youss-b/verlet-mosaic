#include <SFML/Graphics.hpp>
#include <cstdint>
#include <iostream>
#include <optional>

#include "conf.h"
#include "events.h"
#include "file_io.h"
#include "frame_capture.h"
#include "position_tracker.h"
#include "renderer.h"
#include "solver.h"

// The plain pass records where the discs came to rest, once the pile has been
// full and undisturbed for seconds_to_picture. Nothing here tests for actual
// stillness -- it is a timer, and the value is tuned so the pile is at rest
// before it fires.
void MaybeTakeSnapshot(uint32_t time_diff, bool& wrote_texture_coords,
                       PositionTracker& position_tracker,
                       const Solver& solver) {
  if (wrote_texture_coords) return;
  if (solver.numObjs() != conf::num_objs) return;

  const uint32_t needed = conf::seconds_to_picture * conf::framerate_limit;
  if (time_diff < needed) {
    if (time_diff % 50 == 0) {
      std::cout << "\rPile full -- settling " << time_diff << "/" << needed
                << std::flush;
    }
    return;
  }
  std::cout << "\n";

  FileIO::WriteEndingPositions("output/ending_positions.csv",
                               solver.getObjects(),
                               position_tracker.GetMutableEndingPositions());
  wrote_texture_coords = true;
}

int main() {
  sf::ContextSettings settings;
  settings.antiAliasingLevel = 1;

  // Capturing draws into an off-screen target at exactly capture_size, then
  // blits a scaled-down copy to a small window so the run is watchable. A
  // window alone can't be trusted for capture: the OS clamps it to the screen,
  // which clips the disc and leaves part of the frame unwritten.
  std::optional<sf::RenderWindow> window_storage;
  std::optional<sf::RenderTexture> capture_target;
  if (conf::capture_frames) {
    window_storage.emplace(
        sf::VideoMode({conf::preview_size, conf::preview_size}),
        "Verlet (capturing)", sf::Style::Default, sf::State::Windowed,
        settings);
    capture_target.emplace(
        sf::Vector2u{conf::capture_size, conf::capture_size}, settings);
  } else {
    window_storage.emplace(sf::VideoMode::getFullscreenModes().at(0), "Verlet",
                           sf::State::Fullscreen, settings);
  }
  sf::RenderWindow& window = *window_storage;
  window.setFramerateLimit(conf::framerate_limit);
  window.setMouseCursorVisible(false);

  sf::RenderTarget& target =
      conf::capture_frames ? static_cast<sf::RenderTarget&>(*capture_target)
                           : static_cast<sf::RenderTarget&>(window);
  Renderer renderer(target);
  // The textured pass reads the CSV back and gives each disc the crop of the
  // image at its own landing spot.
  if (conf::read_ending_positions) {
    if (!renderer.SetTexture(conf::img_filename, conf::img_offset)) {
      std::cout << "Texture couldn't be loaded!\n";
      return -1;
    }
  }

  FrameCapture capture;

  Solver solver;
  PositionTracker position_tracker;

  bool wrote_texture_coords = !conf::write_ending_positions;

  uint32_t timestep = 0;
  uint32_t last_spawned_timestep = 0;

  while (window.isOpen()) {
    bool reset = processEvents(window);
    if (reset) {
      timestep = 0;
      solver.Reset();
      continue;
    }
    ++timestep;

    for (int i = 0; i < conf::spawn_per_step; ++i) {
      if (solver.numObjs() >= conf::num_objs) break;
      solver.addObject();
      last_spawned_timestep = timestep;
    }

    MaybeTakeSnapshot(timestep - last_spawned_timestep, wrote_texture_coords,
                      position_tracker, solver);
    // The plain pass exists only to record the landing spots, so it is done the
    // moment they are written.
    if (conf::write_ending_positions && wrote_texture_coords) {
      window.close();
      continue;
    }

    solver.update();

    renderer.ResetWindow();
    renderer.DrawObjs(solver.getObjects(),
                      position_tracker.GetEndingPositions());

    if (!conf::capture_frames) {
      window.display();
      continue;
    }

    capture_target->display();
    capture.Grab(*capture_target);

    // Mirror the off-screen frame into the window so the run is watchable.
    const float s = static_cast<float>(conf::preview_size) /
                    static_cast<float>(conf::capture_size);
    sf::Sprite preview(capture_target->getTexture());
    preview.setScale({s, s});
    window.clear();
    window.draw(preview);
    window.display();

    if (capture.frames() >= conf::capture_max_frames) {
      std::cout << "\nCaptured " << capture.frames() << " frames to "
                << conf::capture_dir << "/\n";
      window.close();
    }
  }

  return 0;
}
