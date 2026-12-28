#include "panel.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"
#include "spriteLibrary.h"
#include "button.h"
#include "common.h"
#include "rendering.h"
#include "valuebox.h"
#include "gameState.h"

namespace PanelLayouts{
    constexpr NormalizedRect MAIN_PANEL = {0.0f, 0.0f, 1.0f, 1.0f};
    constexpr NormalizedRect DECK = {0.2812f, 0.1833f, 0.4512f, 1.1246f};
    constexpr NormalizedRect TOKEN_BOX = {0.0572f, 0.0920f, 0.1975f, 0.2003f};
    constexpr NormalizedRect TRINKET_BOX = {0.7637f, 0.0647f, 0.2047f, 0.0902f};
    constexpr NormalizedRect WON_HANDS = {0.0465f, 0.8399f, 0.1897f, 0.0948f};
    constexpr NormalizedRect COUNTER = {0.8008f, 0.7815f, 0.1361f, 0.1299f};
    constexpr NormalizedRect DRAWER = {1.1010f, 0.7224f, 0.2707f, 0.2725f};
}
namespace ElementLayout{
    // DECK
    constexpr NormalizedRect DECK_DEALING = {0.3381f, 0.1083f, 0.2866f, 0.3143f};
    constexpr NormalizedRect DECK_DISCARDFASE = {0.0993f, 0.1083f, 0.2866f, 0.3143f};
    constexpr NormalizedRect DISCARD_PILE = {0.5806f, 0.1083f, 0.2866f, 0.3143f};
    constexpr NormalizedRect DECK_INACTIVE = {0.3406f, 0.7298f, 0.2866f, 0.3143f};
    // TOKEN_BOX
    constexpr NormalizedRect TOKENS_TOTAL = {0.100f, 0.25f, 0.3877f, 0.2533f};
    constexpr NormalizedRect BET_VALUE = {0.75f, 0.57f, 0.2779f, 0.1700f};
    constexpr NormalizedRect PLACE_BET = {0.76f, 0.37f, 0.3310f, 0.2593f};      //PlaceBET knapp
    // TRINKET_PANEL
    constexpr NormalizedRect TRINKET_SLOT_1 = {0.0275f, 0.1037f, 0.2018f, 0.8074f};
    constexpr NormalizedRect TRINKET_SLOT_2 = {0.2752f, 0.1037f, 0.2018f, 0.8074f};
    constexpr NormalizedRect TRINKET_SLOT_3 = {0.5248f, 0.1037f, 0.2018f, 0.8074f};
    constexpr NormalizedRect TRINKET_SLOT_4 = {0.7725f, 0.1037f, 0.2018f, 0.8074f};
    // DRAWER
    constexpr NormalizedRect DRAWER_ITEM_1 = {0.0826f, 0.0901f, 0.2273f, 0.3676f};
    constexpr NormalizedRect DRAWER_ITEM_2 = {0.3894f, 0.0901f, 0.2273f, 0.3676f};
    constexpr NormalizedRect DRAWER_ITEM_3 = {0.6932f, 0.0901f, 0.2273f, 0.3676f};
    constexpr NormalizedRect DRAWER_ITEM_4 = {0.0826f, 0.5423f, 0.2273f, 0.3676f};
    constexpr NormalizedRect DRAWER_ITEM_5 = {0.3894f, 0.5423f, 0.2273f, 0.3676f};
    constexpr NormalizedRect DRAWER_ITEM_6 = {0.6932f, 0.5423f, 0.2273f, 0.3676f};
    // WON_HANDS
    constexpr NormalizedRect W_HAND_1 = {0.0344f, 0.1144f, 0.1321f, 0.7283f};
    constexpr NormalizedRect W_HAND_2 = {0.2326f, 0.1144f, 0.1321f, 0.7283f};
    constexpr NormalizedRect W_HAND_3 = {0.4316f, 0.1144f, 0.1321f, 0.7283f};
    constexpr NormalizedRect W_HAND_4 = {0.6305f, 0.1144f, 0.1321f, 0.7283f};
    constexpr NormalizedRect W_HAND_5 = {0.8309f, 0.1144f, 0.1321f, 0.7283f};
    // COUNTER
    constexpr NormalizedRect COUNTER_INT_1 = {0.1409f, 0.2268f, 0.1188f, 0.5464f};
    constexpr NormalizedRect COUNTER_INT_2 = {0.2928f, 0.2268f, 0.1188f, 0.5464f};
    constexpr NormalizedRect COUNTER_INT_3 = {0.4392f, 0.2268f, 0.1188f, 0.5464f};
    constexpr NormalizedRect COUNTER_INT_4 = {0.5939f, 0.2268f, 0.1188f, 0.5464f};
    constexpr NormalizedRect COUNTER_INT_5 = {0.7431f, 0.2268f, 0.1188f, 0.5464f};
    // Group: CPU_1
    constexpr NormalizedRect CPU1_1 = {-0.0923f, 0.3124f, 0.2008f, 0.2314f};
    constexpr NormalizedRect CPU1_2 = {-0.0923f, 0.3643f, 0.2008f, 0.2314f};
    constexpr NormalizedRect CPU1_3 = {-0.0923f, 0.4211f, 0.2008f, 0.2314f};
    constexpr NormalizedRect CPU1_4 = {-0.0923f, 0.4726f, 0.2008f, 0.2314f};
    constexpr NormalizedRect CPU1_5 = {-0.0923f, 0.5302f, 0.2008f, 0.2314f};
    // Group: CPU_2
    constexpr NormalizedRect CPU2_1 = {0.3699f, -0.1861f, 0.1299f, 0.3576f};
    constexpr NormalizedRect CPU2_2 = {0.4019f, -0.1881f, 0.1299f, 0.3576f};
    constexpr NormalizedRect CPU2_3 = {0.4342f, -0.1881f, 0.1299f, 0.3576f};
    constexpr NormalizedRect CPU2_4 = {0.4709f, -0.1881f, 0.1299f, 0.3576f};
    constexpr NormalizedRect CPU2_5 = {0.5009f, -0.1881f, 0.1299f, 0.3576f};
    // Group: CPU_3
    constexpr NormalizedRect CPU3_1 = {0.8892f, 0.2450f, 0.2008f, 0.1740f};
    constexpr NormalizedRect CPU3_2 = {0.8892f, 0.3033f, 0.2008f, 0.1740f};
    constexpr NormalizedRect CPU3_3 = {0.8892f, 0.3567f, 0.2008f, 0.1740f};
    constexpr NormalizedRect CPU3_4 = {0.8892f, 0.4116f, 0.2008f, 0.1740f};
    constexpr NormalizedRect CPU3_5 = {0.8892f, 0.4693f, 0.2008f, 0.1740f};
    // Group: PLAYER_CARDS
    constexpr NormalizedRect PLAYER_1 = {0.2743f, 0.8448f, 0.1305f, 0.3606f};
    constexpr NormalizedRect PLAYER_2 = {0.3378f, 0.8448f, 0.1305f, 0.3606f};
    constexpr NormalizedRect PLAYER_3 = {0.4138f, 0.8448f, 0.1305f, 0.3606f};
    constexpr NormalizedRect PLAYER_4 = {0.5043f, 0.8448f, 0.1305f, 0.3606f};
    constexpr NormalizedRect PLAYER_5 = {0.5870f, 0.8448f, 0.1305f, 0.3606f};
    //show of cards
    constexpr NormalizedRect CPU_1_SHOW = {0.2791f, 0.3910f, 0.0894f, 0.2444f};
    constexpr NormalizedRect CPU_2_SHOW = {0.4542f, 0.1922f, 0.0894f, 0.2444f};
    constexpr NormalizedRect CPU_3_SHOW = {0.6258f, 0.3910f, 0.0894f, 0.2444f};
    constexpr NormalizedRect PLAYER_SHOW = {0.4542f, 0.5588f, 0.0894f, 0.2444f};
    constexpr NormalizedRect ROUND_COUNTER = {0.3701f, 0.2576f, 0.2602f, 0.1055f};
    //drawer
    constexpr NormalizedRect DRAWER_ACTIVE = {0.7700f, 0.7372f, 0.2307f, 0.2525f};
    constexpr NormalizedRect DRAWER_BUTTON = {0.9680f, 0.7972f, 0.0304f, 0.0955f};
    constexpr NormalizedRect DRAWER_BUTTON_OPEN = {0.7373f, 0.7972f, 0.0304f, 0.0955f};
}

