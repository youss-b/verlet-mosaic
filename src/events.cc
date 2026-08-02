#include "events.h"

bool processEvents(sf::Window& window) {
  bool reset = false;
  while (const std::optional event = window.pollEvent()) {
    if (event->is<sf::Event::Closed>()) window.close();
    if (event->is<sf::Event::KeyPressed>()) {
      if (event->getIf<sf::Event::KeyPressed>()->code ==
          sf::Keyboard::Key::Escape) {
        window.close();
      }
      if (event->getIf<sf::Event::KeyPressed>()->code ==
          sf::Keyboard::Key::Space) {
        reset = true;
      }
    }
  }
  return reset;
}
