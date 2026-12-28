//bet.cpp

#include "bet.h"
#include "gameState.h"
#include "spriteLibrary.h"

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

static const float BET_KNOB_SCALE         = 0.2f;    // ca 10 gånger mindre: 106 x 315 blir ca 11 x 32 pixlar
static const float BET_KNOB_BOTTOM_OFFSET = 14.0f;   // flyttar knoppen 20 pixlar nedåt

// Knoppens yta: mitten på sliderns läge, underkanten på spårets underkant.
static SDL_FRect GetBetKnobRect(GameData* data){
    BetSlider* s = &data->betSlider;
    float w = 106.0f, h = 315.0f;
    SDL_Texture* tex = GetSprite(SPRITE_ID::UI_slider, data->spriteBuffer)->texture;
    if(tex) SDL_GetTextureSize(tex, &w, &h);
    w *= BET_KNOB_SCALE;
    h *= BET_KNOB_SCALE;
    float cx = s->rect.x + s->rect.w * s->fraction;
    return SDL_FRect{ cx - w / 2.0f, s->rect.y + s->rect.h - h + BET_KNOB_BOTTOM_OFFSET, w, h };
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
    SDL_FRect knob = GetBetKnobRect(data);
    bool insideTrack = mx >= hit.x && mx <= hit.x + hit.w && my >= hit.y && my <= hit.y + hit.h;
    bool insideKnob  = mx >= knob.x && mx <= knob.x + knob.w && my >= knob.y && my <= knob.y + knob.h;
    bool inside = insideTrack || insideKnob;

    if(mousePressedNow && inside) s->dragging = true;
    if(!mouseDown || mouseReleasedNow) s->dragging = false;

    if(s->dragging){
        s->fraction = (mx - s->rect.x) / s->rect.w;
    }

    ApplyFraction(data);                     // körs varje bildruta, så insatsen följer scrip när det ändras
}

static const bool SHOW_BET_TRACK = false;   // true = rita spåret (kontur, bakgrund, fyllning) igen

void DrawBetSlider(GameData* data, SDL_Renderer* renderer){
    BetSlider* s = &data->betSlider;

    if(SHOW_BET_TRACK){
        SDL_FRect outline { s->rect.x - 3.0f, s->rect.y - 3.0f, s->rect.w + 6.0f, s->rect.h + 6.0f };
        //SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);                      // svart kontur
        SDL_RenderFillRect(renderer, &outline);

        SDL_SetRenderDrawColor(renderer, 235, 235, 235, 255);                // ljust spår
        SDL_RenderFillRect(renderer, &s->rect);

        SDL_FRect filled { s->rect.x, s->rect.y, s->rect.w * s->fraction, s->rect.h };
        bool allIn = (s->fraction >= 1.0f);
        if(allIn) SDL_SetRenderDrawColor(renderer, 255, 70, 50, 255);        // röd vid all-in
        else      SDL_SetRenderDrawColor(renderer, 255, 210, 40, 255);       // klargul fyllning
        SDL_RenderFillRect(renderer, &filled);
    }

    SDL_FRect knob = GetBetKnobRect(data);
    SDL_RenderTexture(renderer, GetSprite(SPRITE_ID::UI_slider, data->spriteBuffer)->texture, nullptr, &knob);
}