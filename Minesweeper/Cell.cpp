#include <iostream>
#include <SDL2/SDL.h>
#include "Cell.hpp"
#include "../Globals.hpp"

MinesweeperCell::MinesweeperCell(int x, int y, int w, int h, int Row, int Col) 
                : Button{ x, y, w, h }, Row{ Row }, Col{ Col }, BombImage{ x, y, w, h, Config::BOMB_IMAGE }, 
                Text{ x, y, w, h, std::to_string(AdjacentBombs), Config::TEXT_COLORS[AdjacentBombs] },
                FlagImage{ x, y, w, h, Config::FLAG_IMAGE} {};

void MinesweeperCell::HandleEvent(const SDL_Event& Event) {
    if (Event.type == UserEvents::CELL_CLEARED) {
        HandleCellCleared(Event.user);
    } else if (Event.type == UserEvents::BOMB_PLACED) {
        HandleBombPlaced(Event.user);
    } else if (Event.type == UserEvents::GAME_WON) {
        if (hasBomb) {
            SetColor(Config::BUTTON_SUCCESS_COLOR);
            hasFlag = true;
        }
        SetIsDisabled(true);
    } else if (Event.type == UserEvents::GAME_LOST) {
        if (hasBomb) {
            isCleared = true;
            SetColor(Config::BUTTON_FAILURE_COLOR);
        }
        SetIsDisabled(true);
    }
    Button::HandleEvent(Event); 
}

void MinesweeperCell::Render(SDL_Surface* Surface) { 
    Button::Render(Surface); 
    if (hasFlag) {
        FlagImage.Render(Surface);
    } else if (isCleared && hasBomb) {
        BombImage.Render(Surface);
    } else if (isCleared && AdjacentBombs > 0) {
        Text.Render(Surface);
    }
#ifdef SHOW_DEBUG_HELPERS
    else if (hasBomb) {
        BombImage.Render(Surface);
    }
#endif
}

void MinesweeperCell::HandleLeftClick() {
    if (!hasFlag) { ClearCell(); }
}

void MinesweeperCell::HandleRightClick() {
    if (hasFlag) {
        ReportEvent(UserEvents::FLAG_CLEARED);
        hasFlag = false;
    } else {
        ReportEvent(UserEvents::FLAG_PLACED);
        hasFlag = true;
    }
}

void MinesweeperCell::ReportEvent(uint32_t EventType) {
    SDL_Event event{ EventType };
    event.user.data1 = this;
    SDL_PushEvent(&event);
}

void MinesweeperCell::ClearCell() {
    if (isCleared) return;
    isCleared = true;
    SetIsDisabled(true);
    SetColor(Config::BUTTON_CLEAR_COLOR);
    ReportEvent(UserEvents::CELL_CLEARED);
}

void MinesweeperCell::HandleCellCleared(const SDL_UserEvent& Event) {
    MinesweeperCell* Cell{ static_cast<MinesweeperCell*>(Event.data1) };
    if (Cell->hasBomb) { return; }
    if (IsAdjacent(Cell) && Cell->AdjacentBombs == 0) {
        ClearCell();
    }
}

void MinesweeperCell::HandleBombPlaced(const SDL_UserEvent& Event) {
    MinesweeperCell* Cell{ static_cast<MinesweeperCell*>(Event.data1) };
    if (IsAdjacent(Cell)) { 
        ++AdjacentBombs;
        Text.SetText(std::to_string(AdjacentBombs), Config::TEXT_COLORS[AdjacentBombs]); 
    }
}

void MinesweeperCell::Reset() {
    isCleared = false;
    hasBomb = false;
    hasFlag = false;
    AdjacentBombs = 0;
    SetIsDisabled(false);
    SetColor(Config::BUTTON_COLOR);
}

bool MinesweeperCell::PlaceBomb() {
    if (hasBomb) return false;
    hasBomb = true;
    ReportEvent(UserEvents::BOMB_PLACED);
    return true;
}

bool MinesweeperCell::IsAdjacent(MinesweeperCell* Other) const {
    return !(Other == this)
        && std::abs(Other->GetRow() - Row) <= 1
        && std::abs(Other->GetCol() - Col) <= 1;
}