namespace Colors{
    constexpr SDL_Color brown_1 = {77, 41, 34, 255};
    constexpr SDL_Color brown_2 = {60, 27, 31, 255};
}

SDL_FRect GetElementRect(SDL_FRect parent, NormalizedRect element){
    return {
        parent.x + element.x * parent.w,
        parent.y + element.y * parent.h,
        element.width * parent.w,
        element.height * parent.h
    };
}

SDL_FRect ToScreenRect(NormalizedRect layout){
    return {layout.x * SCREEN_WIDTH, layout.y * SCREEN_HEIGHT, layout.width * SCREEN_WIDTH, layout.height * SCREEN_HEIGHT};
}

void RenderPanel(Panel* panel, SDL_Renderer* renderer){
    if(!panel->is_active || panel->sprite == nullptr) return;
    SDL_RenderTexture(renderer, panel->sprite->texture, nullptr, &panel->rect);
}

void InitializeDeckBox(DeckBox* deck_box, GameData* data, FontAtlas* font){
    SDL_FRect parent = deck_box->rect;

    deck_box->deck_dealing = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    deck_box->deck_discardfase = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    deck_box->discard_pile = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    deck_box->deck_inactive = GetSprite(SPRITE_ID::Back, data->spriteBuffer);

    deck_box->deck_dealing_rect = GetElementRect(parent, ElementLayout::DECK_DEALING);
    deck_box->deck_discardfase_rect = GetElementRect(parent, ElementLayout::DECK_DISCARDFASE);
    deck_box->discard_pile_rect = GetElementRect(parent, ElementLayout::DISCARD_PILE);
    deck_box->deck_inactive_rect = GetElementRect(parent, ElementLayout::DECK_INACTIVE);

}

