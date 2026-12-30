#pragma once
#include "SDL3/SDL_rect.h"
#include "button.h"
#include "rendering.h"
#include "valuebox.h"
#include "gameState.h"

struct GameData;
struct Sprite;
struct Button;

struct NormalizedRect{
	float x;
	float y;
	float width;
	float height;
};

struct PanelLayout{
	NormalizedRect bounds;
	float padding = 0.0f;
};

enum class PANEL_TYPE{
    NONE,
	MAIN_PANEL,
	DECK,
	TOKEN_BOX,
	TRINKET_BOX,
	DRAWER,
	WON_HANDS,
	COUNTER,
	//
	SHOP_PANEL,
	ITEM_1,
	ITEM_2,
	ITEM_3,
};



struct Panel{	
    PANEL_TYPE type;
	//NormalizedRect layout;
	SDL_FRect rect;
    Sprite* sprite;
	bool is_active;
};

struct DeckBox : Panel {
	PANEL_TYPE type = PANEL_TYPE::DECK;
	Sprite* deck_dealing;
	SDL_FRect deck_dealing_rect;
	Sprite* deck_discardfase;
	SDL_FRect deck_discardfase_rect;
	Sprite* discard_pile;
	SDL_FRect discard_pile_rect;
	Sprite* deck_inactive;
	SDL_FRect deck_inactive_rect;
};

struct TokenBox : Panel {
	PANEL_TYPE type = PANEL_TYPE::TOKEN_BOX;
	ValueBox tokens_total;
	ValueBox bet_value;
	Button place_bet;
};
	
struct TrinketBox : Panel {
	PANEL_TYPE type = PANEL_TYPE::TRINKET_BOX;
	Sprite* trinket_1;
	SDL_FRect trinket_1_rect;
	Sprite* trinket_2;
	SDL_FRect trinket_2_rect;
	Sprite* trinket_3;
	SDL_FRect trinket_3_rect;
	Sprite* trinket_4;
	SDL_FRect trinket_4_rect;
};

struct Drawer : Panel {
	PANEL_TYPE type = PANEL_TYPE::DRAWER;
	bool is_open = false;
	Button ticket_1;
	Button ticket_2;
	Button ticket_3;
	ValueBox scrip_vb;
};

struct WonHands : Panel {
	PANEL_TYPE type = PANEL_TYPE::WON_HANDS;
	Sprite* won_1;
	SDL_FRect won_1_rect;
	Sprite* won_2;
	SDL_FRect won_2_rect;
	Sprite* won_3;
	SDL_FRect won_3_rect;
	Sprite* won_4;
	SDL_FRect won_4_rect;
	Sprite* won_5;
	SDL_FRect won_5_rect;
};

struct Counter : Panel {
	PANEL_TYPE type = PANEL_TYPE::COUNTER;
	ValueBox counter_int_1;
	ValueBox counter_int_2;
	ValueBox counter_int_3;
	ValueBox counter_int_4;
	ValueBox counter_int_5;
};

