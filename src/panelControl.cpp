//panelControl.cpp

#include "button.h"
#include "fontLibrary.h"
#include "gameState.h"
#include "panelControl.h"
#include "panel.h"
#include "spriteLibrary.h"
#include "SDL3/SDL_mouse.h"
#include "SDL3/SDL_render.h"
#include <iostream>

static void SetDigits5(ValueBox* d1, ValueBox* d2, ValueBox* d3, ValueBox* d4, ValueBox* d5, int number){
	if(number < 0) number = 0;			//Inga negativa tal
	if(number > 99999) number = 99999;
	d1->value = (number / 10000) % 10;
	d2->value = (number / 1000) % 10;
	d3->value = (number / 100) % 10;
	d4->value = (number / 10) % 10;
	d5->value = (number / 1) % 10;
}

void UpdatePanelButtons(GameData *data, float mx, float my, bool mouseDown, bool mousePressedNow, bool mouseReleasedNow){
	if(data->mainPanel == nullptr) return;
	if(data->timeToGoToTheShop) return;   // inga klick medan butiken är öppen

  MainPanel* m = data->mainPanel;
  Drawer* d = &m->drawer;
  TokenBox* t = &m->tokenBox;

  Button* panelButtons[] = {
      &t->place_bet,
      &d->item_1,
      &d->item_2,
      &d->item_3,
      &d->item_4,
      &d->item_5,
      &d->item_6,
      &m->drawer_button
  };

  for(Button* btn : panelButtons) {
      UpdateButton(btn, data, mx, my, mouseDown,
                    mousePressedNow, mouseReleasedNow);
  }
}



// Fyller trinketBox med ikoner för de perks spelaren har. Bara fyra platser finns.
static void UpdateTrinketBox(GameData* data){
  struct PerkIcon{ bool active; SPRITE_ID sprite; };
  PerkIcon perks[] = {
    { data->perkLucky7ActiveForPlayer,      SPRITE_ID::Perk_Lucky7      },
    { data->perkLadyBugActiveForPlayer,     SPRITE_ID::Perk_LadyBug     },
    { data->perkHorseShoeActiveForPlayer,   SPRITE_ID::Perk_HorseShoe   },
    { data->perkTheCrownActiveForPlayer,    SPRITE_ID::Perk_Crown       },
    { data->perkCrystalBallActiveForPlayer, SPRITE_ID::Perk_CrystalBall },
    { data->perkLuckyCoinActiveForPlayer,   SPRITE_ID::Perk_LuckyCoin   },
    { data->perkLuckyStarActiveForPlayer,   SPRITE_ID::Perk_LuckyStar   },
    { data->perkRabbitsFootActiveForPlayer, SPRITE_ID::Perk_RabbitsFoot },
    { data->testPerk9ActiveForPlayer,       SPRITE_ID::TestPerk9        },
    { data->testPerk10ActiveForPlayer,      SPRITE_ID::TestPerk10       },
    { data->testPerk11ActiveForPlayer,      SPRITE_ID::TestPerk11       },
    { data->testPerk12ActiveForPlayer,      SPRITE_ID::TestPerk12       },
  };

  TrinketBox* tb = &data->mainPanel->trinketBox;
  Sprite** slots[4] = { &tb->trinket_1, &tb->trinket_2, &tb->trinket_3, &tb->trinket_4 };

  int slot = 0;
  int perkCount = sizeof(perks) / sizeof(perks[0]);
  for(int i = 0; i < perkCount && slot < 4; i++){
    if(perks[i].active){
      *slots[slot] = GetSprite(perks[i].sprite, data->spriteBuffer);
      slot++;
    }
  }
  //for(; slot < 4; slot++){
   // *slots[slot] = nullptr;      // tom plats
  //}
}

void UpdatePanelValues(GameData *data){
	if(data->mainPanel == nullptr) return;

	TokenBox* t = &data->mainPanel->tokenBox;
	Counter*  c = &data->mainPanel->counter;

	t->tokens_total.value = data->scripAmount;          // spelarens scrip
	t->bet_value.value    = data->scripAmountBetted;    // insatsen från slidern

	ValueBox* counterBoxes[] = { &c->counter_int_1, &c->counter_int_2, &c->counter_int_3, &c->counter_int_4, &c->counter_int_5 };
	SetValueBoxDigits(data->quotaOfTokensRequiredToWin, counterBoxes, 5);   // räknaren visar kvoten

	UpdateTrinketBox(data);
}



// Rubrik och förklaring per perk, i SAMMA ordning som tabellen i UpdateTrinketBox.
struct PerkInfo { const char* name; const char* text; };
static const PerkInfo PERK_INFO[12] = {
    {"The Crown",    "Bonus tokens if you win a trick with one or more face cards on the table."},
    {"Crystal Ball", "Earn bonus tokens when face-up cards form a sequence."},
    {"Horse Shoe",   "You get more tokens if you win a trick with black cards."},
    {"Lady Bug",     "You get more tokens if you win a trick with red cards."},
    {"Lucky 7",      "Bonus tokens if you win a trick with one or more 7’s on the table."},
    {"Lucky Coin",   "Your cards value are worth +2 more"},
    {"Lucky Star",   "25 % chance to double the rewards you get"},
    {"Rabbit's Foot","Your cards value are worth +1 more."},
    {"Test perk 9",  "TODO"},
    {"Test perk 10", "TODO"},
    {"Test perk 11", "TODO"},
    {"Test perk 12", "TODO"}
};