void RenderDeckBox(DeckBox* deck_box, GameData* data, SDL_Renderer* renderer, FontAtlas* font, Camera* camera){
    SDL_RenderTexture(renderer, deck_box->deck_dealing->texture, nullptr, &deck_box->deck_dealing_rect);
    SDL_RenderTexture(renderer, deck_box->deck_discardfase->texture, nullptr, &deck_box->deck_discardfase_rect);
    SDL_RenderTexture(renderer, deck_box->discard_pile->texture, nullptr, &deck_box->discard_pile_rect);
    SDL_RenderTexture(renderer, deck_box->deck_inactive->texture, nullptr, &deck_box->deck_inactive_rect);

}

void InitializeTokenBox(TokenBox* token_box, GameData* data, FontAtlas* font){
    SDL_FRect parent = token_box->rect;

    token_box->tokens_total.box = GetElementRect(parent, ElementLayout::TOKENS_TOTAL);
    token_box->bet_value.box = GetElementRect(parent, ElementLayout::BET_VALUE);
    ValueBox_INIT(&token_box->tokens_total);
    ValueBox_INIT(&token_box->bet_value);

    SetupButton (&token_box->place_bet, ButtonType::CONFIRM_BET, data->spriteBuffer, GetElementRect(parent, ElementLayout::PLACE_BET), Alignment::Centered);
}

void RenderTokenBox(TokenBox* token_box, GameData* data, SDL_Renderer* renderer, FontAtlas* font, Camera* camera){
    if (!token_box->is_active)return;

    ValueBox_Display(&token_box->tokens_total, renderer, font, Colors::brown_1, camera);
    ValueBox_Display(&token_box->bet_value, renderer, font, Colors::brown_1, camera);

    RenderButton(&token_box->place_bet, false, renderer);

    Button* tokenbox_buttons [] = {
        &token_box->place_bet,
    };
    //DebugDrawButtons(tokenbox_buttons, 1, renderer);
}

void InitializeTrinketBox(TrinketBox* trinket_box, GameData* data, FontAtlas* font){
    SDL_FRect parent = trinket_box->rect;

    trinket_box->trinket_1 = GetSprite(SPRITE_ID::Perk_Empty, data->spriteBuffer);
    trinket_box->trinket_2 = GetSprite(SPRITE_ID::Perk_Empty, data->spriteBuffer);
    trinket_box->trinket_3 = GetSprite(SPRITE_ID::Perk_Empty, data->spriteBuffer);
    trinket_box->trinket_4 = GetSprite(SPRITE_ID::Perk_Empty, data->spriteBuffer);

    trinket_box->trinket_1_rect = GetElementRect(parent, ElementLayout::TRINKET_SLOT_1);
    trinket_box->trinket_2_rect = GetElementRect(parent, ElementLayout::TRINKET_SLOT_2);
    trinket_box->trinket_3_rect = GetElementRect(parent, ElementLayout::TRINKET_SLOT_3);
    trinket_box->trinket_4_rect = GetElementRect(parent, ElementLayout::TRINKET_SLOT_4);
}

