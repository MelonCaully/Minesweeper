#pragma once
#include <SDL2/SDL.h>
#include "../Globals.hpp"
#include "Grid.hpp"
#include "NewGameButton.hpp"
#include "FlagCounter.hpp"

class MinesweeperUI {
public:
  void Render(SDL_Surface* Surface) {
    Grid.Render(Surface);
    Button.Render(Surface);
    Counter.Render(Surface);
  }

  void HandleEvent(const SDL_Event& Event) {
    Grid.HandleEvent(Event);
    Button.HandleEvent(Event);
    Counter.HandleEvent(Event);
  };

private:
  FlagCounter Counter{ 
    Config::WINDOW_WIDTH - Config::PADDING - Config::FLAG_COUNTER_WIDTH,
    Config::GRID_HEIGHT + Config::PADDING * 2,
    Config::FLAG_COUNTER_WIDTH,
    Config::FOOTER_HEIGHT - Config::PADDING
  };
  MinesweeperGrid Grid{ Config::PADDING, Config::PADDING };
  NewGameButton Button{ 
    Config::PADDING,
    Config::GRID_HEIGHT + Config::PADDING * 2,
    Config::WINDOW_WIDTH - Config::PADDING * 3 - Config::FLAG_COUNTER_WIDTH,
    Config::FOOTER_HEIGHT - Config::PADDING
   };
};