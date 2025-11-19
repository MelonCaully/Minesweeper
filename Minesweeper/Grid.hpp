#pragma once
#include <vector>
#include <SDL2/SDL.h>
#include "../Globals.hpp"
#include "Cell.hpp"
#include "../Engine/Random.hpp"

class MinesweeperGrid {
public :
    MinesweeperGrid(int x, int y) {
        using namespace Config;
        Children.reserve(GRID_COLUMNS * GRID_ROWS);
        for (int Col{ 1 }; Col <= GRID_COLUMNS; ++Col) {
            for (int Row{ 1 }; Row <= GRID_ROWS; ++Row) {
                constexpr int Spacing{ CELL_SIZE + PADDING };
                Children.emplace_back(x + (Spacing) * (Col - 1), y + (Spacing) * (Row - 1), CELL_SIZE, CELL_SIZE, Row, Col);
            }
        }
        PlaceBombs();
    }

    void Render(SDL_Surface* Surface) {
        for (auto& Child : Children) {
            Child.Render(Surface);
        }
    }
    void HandleEvent(const SDL_Event& Event) {
        if (Event.type == UserEvents::CELL_CLEARED) {
            HandleCellCleared(Event.user);
        } else if (Event.type == UserEvents::NEW_GAME) {
            for (auto& Child : Children) {
                Child.Reset();
            }
            PlaceBombs();
            }

        for (auto& Child : Children) {
            Child.HandleEvent(Event);
        }
    }

private:
    void PlaceBombs() {
        int BombsToPlace{ Config::BOMB_COUNT };
        CellsToClear = Config::GRID_COLUMNS * Config::GRID_ROWS - Config::BOMB_COUNT;
        while (BombsToPlace > 0) {
            const size_t RandomIndex{ Engine::Random::Int(0, Children.size() - 1) };
            if (Children[RandomIndex].PlaceBomb()) {
                --BombsToPlace;
            }
        }
    }

    void HandleCellCleared(const SDL_UserEvent& Event) {
        auto* Cell{ static_cast<MinesweeperCell*>(Event.data1) };

        if (Cell->GetHasBomb()) {
            SDL_Event Event { UserEvents::GAME_LOST };
            SDL_PushEvent(&Event);
        } else {
            --CellsToClear;
            if (CellsToClear == 0) {
                SDL_Event Event{ UserEvents::GAME_WON };
                SDL_PushEvent(&Event);
            }
        }
    }

    int CellsToClear;
    std::vector<MinesweeperCell> Children;
};