void RenderTrinketBox(TrinketBox* trinket_box, GameData* data, SDL_Renderer* renderer, FontAtlas* font, Camera* camera){
    SDL_RenderTexture(renderer, trinket_box->trinket_1->texture, nullptr, &trinket_box->trinket_1_rect);
    SDL_RenderTexture(renderer, trinket_box->trinket_2->texture, nullptr, &trinket_box->trinket_2_rect);
    SDL_RenderTexture(renderer, trinket_box->trinket_3->texture, nullptr, &trinket_box->trinket_3_rect);
    SDL_RenderTexture(renderer, trinket_box->trinket_4->texture, nullptr, &trinket_box->trinket_4_rect);
}

void InitializeDrawer(Drawer* drawer, GameData* data, FontAtlas* font){
    SDL_FRect parent = drawer->rect;

    SetupButton (&drawer->item_1, ButtonType::ITEM_1, data->spriteBuffer, GetElementRect(parent, ElementLayout::DRAWER_ITEM_1), Alignment::Centered);
    SetupButton (&drawer->item_2, ButtonType::ITEM_2, data->spriteBuffer, GetElementRect(parent, ElementLayout::DRAWER_ITEM_2), Alignment::Centered);
    SetupButton (&drawer->item_3, ButtonType::ITEM_3, data->spriteBuffer, GetElementRect(parent, ElementLayout::DRAWER_ITEM_3), Alignment::Centered);
    SetupButton (&drawer->item_4, ButtonType::ITEM_4, data->spriteBuffer, GetElementRect(parent, ElementLayout::DRAWER_ITEM_4), Alignment::Centered);
    SetupButton (&drawer->item_5, ButtonType::ITEM_5, data->spriteBuffer, GetElementRect(parent, ElementLayout::DRAWER_ITEM_5), Alignment::Centered);
    SetupButton (&drawer->item_6, ButtonType::ITEM_6, data->spriteBuffer, GetElementRect(parent, ElementLayout::DRAWER_ITEM_6), Alignment::Centered);
}

void RenderDrawer(Drawer* drawer, GameData* data, SDL_Renderer* renderer, FontAtlas* font, Camera* camera){
    
    //RenderButton(&drawer->item_1, false, renderer);
    //RenderButton(&drawer->item_2, false, renderer);
    //RenderButton(&drawer->item_3, false, renderer);
    //RenderButton(&drawer->item_4, false, renderer);
    //RenderButton(&drawer->item_5, false, renderer);
    //RenderButton(&drawer->item_6, false, renderer);

    Button* drawer_buttons [] = {
        &drawer->item_1,
        &drawer->item_2,
        &drawer->item_3,
        &drawer->item_4,
        &drawer->item_5,
        &drawer->item_6,
    };

    for (int i = 0; i < 6; i++){
        RenderButton(drawer_buttons[i], false, renderer);
    };
}

void InitializeWonHands(WonHands* won_hands, GameData* data, FontAtlas* font){
    SDL_FRect parent = won_hands->rect;

    won_hands->won_1 = GetSprite(SPRITE_ID::Placeholder_grey, data->spriteBuffer);
    won_hands->won_2 = GetSprite(SPRITE_ID::Placeholder_grey, data->spriteBuffer);
    won_hands->won_3 = GetSprite(SPRITE_ID::Placeholder_grey, data->spriteBuffer);
    won_hands->won_4 = GetSprite(SPRITE_ID::Placeholder_grey, data->spriteBuffer);
    won_hands->won_5 = GetSprite(SPRITE_ID::Placeholder_grey, data->spriteBuffer);

    won_hands->won_1_rect = GetElementRect(parent, ElementLayout::W_HAND_1);
    won_hands->won_2_rect = GetElementRect(parent, ElementLayout::W_HAND_2);
    won_hands->won_3_rect = GetElementRect(parent, ElementLayout::W_HAND_3);
    won_hands->won_4_rect = GetElementRect(parent, ElementLayout::W_HAND_4);
    won_hands->won_5_rect = GetElementRect(parent, ElementLayout::W_HAND_5);

}

