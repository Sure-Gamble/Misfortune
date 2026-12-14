//panel.cpp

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
    constexpr NormalizedRect SIDE_PANEL = {0.0000f, 0.0000f, 0.1836f, 1.000f};
    constexpr NormalizedRect GAME_PANEL = {0.1836f, 0.000f, 0.8164f, 0.6759f};
    constexpr NormalizedRect BET_PANEL = {0.1836f, 0.6759f, 0.8164f, 0.3241f};
}
namespace ElementLayout{
    //side panel
    constexpr NormalizedRect QUOTA_INT_1 = {0.1959f, 0.1418f, 0.0997f, 0.0805f};
    constexpr NormalizedRect QUOTA_INT_2 = {0.3244f, 0.1418f, 0.0997f, 0.0805f};
    constexpr NormalizedRect QUOTA_INT_3 = {0.4530f, 0.1418f, 0.0997f, 0.0805f};
    constexpr NormalizedRect QUOTA_INT_4 = {0.5815f, 0.1418f, 0.0997f, 0.0805f};
    constexpr NormalizedRect QUOTA_INT_5 = {0.7100f, 0.1418f, 0.0997f, 0.0805f};
    constexpr NormalizedRect PAY_OFF_1 = {0.2719f, 0.3260f, 0.0828f, 0.0329f};
    constexpr NormalizedRect PAY_OFF_2 = {0.2944f, 0.2899f, 0.0861f, 0.0337f};
    constexpr NormalizedRect PAY_OFF_3 = {0.3845f, 0.2671f, 0.1051f, 0.0282f};
    constexpr NormalizedRect PAY_OFF_4 = {0.5259f, 0.2688f, 0.0952f, 0.0287f};
    constexpr NormalizedRect PAY_OFF_5 = {0.6258f, 0.2901f, 0.0844f, 0.0334f};
    constexpr NormalizedRect PAY_OFF_6 = {0.6465f, 0.3261f, 0.0861f, 0.0337f};
    constexpr NormalizedRect PAY_OFF_RECT = {0.1797f, 0.2356f, 0.6378f, 0.2100f};
    constexpr NormalizedRect COIN_SLOT = {0.4121f, 0.3103f, 0.1789f, 0.0606f};
    constexpr NormalizedRect CONVERSION_RATIO = {0.1981f, 0.6082f, 0.6070f, 0.0679f}; 
    constexpr NormalizedRect TOKEN_CONVERT = {0.2633f, 0.6849f, 0.1096f, 0.0241f};
    constexpr NormalizedRect SCRIP_CONVERT = {0.3797f, 0.7238f, 0.1096f, 0.0241f};
    constexpr NormalizedRect TOKEN_UP = {0.3450f, 0.8130f, 0.1182f, 0.0219f};
    constexpr NormalizedRect TOKEN_DOWN = {0.3482f, 0.8422f, 0.1118f, 0.0261f};
    constexpr NormalizedRect SCRIP_UP = {0.7284f, 0.8088f, 0.0990f, 0.0251f};
    constexpr NormalizedRect SCRIP_DOWN = {0.7252f, 0.8422f, 0.0990f, 0.0261f};
    constexpr NormalizedRect CONVERT = {0.1949f, 0.8913f, 0.6518f, 0.0867f};
    // game panel
    constexpr NormalizedRect ROUND_COUNTER = {0.3006f, 0.0415f, 0.2138f, 0.1046f};
    constexpr NormalizedRect COVERED_CARD = {0.1829f, 0.2431f, 0.1808f, 0.5600f};
    constexpr NormalizedRect OPEN_CARD = {0.4326f, 0.2415f, 0.1822f, 0.5662f};
    constexpr NormalizedRect RESULT = {0.7720f, 0.1053f, 0.2040f, 0.4373f};
    constexpr NormalizedRect HIGHER = {0.7956f, 0.6462f, 0.1801f, 0.1662f};
    constexpr NormalizedRect LOWER = {0.7956f, 0.8308f, 0.1801f, 0.1646f};
    // bet panel
    constexpr NormalizedRect TOKEN_VALUE = {0.0179f, 0.0504f, 0.0574f, 0.1637f};
    constexpr NormalizedRect SCRIP_VALUE = {0.0863f, 0.0504f, 0.0574f, 0.1637f};
    constexpr NormalizedRect TOKEN = {0.016f, 0.245f, 0.055f, 0.735f};
    constexpr NormalizedRect SCRIP = {0.081f, 0.245f, 0.055f, 0.735f};
    constexpr NormalizedRect MAKE_BET_PROMPT = {0.345f, 0.238f, 0.261f, 0.218f};
    constexpr NormalizedRect VALUE_1 = {0.267f, 0.424f, 0.071f, 0.276f};
    constexpr NormalizedRect VALUE_2 = {0.344f, 0.424f, 0.071f, 0.276f};
    constexpr NormalizedRect VALUE_3 = {0.421f, 0.424f, 0.071f, 0.276f};
    constexpr NormalizedRect VALUE_4 = {0.498f, 0.424f, 0.071f, 0.276f};
    constexpr NormalizedRect BET_BUTTON = {0.575f, 0.424f, 0.110f, 0.130f};
    constexpr NormalizedRect RESET_BUTTON = {0.575f, 0.570f, 0.110f, 0.130f};
    constexpr NormalizedRect BET_INT_1 = {0.8194f, 0.3806f, 0.0219f, 0.2310f};
    constexpr NormalizedRect BET_INT_2 = {0.8475f, 0.3806f, 0.0219f, 0.2310f};
    constexpr NormalizedRect BET_INT_3 = {0.8767f, 0.3806f, 0.0219f, 0.2310f};
    constexpr NormalizedRect BET_INT_4 = {0.9065f, 0.3806f, 0.0219f, 0.2310f};
    constexpr NormalizedRect BET_INT_5 = {0.9351f, 0.3806f, 0.0219f, 0.2310f};
    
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
/*Dead code?
void DrawMockupElement(SDL_Renderer* renderer, SDL_FRect parent, NormalizedRect layout, Uint8 r, Uint8 g, Uint8 b){
    SDL_FRect rect = GetElementRect(parent, layout);
    SDL_SetRenderDrawColor(renderer, r, g, b, 255);
    SDL_RenderFillRect(renderer, &rect);
}
*/

SDL_FRect ToScreenRect(NormalizedRect layout){
    return {layout.x * SCREEN_WIDTH, layout.y * SCREEN_HEIGHT, layout.width * SCREEN_WIDTH, layout.height * SCREEN_HEIGHT};
}

void RenderPayOffGroup(SidePanel* side_panel, SDL_Renderer* renderer)
{
    Button* buttons[] = {
        &side_panel->pay_off_1,
        &side_panel->pay_off_2,
        &side_panel->pay_off_3,
        &side_panel->pay_off_4,
        &side_panel->pay_off_5,
        &side_panel->pay_off_6
    };

    Sprite* sprite = side_panel->QuotaMeter;

    if (sprite == nullptr) return;

    // --------------------------------------------------
    // 1. Determine which frame to display
    // --------------------------------------------------

    int frame = 0;

    // Pressed buttons take priority
    for (int i = 0; i < 6; i++)
    {
        if (buttons[i]->state == ButtonState::PRESSED)
        {
            frame = i;
            break;
        }
    }

    // If nothing is pressed, check hover
    if (frame == 0)
    {
        for (int i = 0; i < 6; i++)
        {
            if (buttons[i]->state == ButtonState::HOVER)
            {
                frame = i;
                break;
            }
        }
    }
    float frame_width = static_cast<float>(sprite->width) / sprite->sprite_count_x;
    float frame_height = static_cast<float>(sprite->height);

    SDL_FRect src = {
        frame * frame_width,
        0.0f,
        frame_width,
        frame_height
    };

    SDL_FRect dest = side_panel->pay_off_rect;

    SDL_Texture* texture = sprite->texture;

    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_PIXELART);
    SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
    SDL_SetTextureColorMod(texture, 230, 230, 230);

