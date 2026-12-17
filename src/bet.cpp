//bet.cpp

#include "bet.h"
#include "gameState.h"

// Räknar om sliderns läge till en insats. All-in blir exakt hela scrip, utan avrundningsfel.
static void ApplyFraction(GameData* data){
    BetSlider* s = &data->betSlider;
    if(s->fraction < 0.0f) s->fraction = 0.0f;
    if(s->fraction > 1.0f) s->fraction = 1.0f;

    if(data->scripAmount <= 0){
        data->scripAmountBetted = 0;
    }
    else if(s->fraction >= 1.0f){
        data->scripAmountBetted = data->scripAmount;
    }
    else{
        data->scripAmountBetted = (int)(s->fraction * data->scripAmount + 0.5f);
    }
}

void InitBetSlider(GameData* data, SDL_FRect rect){
    BetSlider* s = &data->betSlider;
    s->rect     = rect;
    s->dragging = false;
    // Startar där nuvarande insats redan ligger
    s->fraction = (data->scripAmount > 0) ? (float)data->scripAmountBetted / (float)data->scripAmount : 0.0f;
}

void UpdateBetSlider(GameData* data, float mx, float my, bool mouseDown, bool mousePressedNow, bool mouseReleasedNow){
    BetSlider* s = &data->betSlider;

    if(data->timeToGoToTheShop){            // ingen betting i butiken
        s->dragging = false;
        return;
    }

    // Träffytan är lite större än spåret så att det är lätt att ta tag i
    SDL_FRect hit { s->rect.x - 12.0f, s->rect.y - 14.0f, s->rect.w + 24.0f, s->rect.h + 28.0f };
    bool inside = mx >= hit.x && mx <= hit.x + hit.w && my >= hit.y && my <= hit.y + hit.h;

    if(mousePressedNow && inside) s->dragging = true;
    if(!mouseDown || mouseReleasedNow) s->dragging = false;

    if(s->dragging){
        s->fraction = (mx - s->rect.x) / s->rect.w;
    }

    ApplyFraction(data);                     // körs varje bildruta, så insatsen följer scrip när det ändras
}

// bet.cpp  (ersätt DrawBetSlider)
void DrawBetSlider(GameData* data, SDL_Renderer* renderer){
    BetSlider* s = &data->betSlider;

    SDL_FRect outline { s->rect.x - 3.0f, s->rect.y - 3.0f, s->rect.w + 6.0f, s->rect.h + 6.0f };
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);                      // svart kontur
    SDL_RenderFillRect(renderer, &outline);

    SDL_SetRenderDrawColor(renderer, 235, 235, 235, 255);                // ljust spår
    SDL_RenderFillRect(renderer, &s->rect);

    SDL_FRect filled { s->rect.x, s->rect.y, s->rect.w * s->fraction, s->rect.h };
    bool allIn = (s->fraction >= 1.0f);
    if(allIn) SDL_SetRenderDrawColor(renderer, 255, 70, 50, 255);        // röd vid all-in
    else      SDL_SetRenderDrawColor(renderer, 255, 210, 40, 255);       // klargul fyllning
    SDL_RenderFillRect(renderer, &filled);

    SDL_FRect handle { s->rect.x + s->rect.w * s->fraction - 9.0f, s->rect.y - 8.0f, 18.0f, s->rect.h + 16.0f };
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);                      // handtag med kontur
    SDL_RenderFillRect(renderer, &handle);
    SDL_FRect handleInner { handle.x + 2.0f, handle.y + 2.0f, handle.w - 4.0f, handle.h - 4.0f };
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &handleInner);
}