void RenderWonHands(WonHands* won_hands, GameData* data, SDL_Renderer* renderer, FontAtlas* font, Camera* camera){
    SDL_RenderTexture(renderer, won_hands->won_1->texture, nullptr, &won_hands->won_1_rect);
    SDL_RenderTexture(renderer, won_hands->won_2->texture, nullptr, &won_hands->won_2_rect);
    SDL_RenderTexture(renderer, won_hands->won_3->texture, nullptr, &won_hands->won_3_rect);
    SDL_RenderTexture(renderer, won_hands->won_4->texture, nullptr, &won_hands->won_4_rect);
    SDL_RenderTexture(renderer, won_hands->won_5->texture, nullptr, &won_hands->won_5_rect);
}

void InitializeCounter(Counter* counter, GameData* data, FontAtlas* font){
    SDL_FRect parent = counter->rect;
    counter->counter_int_1.box = GetElementRect(parent, ElementLayout::COUNTER_INT_1);
    counter->counter_int_2.box = GetElementRect(parent, ElementLayout::COUNTER_INT_2);
    counter->counter_int_3.box = GetElementRect(parent, ElementLayout::COUNTER_INT_3);
    counter->counter_int_4.box = GetElementRect(parent, ElementLayout::COUNTER_INT_4);
    counter->counter_int_5.box = GetElementRect(parent, ElementLayout::COUNTER_INT_5);
    ValueBox_INIT(&counter->counter_int_1);
    ValueBox_INIT(&counter->counter_int_2);
    ValueBox_INIT(&counter->counter_int_3);
    ValueBox_INIT(&counter->counter_int_4);
    ValueBox_INIT(&counter->counter_int_5);
}

void RenderCounter(Counter* counter, GameData* data, SDL_Renderer* renderer, FontAtlas* font, Camera* camera){
    ValueBox* counter_value[] = {
        &counter->counter_int_1,
        &counter->counter_int_2,
        &counter->counter_int_3, 
        &counter->counter_int_4,
        &counter->counter_int_5
    };
    for (int i = 0; i < 5; i++){
        ValueBox_Display(counter_value[i], renderer, font, Colors::brown_2, camera);
    };
}


