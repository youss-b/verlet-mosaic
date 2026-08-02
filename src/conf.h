#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>
#include <string>

// Every knob in the project lives here. Nothing else needs editing to change
// what the simulation does.
namespace conf {

// --- Simulation ---
const float radius = 20.0f;
const sf::Vector2f gravity{0, 2800.0f};
const int num_objs = 1030;

// #substeps per frame is how many times we resolve collisions per frame. The
// more, the more precise.
const int substeps = 8;

// Discs spawned per timestep. Drives how long the fill takes, and so the length
// of a capture: num_objs / spawn_per_step frames, plus the settle.
const int spawn_per_step = 2;

const float bounding_radius = 700.0f;

// Fixed timestep. The simulation advances by 1/framerate_limit per frame no
// matter how long the frame actually took, which is what makes a slow run and a
// fast one produce identical results.
const float framerate_limit = 100.0f;

const unsigned random_seed = 7;

const sf::Vector2f initial_velocity{2, -2};

// Spawning. Discs normally appear in the top half of the circle, so the pile
// grows tidily from the bottom up and early arrivals never move again. A
// fraction instead spawn anywhere in the full circle, landing inside the
// settled pile and shoving it around. That probability falls to zero as the
// pile fills -- the last discs all come from above, leaving the picture
// undisturbed while it locks in.
const float deep_spawn_prob = 0.35f;
// Exponent on (1 - fill fraction). Higher = the chaos stops earlier.
const float deep_spawn_falloff = 2.0f;

// --- Display ---
const sf::Color bg_color{100, 100, 100};
// Fill of the circular bounding area, i.e. what shows through the gaps between
// settled discs.
const sf::Color bounding_color{0, 0, 0};

// --- Mosaic ---
// The two passes below are the whole trick; see the README. Out of the box both
// are false, which runs the plain simulation with untextured discs.
//
//   Pass 1: write = true,  read = false  (plain discs, records landing spots)
//   Pass 2: write = false, read = true   (textures each disc from the image)
const bool write_ending_positions = false;
const bool read_ending_positions = false;
// How long the pile must stay full before pass 1 calls it settled and writes
// the CSV, in seconds of simulated time.
const int seconds_to_picture = 4;

// The texture rect spans img_offset +/- bounding_radius, so a 1400x1400 source
// with an offset of {700, 700} maps onto the sim disc 1:1 with no clamping.
const std::string img_filename = "resources/vangogh-1400.jpg";
const sf::Vector2i img_offset{700, 700};

// --- Frame capture ---
// Writes a numbered PNG per frame, for turning a run into a video. Off by
// default: it is slow and fills a directory with hundreds of megabytes.
const bool capture_frames = false;
const std::string capture_dir = "frames";
// Capturing renders off-screen at exactly this size, so the output resolution
// is independent of the display.
const unsigned capture_size = 1440;
// On-screen mirror of the off-screen capture.
const unsigned preview_size = 900;
// Spawn (num_objs / spawn_per_step) plus enough tail for the pile to settle and
// hold on the finished picture. The window closes itself at this count.
const int capture_max_frames = 800;

}  // namespace conf