    SDL_RenderTexture(renderer, texture, &src, &dest);
}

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

void RenderPanel(Panel* panel, SDL_Renderer* renderer){
    if(!panel->is_active || panel->sprite == nullptr) return;
    SDL_RenderTexture(renderer, panel->sprite->texture, nullptr, &panel->rect);
}

void InitializeSidePanel(SidePanel* side_panel, GameData* data, FontAtlas* font){
    side_panel->QuotaMeter = GetSprite(SPRITE_ID::quota_meter, data->spriteBuffer);
    SDL_FRect parent = side_panel->rect;
	side_panel-> quota_int_1.box = GetElementRect(parent, ElementLayout::QUOTA_INT_1);
    side_panel-> quota_int_2.box = GetElementRect(parent, ElementLayout::QUOTA_INT_2);
    side_panel-> quota_int_3.box = GetElementRect(parent, ElementLayout::QUOTA_INT_3);
    side_panel-> quota_int_4.box = GetElementRect(parent, ElementLayout::QUOTA_INT_4);
    side_panel-> quota_int_5.box = GetElementRect(parent, ElementLayout::QUOTA_INT_5);
    ValueBox_INIT(&side_panel->quota_int_1);
    ValueBox_INIT(&side_panel->quota_int_2);
    ValueBox_INIT(&side_panel->quota_int_3);
    ValueBox_INIT(&side_panel->quota_int_4);
    ValueBox_INIT(&side_panel->quota_int_5);

	SetupButton (&side_panel-> pay_off_1, ButtonType::QUOTA_1, data->spriteBuffer, GetElementRect(parent, ElementLayout::PAY_OFF_1), Alignment::Left);
    SetupButton (&side_panel-> pay_off_2, ButtonType::QUOTA_2, data->spriteBuffer, GetElementRect(parent, ElementLayout::PAY_OFF_2), Alignment::Left);
    SetupButton (&side_panel-> pay_off_3, ButtonType::QUOTA_3, data->spriteBuffer, GetElementRect(parent, ElementLayout::PAY_OFF_3), Alignment::Left);
    SetupButton (&side_panel-> pay_off_4, ButtonType::QUOTA_4, data->spriteBuffer, GetElementRect(parent, ElementLayout::PAY_OFF_4), Alignment::Left);
    SetupButton (&side_panel-> pay_off_5, ButtonType::QUOTA_5, data->spriteBuffer, GetElementRect(parent, ElementLayout::PAY_OFF_5), Alignment::Left);
    SetupButton (&side_panel-> pay_off_6, ButtonType::QUOTA_6, data->spriteBuffer, GetElementRect(parent, ElementLayout::PAY_OFF_6), Alignment::Left);

    side_panel-> pay_off_rect = GetElementRect(parent, ElementLayout::PAY_OFF_RECT);

    SetupButton (&side_panel-> coin_slot_button, ButtonType::COIN_SLOT, data->spriteBuffer, GetElementRect(parent, ElementLayout::COIN_SLOT), Alignment::Left);

    side_panel-> conversion_ratio.box = GetElementRect(parent, ElementLayout::CONVERSION_RATIO);
    side_panel-> token_convert.box = GetElementRect(parent, ElementLayout::TOKEN_CONVERT);
    side_panel-> scrip_convert.box = GetElementRect(parent, ElementLayout::SCRIP_CONVERT);

	SetupButton (&side_panel-> lucky_token_up, ButtonType::TOKEN_MORE, data->spriteBuffer, GetElementRect(parent, ElementLayout::TOKEN_UP), Alignment::Left);
	SetupButton (&side_panel-> lucky_token_down, ButtonType::TOKEN_LESS, data->spriteBuffer, GetElementRect(parent, ElementLayout::TOKEN_DOWN), Alignment::Left);
	SetupButton (&side_panel-> scrip_up, ButtonType::SCRIP_MORE, data->spriteBuffer, GetElementRect(parent, ElementLayout::SCRIP_UP), Alignment::Left);
	SetupButton (&side_panel-> scrip_down, ButtonType::SCRIP_LESS, data->spriteBuffer, GetElementRect(parent, ElementLayout::SCRIP_DOWN), Alignment::Left);
	SetupButton (&side_panel-> convert, ButtonType::CONVERT, data->spriteBuffer, GetElementRect(parent, ElementLayout::CONVERT), Alignment::Left);
}