void InitializeLayout (MainPanel* main_panel, GameData* data){
    main_panel->type = PANEL_TYPE::MAIN_PANEL;
    main_panel->is_active = true;
    main_panel->sprite = GetSprite(SPRITE_ID::layoutTest, data->spriteBuffer); // add that to the token panel
    main_panel->rect = ToScreenRect(PanelLayouts::MAIN_PANEL);
    //TOKEN_BOX
    main_panel->tokenBox.type = PANEL_TYPE::TOKEN_BOX;
    main_panel->tokenBox.is_active = true;
    main_panel->tokenBox.sprite = GetSprite(SPRITE_ID::tokenbox, data->spriteBuffer); 
    main_panel->tokenBox.rect = ToScreenRect(PanelLayouts::TOKEN_BOX);
    //TRINKET_BOX
    main_panel->trinketBox.type = PANEL_TYPE::TRINKET_BOX;
    main_panel->trinketBox.is_active = true;
    main_panel->trinketBox.rect = ToScreenRect(PanelLayouts::TRINKET_BOX);
    //DRAWER
    main_panel->drawer.type = PANEL_TYPE::DRAWER;
    main_panel->drawer.is_active = true;
    main_panel->drawer.sprite = GetSprite(SPRITE_ID::drawer, data->spriteBuffer); 
    main_panel->drawer.rect = ToScreenRect(PanelLayouts::DRAWER);
    //WON_HAND
    main_panel->wonHands.type = PANEL_TYPE::WON_HANDS;
    main_panel->wonHands.is_active = true;
    main_panel->wonHands.rect = ToScreenRect(PanelLayouts::WON_HANDS);
    //COUNTER
    main_panel->counter.type = PANEL_TYPE::COUNTER;
    main_panel->counter.is_active = true;
    main_panel->counter.sprite = GetSprite(SPRITE_ID::counter, data->spriteBuffer);
    main_panel->counter.rect = ToScreenRect(PanelLayouts::COUNTER);
    //DECK
    main_panel->deckBox.type = PANEL_TYPE::DECK;
    main_panel->deckBox.is_active = false;
    main_panel->deckBox.rect = ToScreenRect(PanelLayouts::DECK);

    InitializeTokenBox(&main_panel->tokenBox, data, &data->font);
    InitializeTrinketBox(&main_panel->trinketBox, data, &data->font);
    InitializeDrawer(&main_panel->drawer, data, &data->font);
    InitializeWonHands(&main_panel->wonHands, data, &data->font);
    InitializeCounter(&main_panel->counter, data, &data->font);
    InitializeDeckBox(&main_panel->deckBox, data, &data->font);

    SDL_FRect parent = main_panel->rect;

    //CPU1
    main_panel->cpu_1_1 = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    main_panel->cpu_1_2 = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    main_panel->cpu_1_3 = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    main_panel->cpu_1_4 = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    main_panel->cpu_1_5 = GetSprite(SPRITE_ID::Back, data->spriteBuffer);

    main_panel->cpu_1_1_rect = GetElementRect(parent, ElementLayout::CPU1_1);
    main_panel->cpu_1_2_rect = GetElementRect(parent, ElementLayout::CPU1_2);
    main_panel->cpu_1_3_rect = GetElementRect(parent, ElementLayout::CPU1_3);
    main_panel->cpu_1_4_rect = GetElementRect(parent, ElementLayout::CPU1_4);
    main_panel->cpu_1_5_rect = GetElementRect(parent, ElementLayout::CPU1_5);


    //CPU2
    main_panel->cpu_2_1 = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    main_panel->cpu_2_2 = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    main_panel->cpu_2_3 = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    main_panel->cpu_2_4 = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    main_panel->cpu_2_5 = GetSprite(SPRITE_ID::Back, data->spriteBuffer);

    main_panel->cpu_2_1_rect = GetElementRect(parent, ElementLayout::CPU2_1);
    main_panel->cpu_2_2_rect = GetElementRect(parent, ElementLayout::CPU2_2);
    main_panel->cpu_2_3_rect = GetElementRect(parent, ElementLayout::CPU2_3);
    main_panel->cpu_2_4_rect = GetElementRect(parent, ElementLayout::CPU2_4);
    main_panel->cpu_2_5_rect = GetElementRect(parent, ElementLayout::CPU2_5);


    //CPU3
    main_panel->cpu_3_1 = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    main_panel->cpu_3_2 = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    main_panel->cpu_3_3 = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    main_panel->cpu_3_4 = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    main_panel->cpu_3_5 = GetSprite(SPRITE_ID::Back, data->spriteBuffer);

    main_panel->cpu_3_1_rect = GetElementRect(parent, ElementLayout::CPU3_1);
    main_panel->cpu_3_2_rect = GetElementRect(parent, ElementLayout::CPU3_2);
    main_panel->cpu_3_3_rect = GetElementRect(parent, ElementLayout::CPU3_3);
    main_panel->cpu_3_4_rect = GetElementRect(parent, ElementLayout::CPU3_4);
    main_panel->cpu_3_5_rect = GetElementRect(parent, ElementLayout::CPU3_5);
    
    //player
    main_panel->player_1 = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    main_panel->player_2 = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    main_panel->player_3 = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    main_panel->player_4 = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    main_panel->player_5 = GetSprite(SPRITE_ID::Back, data->spriteBuffer);

    main_panel->player_1_rect = GetElementRect(parent, ElementLayout::PLAYER_1);
    main_panel->player_2_rect = GetElementRect(parent, ElementLayout::PLAYER_2);
    main_panel->player_3_rect = GetElementRect(parent, ElementLayout::PLAYER_3);
    main_panel->player_4_rect = GetElementRect(parent, ElementLayout::PLAYER_4);
    main_panel->player_5_rect = GetElementRect(parent, ElementLayout::PLAYER_5);

    //elements
    main_panel->cpu_1_show = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    main_panel->cpu_2_show = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    main_panel->cpu_3_show = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    main_panel->player_show = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    main_panel->round_counter = GetSprite(SPRITE_ID::Apple, data->spriteBuffer);

    main_panel->cpu_1_show_rect = GetElementRect(parent, ElementLayout::CPU_1_SHOW);
    main_panel->cpu_2_show_rect = GetElementRect(parent, ElementLayout::CPU_2_SHOW);
    main_panel->cpu_3_show_rect = GetElementRect(parent, ElementLayout::CPU_3_SHOW);
    main_panel->player_show_rect = GetElementRect(parent, ElementLayout::PLAYER_SHOW);
    main_panel->round_counter_rect = GetElementRect(parent, ElementLayout::ROUND_COUNTER);

    SetupButton (&main_panel->drawer_button, ButtonType::DRAWER_BUTTON, data->spriteBuffer, GetElementRect(parent, ElementLayout::DRAWER_BUTTON), Alignment::Centered);
};

