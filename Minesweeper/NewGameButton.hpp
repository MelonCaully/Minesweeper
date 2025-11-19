#pragma once
#include "../Engine/Button.hpp"
#include "../Engine/Text.hpp"

class NewGameButton : public Engine::Button {
public:
    NewGameButton(int x, int y, int w, int h) : Button{ x , y, w, h }, Text{ x, y, w, h, "NEW GAME", {}, 20 } {}

    void Render(SDL_Surface* Surface) override {
        Button::Render(Surface);
        Text.Render(Surface);
    }

    void HandleLeftClick() override {
        SDL_Event Event{ UserEvents::NEW_GAME };
        SDL_PushEvent(&Event);
    }

private:
    Engine::Text Text;
};