void RenderSidePanel(SidePanel* side_panel, SDL_Renderer* renderer, GameData* data, FontAtlas* font, Camera* camera){
    if (!side_panel->is_active)return;

    //ValueBox_Display(&side_panel->quota_int_1, renderer, font, camera);
    //ValueBox_Display(&side_panel->quota_int_2, renderer, font, camera);
    //ValueBox_Display(&side_panel->quota_int_3, renderer, font, camera);
    //ValueBox_Display(&side_panel->quota_int_4, renderer, font, camera);
    //ValueBox_Display(&side_panel->quota_int_5, renderer, font, camera);

    RenderPayOffGroup(side_panel, renderer);    

    RenderButton (&side_panel-> coin_slot_button, false, renderer);

    ValueBox_Display(&side_panel->conversion_ratio, renderer, font, Colors::brown_1, camera);
    ValueBox_Display(&side_panel->token_convert, renderer, font, Colors::brown_1, camera);
    ValueBox_Display(&side_panel->scrip_convert, renderer, font, Colors::brown_1, camera);

    RenderButton (&side_panel-> lucky_token_up, false, renderer);
	RenderButton (&side_panel-> lucky_token_down, false, renderer);
	RenderButton (&side_panel-> scrip_up, false, renderer);
	RenderButton (&side_panel-> scrip_down, false, renderer);
	RenderButton (&side_panel-> convert,false, renderer);

    Button* sidePanelButtons [] = {
        &side_panel-> pay_off_1, 
        &side_panel-> pay_off_2, 
        &side_panel-> pay_off_3, 
        &side_panel-> pay_off_4, 
        &side_panel-> pay_off_5, 
        &side_panel-> pay_off_6, 
        &side_panel-> lucky_token_up, 
        &side_panel-> lucky_token_down, 
        &side_panel-> scrip_up, 
        &side_panel-> scrip_down, 
        &side_panel-> convert,
    };

    //for (int i = 0; i < 11; i++){
    //    RenderButton(sidePanelButtons[i], false, renderer);
    //};  THAT WILL MAKE PAY OFF BUTTONS TO APPEAR

    ValueBox* quota_boxes [] = {
        &side_panel-> quota_int_1,
        &side_panel-> quota_int_2,
        &side_panel-> quota_int_3,
        &side_panel-> quota_int_4,
        &side_panel-> quota_int_5,
    };

    for (int i = 0; i < 5; i++){
        ValueBox_Display(quota_boxes[i], renderer, font, Colors::brown_1, camera);
    };

    //DebugDrawButtons(sidePanelButtons, 11, renderer);

}