void RenderMainPanel(MainPanel* main_panel, GameData* data, SDL_Renderer* renderer, FontAtlas* font, Camera* camera){
    if (!main_panel->is_active) return;
    RenderPanel(main_panel, renderer);

    RenderPanel(&main_panel->tokenBox, renderer);
    RenderPanel(&main_panel->trinketBox, renderer);
    RenderPanel(&main_panel->drawer, renderer);
    RenderPanel(&main_panel->wonHands, renderer);
    RenderPanel(&main_panel->counter, renderer);
    RenderPanel(&main_panel->deckBox, renderer);

    if (main_panel->tokenBox.is_active)
        RenderTokenBox(&main_panel->tokenBox, data, renderer, font, camera);
    if (main_panel->trinketBox.is_active)
        RenderTrinketBox(&main_panel->trinketBox, data, renderer, font, camera);
    if (main_panel->drawer.is_active)
        RenderDrawer(&main_panel->drawer, data, renderer, font, camera);
    if (main_panel->wonHands.is_active)
        RenderWonHands(&main_panel->wonHands, data, renderer, font, camera);
    if (main_panel->counter.is_active)
        RenderCounter(&main_panel->counter, data, renderer, font, camera);
    if (main_panel->deckBox.is_active)
        RenderDeckBox(&main_panel->deckBox, data, renderer, font, camera);
/*
    //cpu1

    SDL_RenderTextureRotated(renderer, main_panel->cpu_1_1->texture, nullptr, &main_panel->cpu_1_1_rect, 90.0, nullptr, SDL_FLIP_NONE);
    SDL_RenderTextureRotated(renderer, main_panel->cpu_1_2->texture, nullptr, &main_panel->cpu_1_2_rect, 90.0, nullptr, SDL_FLIP_NONE);
    SDL_RenderTextureRotated(renderer, main_panel->cpu_1_3->texture, nullptr, &main_panel->cpu_1_3_rect, 90.0, nullptr, SDL_FLIP_NONE);
    SDL_RenderTextureRotated(renderer, main_panel->cpu_1_4->texture, nullptr, &main_panel->cpu_1_4_rect, 90.0, nullptr, SDL_FLIP_NONE);
    SDL_RenderTextureRotated(renderer, main_panel->cpu_1_5->texture, nullptr, &main_panel->cpu_1_5_rect, 90.0, nullptr, SDL_FLIP_NONE);

    //cpu2
    SDL_RenderTexture(renderer, main_panel->cpu_2_1->texture, nullptr, &main_panel->cpu_2_1_rect);
    SDL_RenderTexture(renderer, main_panel->cpu_2_2->texture, nullptr, &main_panel->cpu_2_2_rect);
    SDL_RenderTexture(renderer, main_panel->cpu_2_3->texture, nullptr, &main_panel->cpu_2_3_rect);
    SDL_RenderTexture(renderer, main_panel->cpu_2_4->texture, nullptr, &main_panel->cpu_2_4_rect);
    SDL_RenderTexture(renderer, main_panel->cpu_2_5->texture, nullptr, &main_panel->cpu_2_5_rect);

    //cpu3
    SDL_RenderTextureRotated(renderer, main_panel->cpu_3_1->texture, nullptr, &main_panel->cpu_3_1_rect, 90.0, nullptr, SDL_FLIP_NONE);
    SDL_RenderTextureRotated(renderer, main_panel->cpu_3_2->texture, nullptr, &main_panel->cpu_3_2_rect, 90.0, nullptr, SDL_FLIP_NONE);
    SDL_RenderTextureRotated(renderer, main_panel->cpu_3_3->texture, nullptr, &main_panel->cpu_3_3_rect, 90.0, nullptr, SDL_FLIP_NONE);
    SDL_RenderTextureRotated(renderer, main_panel->cpu_3_4->texture, nullptr, &main_panel->cpu_3_4_rect, 90.0, nullptr, SDL_FLIP_NONE);
    SDL_RenderTextureRotated(renderer, main_panel->cpu_3_5->texture, nullptr, &main_panel->cpu_3_5_rect, 90.0, nullptr, SDL_FLIP_NONE);

    //player
    SDL_RenderTexture(renderer, main_panel->player_1->texture, nullptr, &main_panel->player_1_rect);
    SDL_RenderTexture(renderer, main_panel->player_2->texture, nullptr, &main_panel->player_2_rect);
    SDL_RenderTexture(renderer, main_panel->player_3->texture, nullptr, &main_panel->player_3_rect);
    SDL_RenderTexture(renderer, main_panel->player_4->texture, nullptr, &main_panel->player_4_rect);
    SDL_RenderTexture(renderer, main_panel->player_5->texture, nullptr, &main_panel->player_5_rect);
*/
    //elements
    /*
    SDL_RenderTexture(renderer, main_panel->cpu_1_show->texture, nullptr, &main_panel->cpu_1_show_rect);
    SDL_RenderTexture(renderer, main_panel->cpu_2_show->texture, nullptr, &main_panel->cpu_2_show_rect);
    SDL_RenderTexture(renderer, main_panel->cpu_3_show->texture, nullptr, &main_panel->cpu_3_show_rect);
    SDL_RenderTexture(renderer, main_panel->player_show->texture, nullptr, &main_panel->player_show_rect);
*/
    RenderButton(&main_panel->drawer_button, false, renderer);
}