// Returnerar perkens index (0-11) i trinketruta 0-3, eller -1 om rutan är tom.
static int PerkInSlot(GameData* data, int slot){
    bool flags[12] = {
        data->perkTheCrownActiveForPlayer,
        data->perkCrystalBallActiveForPlayer,
        data->perkHorseShoeActiveForPlayer,
        data->perkLadyBugActiveForPlayer,
        data->perkLucky7ActiveForPlayer,
        data->perkLuckyCoinActiveForPlayer,
        data->perkLuckyStarActiveForPlayer,
        data->perkRabbitsFootActiveForPlayer,
        data->testPerk9ActiveForPlayer,
        data->testPerk10ActiveForPlayer,
        data->testPerk11ActiveForPlayer,
        data->testPerk12ActiveForPlayer
    };
    int shown = 0;
    for(int i = 0; i < (int)(sizeof(flags) / sizeof(flags[0])); ++i){
        if(!flags[i]) continue;
        if(shown == slot) return i;
        shown++;
    }
    return -1;
}



static const float TOOLTIP_TITLE_SCALE = 0.65f;     // rubrikens storlek, atlasen är 48 pt
static const float TOOLTIP_TEXT_SCALE  = 0.52f;     // Text storlek
static const float TOOLTIP_WIDTH       = 500.0f;
static const float TOOLTIP_PAD         = 12.0f;

static float GlyphWidth(FontAtlas* f, char c, float scale){
    unsigned char u = (unsigned char)c;
    if(u >= FontAtlas::GLYPH_COUNT) return 0.0f;
    float w = f->glyphs[u].atlasPosition.w;
    if(w <= 0.0f) w = f->glyphs['H'].atlasPosition.w * 0.4f;    // mellanslag kan sakna glyf
    return w * scale;
}

static float WordWidth(FontAtlas* f, const char* s, int len, float scale){
    float w = 0.0f;
    for(int i = 0; i < len; ++i) w += GlyphWidth(f, s[i], scale);
    return w;
}

// Ritar (eller bara mäter, draw = false) text med radbrytning. Returnerar textens höjd.
static float DrawWrapped(FontAtlas* f, SDL_Renderer* renderer, const char* text, float x, float y, float maxW, float scale, bool draw){
    float lineH = f->glyphs['H'].atlasPosition.h * scale;
    float cx = x, cy = y;
    const char* p = text;
    while(*p){
        const char* e = p;
        while(*e && *e != ' ') ++e;                              // ett ord
        int len = (int)(e - p);
        float ww = WordWidth(f, p, len, scale);
        if(cx > x && cx + ww > x + maxW){ cx = x; cy += lineH; } // radbryt
        if(draw){
            float gx = cx;
            for(int i = 0; i < len; ++i){
                unsigned char u = (unsigned char)p[i];
                if(u >= FontAtlas::GLYPH_COUNT) continue;
                const Glyph& g = f->glyphs[u];
                SDL_FRect dst { gx, cy, g.atlasPosition.w * scale, g.atlasPosition.h * scale };
                SDL_RenderTexture(renderer, f->atlasTexture, &g.atlasPosition, &dst);
                gx += GlyphWidth(f, p[i], scale);
            }
        }
        cx += ww;
        if(*e == ' '){ cx += GlyphWidth(f, ' ', scale); ++e; }
        p = e;
    }
    return (cy - y) + lineH;
}

void DrawTrinketTooltip(GameData* data, SDL_Renderer* renderer){
    if(data->mainPanel == nullptr || data->timeToGoToTheShop) return;

    float mx, my;
    SDL_GetMouseState(&mx, &my);

    TrinketBox* tb = &data->mainPanel->trinketBox;
    SDL_FRect rects[4] = { tb->trinket_1_rect, tb->trinket_2_rect, tb->trinket_3_rect, tb->trinket_4_rect };

    for(int slot = 0; slot < 4; ++slot){
        SDL_FRect r = rects[slot];
        if(mx < r.x || mx > r.x + r.w || my < r.y || my > r.y + r.h) continue;

        int perk = PerkInSlot(data, slot);
        if(perk < 0) return;                                    // tom ruta, ingen tooltip

        FontAtlas* f = &data->font;
        float innerW  = TOOLTIP_WIDTH - 2 * TOOLTIP_PAD;
        float titleH  = DrawWrapped(f, renderer, PERK_INFO[perk].name, 0, 0, innerW, TOOLTIP_TITLE_SCALE, false);
        float textH   = DrawWrapped(f, renderer, PERK_INFO[perk].text, 0, 0, innerW, TOOLTIP_TEXT_SCALE, false);
        float boxH    = TOOLTIP_PAD * 2 + titleH + 6.0f + textH;

        SDL_FRect box { mx + 16, my + 16, TOOLTIP_WIDTH, boxH };
        if(box.x + box.w > 1920) box.x = 1920 - box.w;          // håll rutan på skärmen
        if(box.y + box.h > 1080) box.y = my - 16 - box.h;       // lägg den ovanför musen i stället

        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, 20, 20, 30, 200);	//bakgrund
        SDL_RenderFillRect(renderer, &box);
        SDL_SetRenderDrawColor(renderer, 230, 200, 90, 255); //kantlinje
        SDL_RenderRect(renderer, &box);

        float tx = box.x + TOOLTIP_PAD;
        float ty = box.y + TOOLTIP_PAD;
        SDL_SetTextureColorMod(f->atlasTexture, 255, 215, 100);                 // rubrik i guld
        DrawWrapped(f, renderer, PERK_INFO[perk].name, tx, ty, innerW, TOOLTIP_TITLE_SCALE, true);
        SDL_SetTextureColorMod(f->atlasTexture, 255, 255, 255);                 // förklaring i vitt
        DrawWrapped(f, renderer, PERK_INFO[perk].text, tx, ty + titleH + 6.0f, innerW, TOOLTIP_TEXT_SCALE, true);
        return;
    }
}