void InitializeGamePanel(GamePanel* game_panel, GameData* data, FontAtlas* font){

	game_panel-> round_counter_texture = GetSprite(SPRITE_ID::RoundCounter, data->spriteBuffer);
    game_panel-> covererd_card = GetSprite(SPRITE_ID::Back, data->spriteBuffer);
    game_panel-> open_card = GetSprite(SPRITE_ID::Card, data->spriteBuffer);
    game_panel-> result = GetSprite(SPRITE_ID::Result, data->spriteBuffer);

    SDL_FRect parent = game_panel->rect;

    game_panel->round_counter_icon_rect = GetElementRect(parent, ElementLayout::ROUND_COUNTER);
    game_panel->covererd_card_icon_rect = GetElementRect(parent, ElementLayout::COVERED_CARD);
    game_panel->open_card_icon_rect = GetElementRect(parent, ElementLayout::OPEN_CARD);
    game_panel->result_rect = GetElementRect(parent, ElementLayout::RESULT);

	SetupButton (&game_panel-> higher_button, ButtonType::HIGHER, data->spriteBuffer, GetElementRect(parent, ElementLayout::HIGHER), Alignment::Left);
	SetupButton (&game_panel-> lower_button, ButtonType::LOWER, data->spriteBuffer, GetElementRect(parent, ElementLayout::LOWER), Alignment::Left);
}

void RenderGamePanel(GamePanel* game_panel, SDL_Renderer* renderer, FontAtlas* font, Camera* camera){
    if (!game_panel->is_active)return;

    SDL_RenderTexture(renderer, game_panel->round_counter_texture->texture, nullptr, &game_panel->round_counter_icon_rect);
	SDL_RenderTexture(renderer, game_panel->covererd_card->texture, nullptr, &game_panel->covererd_card_icon_rect);
	SDL_RenderTexture(renderer, game_panel->open_card->texture, nullptr, &game_panel->open_card_icon_rect);
    SDL_RenderTexture(renderer, game_panel->result->texture, nullptr, &game_panel->result_rect);
	RenderButton (&game_panel-> higher_button, false, renderer);
	RenderButton (&game_panel-> lower_button, false, renderer);

    Button* gamePanelButtons [] = {
        &game_panel-> higher_button, 
        &game_panel-> lower_button,
    };

    //DebugDrawButtons(gamePanelButtons, 2, renderer);

}