struct MainPanel : Panel {
	PANEL_TYPE type = PANEL_TYPE::MAIN_PANEL;
	//PANELS
	DeckBox deckBox;
    TokenBox tokenBox;
    TrinketBox trinketBox;
    Drawer drawer;
	WonHands wonHands;
	Counter counter;
    //DECKS
	//cpu1
	Sprite* cpu_1_1;
	SDL_FRect cpu_1_1_rect;
	Sprite* cpu_1_2;
	SDL_FRect cpu_1_2_rect;
	Sprite* cpu_1_3;
	SDL_FRect cpu_1_3_rect;
	Sprite* cpu_1_4;
	SDL_FRect cpu_1_4_rect;
	Sprite* cpu_1_5;
	SDL_FRect cpu_1_5_rect;
	//cpu2
	Sprite* cpu_2_1;
	SDL_FRect cpu_2_1_rect;
	Sprite* cpu_2_2;
	SDL_FRect cpu_2_2_rect;
	Sprite* cpu_2_3;
	SDL_FRect cpu_2_3_rect;
	Sprite* cpu_2_4;
	SDL_FRect cpu_2_4_rect;
	Sprite* cpu_2_5;
	SDL_FRect cpu_2_5_rect;
	//cpu3
	Sprite* cpu_3_1;
	SDL_FRect cpu_3_1_rect;
	Sprite* cpu_3_2;
	SDL_FRect cpu_3_2_rect;
	Sprite* cpu_3_3;
	SDL_FRect cpu_3_3_rect;
	Sprite* cpu_3_4;
	SDL_FRect cpu_3_4_rect;
	Sprite* cpu_3_5;
	SDL_FRect cpu_3_5_rect;
	//player
	Sprite* player_1;
	SDL_FRect player_1_rect;
	Sprite* player_2;
	SDL_FRect player_2_rect;
	Sprite* player_3;
	SDL_FRect player_3_rect;
	Sprite* player_4;
	SDL_FRect player_4_rect;
	Sprite* player_5;
	SDL_FRect player_5_rect;
	//ELEMENTS
	Sprite* cpu_1_show;
	SDL_FRect cpu_1_show_rect;
	Sprite* cpu_2_show;
	SDL_FRect cpu_2_show_rect;
	Sprite* cpu_3_show;
	SDL_FRect cpu_3_show_rect;
	Sprite* player_show;
	SDL_FRect player_show_rect;
	Sprite* round_counter;
	SDL_FRect round_counter_rect;
	Button drawer_button;

};

struct ItemBox_1 : Panel {
	Sprite* image_1;
	SDL_FRect image_1_rect;
	ValueBox description_1;
	Button buy_1;
};

struct ItemBox_2 : Panel {
	Sprite* image_2;
	SDL_FRect image_2_rect;
	ValueBox description_2;
	Button buy_2;
};

struct ItemBox_3 : Panel {
	Sprite* image_3;
	SDL_FRect image_3_rect;
	ValueBox description_3;
	Button buy_3;
};

struct ShopPanel : Panel {
	PANEL_TYPE type = PANEL_TYPE::SHOP_PANEL;
	ValueBox scrip_total;
	ValueBox reroll_cost;
	Button reroll;
	Button next_round;
	Sprite* ticket_out;
	SDL_FRect ticket_out_rect;
	Sprite* trinket_out;
	SDL_FRect trinket_out_rect;
	ItemBox_1 itemBox_1;
	ItemBox_2 itemBox_2;
	ItemBox_3 itemBox_3;
};

SDL_FRect ToScreenRect(NormalizedRect layout);

void RenderMainPanel(MainPanel* main_panel, GameData* data, SDL_Renderer* renderer, FontAtlas* font, Camera* camera);
void RenderDeckBox(DeckBox* deck_box, GameData* data, SDL_Renderer* renderer, FontAtlas* font, Camera* camera);
void RenderTokenBox(TokenBox* token_box, GameData* data, SDL_Renderer* renderer, FontAtlas* font, Camera* camera);
void RenderTrinketBox(TrinketBox* trinket_box, GameData* data, SDL_Renderer* renderer, FontAtlas* font, Camera* camera);
void RenderDrawer(Drawer* drawer, GameData* data, SDL_Renderer* renderer, FontAtlas* font, Camera* camera);
void RenderWonHands(WonHands* won_hands, GameData* data, SDL_Renderer* renderer, FontAtlas* font, Camera* camera);
void RenderCounter(Counter* counter, GameData* data, SDL_Renderer* renderer, FontAtlas* font, Camera* camera);

void InitializeLayout (MainPanel* main_panel, GameData* data);
////
void RenderShop(ShopPanel* shop_panel, GameData* data, SDL_Renderer* renderer, FontAtlas* font_matrix, Camera* camera);
void RenderItemBox_1(ItemBox_1* itemBox_1, GameData* data, SDL_Renderer* renderer, FontAtlas* font_matrix, Camera* camera);
void RenderItemBox_2(ItemBox_2* itemBox_2, GameData* data, SDL_Renderer* renderer, FontAtlas* font_matrix, Camera* camera);
void RenderItemBox_3(ItemBox_3* itemBox_3, GameData* data, SDL_Renderer* renderer, FontAtlas* font_matrix, Camera* camera);

void InitializeShopScreen(ShopPanel* shop_panel, GameData* data);

//void OpenDrawer(GameData* data);