void UpdateDrawerLayout(Drawer* drawer){
    SDL_FRect parent = drawer->rect;

    drawer->item_1.rect = GetElementRect(parent, ElementLayout::DRAWER_ITEM_1);
    drawer->item_2.rect = GetElementRect(parent, ElementLayout::DRAWER_ITEM_2);
    drawer->item_3.rect = GetElementRect(parent, ElementLayout::DRAWER_ITEM_3);
    drawer->item_4.rect = GetElementRect(parent, ElementLayout::DRAWER_ITEM_4);
    drawer->item_5.rect = GetElementRect(parent, ElementLayout::DRAWER_ITEM_5);
    drawer->item_6.rect = GetElementRect(parent, ElementLayout::DRAWER_ITEM_6);
}

void OpenDrawer(GameData* data){
    MainPanel* main_panel = data->mainPanel;
    Drawer* drawer = &data->mainPanel->drawer;
    Counter* counter = &data->mainPanel->counter;
    drawer->is_open = !drawer->is_open;

    if(drawer->is_open){

        counter->is_active = false;
        drawer->rect = ToScreenRect(ElementLayout::DRAWER_ACTIVE);
        main_panel->drawer_button.rect = GetElementRect(main_panel->rect, ElementLayout::DRAWER_BUTTON_OPEN);
        UpdateDrawerLayout(drawer);
    }
    else{
        counter->is_active = true;
        drawer->rect = ToScreenRect(PanelLayouts::DRAWER);
        main_panel->drawer_button.rect = GetElementRect(main_panel->rect, ElementLayout::DRAWER_BUTTON);
        UpdateDrawerLayout(drawer);
    }
        
}
/*
void DebugDrawButtons(Button* const buttons[], int buttonCount, SDL_Renderer* renderer)
{
    if (buttons == nullptr || renderer == nullptr) return;

    for (int i = 0; i < buttonCount; i++)
    {
        Button* button = buttons[i];

        if (button == nullptr || !button->is_active)
            continue;

        SDL_FRect rect = button->rect;

        switch (button->state)
        {
        case ButtonState::NEUTRAL:
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            break;

        case ButtonState::HOVER:
            SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
            break;

        case ButtonState::PRESSED:
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            break;
        }

        SDL_RenderRect(renderer, &rect);
    }
}
*/