void InitializeBetPanel(BetPanel* bet_panel, GameData* data, FontAtlas* font){
    //bet_panel->token_texture = GetSprite(SPRITE_ID::Apple, data->spriteBuffer);
    //bet_panel->scrip_texture = GetSprite(SPRITE_ID::Apple, data->spriteBuffer);
    bet_panel->prompt_bet_texture = GetSprite(SPRITE_ID::place_bet_text, data->spriteBuffer);

    SDL_FRect parent = bet_panel->rect;

    bet_panel-> token_icon_rect = GetElementRect(parent, ElementLayout::TOKEN);
    bet_panel-> scrip_icon_rect = GetElementRect(parent, ElementLayout::SCRIP);
    bet_panel-> prompt_bet_rect = GetElementRect(parent, ElementLayout::MAKE_BET_PROMPT);

	bet_panel-> token_value.box = GetElementRect(parent, ElementLayout::TOKEN_VALUE);
    bet_panel-> scrip_value.box = GetElementRect(parent, ElementLayout::SCRIP_VALUE);
    ValueBox_INIT(&bet_panel->token_value);
    ValueBox_INIT(&bet_panel->scrip_value);

    SetupButton (&bet_panel-> bet_scrip_button, ButtonType::CONFIRM_BET, data->spriteBuffer, GetElementRect(parent, ElementLayout::BET_BUTTON), Alignment::Left);
	SetupButton (&bet_panel-> reset_bet_button, ButtonType::RESET, data->spriteBuffer, GetElementRect(parent, ElementLayout::RESET_BUTTON),  Alignment::Left);
	SetupButton (&bet_panel-> value_1_button, ButtonType::BET_25, data->spriteBuffer, GetElementRect(parent, ElementLayout::VALUE_1), Alignment::Left);
	SetupButton (&bet_panel-> value_2_button, ButtonType::BET_50, data->spriteBuffer, GetElementRect(parent, ElementLayout::VALUE_2), Alignment::Left);
	SetupButton (&bet_panel-> value_3_button, ButtonType::BET_75, data->spriteBuffer, GetElementRect(parent, ElementLayout::VALUE_3), Alignment::Left);
	SetupButton (&bet_panel-> value_4_button, ButtonType::BET_100, data->spriteBuffer, GetElementRect(parent, ElementLayout::VALUE_4), Alignment::Left);

    bet_panel-> bet_int_1.box = GetElementRect(parent, ElementLayout::BET_INT_1);
    bet_panel-> bet_int_2.box = GetElementRect(parent, ElementLayout::BET_INT_2);
    bet_panel-> bet_int_3.box = GetElementRect(parent, ElementLayout::BET_INT_3);
    bet_panel-> bet_int_4.box = GetElementRect(parent, ElementLayout::BET_INT_4);
    bet_panel-> bet_int_5.box = GetElementRect(parent, ElementLayout::BET_INT_5);
    ValueBox_INIT(&bet_panel->bet_int_1);
    ValueBox_INIT(&bet_panel->bet_int_2);
    ValueBox_INIT(&bet_panel->bet_int_3);
    ValueBox_INIT(&bet_panel->bet_int_4);
    ValueBox_INIT(&bet_panel->bet_int_5);
}

