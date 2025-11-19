#pragma once
#include <SDL2/SDL.h>
#include "../Engine/Button.hpp"
#include "../Engine/Image.hpp"
#include "../Engine/Text.hpp"

class MinesweeperCell : public Engine::Button {
public:
    MinesweeperCell(int x, int y, int w, int h, int Row, int Col);

    void HandleEvent(const SDL_Event& Event) override;
    void Render(SDL_Surface* Surface) override;
    void Reset();
    bool PlaceBomb();


    [[nodiscard]]
    int GetRow() const { return Row; }
    [[nodiscard]]
    int GetCol() const { return Col; }
    [[nodiscard]]
    bool GetHasBomb() const { return hasBomb; }

protected:
    void HandleLeftClick() override;
    void HandleRightClick() override;

private:
    int Row;
    int Col;
    int AdjacentBombs{ 0 };
    bool isCleared{ false };
    bool hasBomb{ false };
    bool hasFlag{ false };
    Engine::Image BombImage;
    Engine::Image FlagImage;
    Engine::Text Text;
    void ReportEvent(uint32_t EventType);
    void ClearCell();
    void HandleBombPlaced(const SDL_UserEvent& Event);
    void HandleCellCleared(const SDL_UserEvent& Event);
    bool IsAdjacent(MinesweeperCell* Other) const;
};