void RenderBetPanel(BetPanel* bet_panel, SDL_Renderer* renderer, GameData* data, FontAtlas* font, Camera* camera){

    if (!bet_panel->is_active)return;
    
    //SDL_RenderTexture(renderer, bet_panel->token_texture->texture, nullptr, &bet_panel->token_icon_rect);
    //SDL_RenderTexture(renderer, bet_panel->scrip_texture->texture, nullptr, &bet_panel->scrip_icon_rect);
    SDL_RenderTexture(renderer, bet_panel->prompt_bet_texture->texture, nullptr, &bet_panel->prompt_bet_rect);

    ValueBox_Display(&bet_panel->token_value, renderer, font,  Colors::brown_1, camera);
    ValueBox_Display(&bet_panel->scrip_value, renderer, font, Colors::brown_1, camera);

    //RenderButton (&bet_panel-> bet_scrip_button, false, renderer);
	//RenderButton (&bet_panel-> reset_bet_button, false, renderer);
	//RenderButton (&bet_panel-> value_1_button, false, renderer);
	//RenderButton (&bet_panel-> value_2_button, false, renderer);
	//RenderButton (&bet_panel-> value_3_button, false, renderer);
	//RenderButton (&bet_panel-> value_4_button, false, renderer);

	//ValueBox_Display(&bet_panel->bet_int_1, renderer, font, camera);
    //ValueBox_Display(&bet_panel->bet_int_2, renderer, font, camera);
    //ValueBox_Display(&bet_panel->bet_int_3, renderer, font, camera);
    //ValueBox_Display(&bet_panel->bet_int_4, renderer, font, camera);
    //ValueBox_Display(&bet_panel->bet_int_5, renderer, font, camera);

    Button* betPanelButtons [] = {
        &bet_panel-> bet_scrip_button,
        &bet_panel-> reset_bet_button,
        &bet_panel-> value_1_button,
        &bet_panel-> value_2_button,
        &bet_panel-> value_3_button, 
        &bet_panel-> value_4_button,
    };

    for (int i = 0; i < 6; i++){
        RenderButton(betPanelButtons[i], false, renderer);
    };

    ValueBox* total_bet [] = {
        &bet_panel-> bet_int_1,
        &bet_panel-> bet_int_2,
        &bet_panel-> bet_int_3,
        &bet_panel-> bet_int_4,
        &bet_panel-> bet_int_5,
    };

    for (int i = 0; i < 5; i++){
        ValueBox_Display(total_bet[i], renderer, font, Colors::brown_2, camera);
    };

    //DebugDrawButtons(betPanelButtons, 6, renderer);
    
}




void InitializeLayout (MainPanel* main_panel, GameData* data){

    main_panel->type = PANEL_TYPE::MAIN_PANEL;
    main_panel->is_active = true;
    main_panel->sprite = GetSprite(SPRITE_ID::layoutTest, data->spriteBuffer);
    main_panel->rect = ToScreenRect(PanelLayouts::MAIN_PANEL);
    // SIDE PANEL BASE
    main_panel->sidePanel.type = PANEL_TYPE::SIDE_PANEL;
    main_panel->sidePanel.is_active = true;
    //main_panel->sidePanel.sprite = GetSprite(SPRITE_ID::Ground, data->spriteBuffer);
    main_panel->sidePanel.rect = ToScreenRect(PanelLayouts::SIDE_PANEL);
    //
    // GAME PANEL BASE
    main_panel->gamePanel.type = PANEL_TYPE::GAME_PANEL;
    main_panel->gamePanel.is_active = true;
    //main_panel->gamePanel.sprite = GetSprite(SPRITE_ID::Ground, data->spriteBuffer);
    main_panel->gamePanel.rect = ToScreenRect(PanelLayouts::GAME_PANEL);
    //
    // BET PANEL BASE
    main_panel->betPanel.type = PANEL_TYPE::BET_PANEL;
    main_panel->betPanel.is_active = true;
    //main_panel->betPanel.sprite = GetSprite(SPRITE_ID::Ground, data->spriteBuffer);
    main_panel->betPanel.rect = ToScreenRect(PanelLayouts::BET_PANEL);
    //

    InitializeSidePanel(&main_panel->sidePanel, data, &data->font);
    InitializeGamePanel(&main_panel->gamePanel, data, &data->font);
    InitializeBetPanel(&main_panel->betPanel, data, &data->font);
};

void RenderMainPanel(MainPanel* main_panel, SDL_Renderer* renderer, GameData* data, FontAtlas* font, Camera* camera){
    if (!main_panel->is_active) return;
    RenderPanel(main_panel, renderer);
    RenderPanel(&main_panel->sidePanel, renderer);
    RenderPanel(&main_panel->gamePanel, renderer);
    RenderPanel(&main_panel->betPanel, renderer);
    RenderSidePanel(&main_panel->sidePanel, renderer, data, font, camera);
    RenderGamePanel(&main_panel->gamePanel, renderer, font, camera);
    RenderBetPanel(&main_panel->betPanel, renderer, data, font, camera);
    
}