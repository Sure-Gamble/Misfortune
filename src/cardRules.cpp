// cardRules.cpp
#include "cardRules.h"
#include "gameState.h"
#include "imgui/imgui.h"
#include "panel.h"
#include "input.h"
#include "perkEffects.h"
#include "spriteLibrary.h"
#include "SDL3/SDL_scancode.h"
#include "SDL3/SDL_rect.h"
#include <string>

static const int MAX_DISCARDS = 3;     // antal kast (byten) per hand


static const int TRICK_BONUS = 25;     // scrip per vunnet stick, betalas i slutet av handen

void PlaceBet(GameData* data){
    if(data->tricksPlayed > 0) return;       // för sent, första sticket är redan spelat
    data->betLocked = true;
}

// Betalar ut handen: insatsen (dubbel vinst om du vann sista sticket), stickbonus och perkbonus.
void SettleHand(GameData* data){
    int bet = data->scripAmountBetted;
    if(data->lastTrickWon){
        int winnings = PerksOnHandWon(data, bet * 2);
        data->scripAmount += winnings;
    }
    else{
        data->scripAmount -= bet;
    }
    data->scripAmount += TRICK_BONUS * data->tricksWon;
    data->scripAmount += data->perkBonusThisHand;

    if(data->scripAmount < 0) data->scripAmount = 0;
    if(data->scripAmountBetted > data->scripAmount) data->scripAmountBetted = data->scripAmount;
}


// Delar ut fem kort var. Anroparen ska ha blandat leken och satt deckIndex.
void DealHands(GameData* data){
    for(int i = 0; i < data->HAND_SIZE; ++i){
        data->cardsInPlayersHand[i] = data->cards[data->deckIndex++];
        data->cardsInPlayersHand[i].has_been_played = false;
    }
    for(int i = 0; i < data->HAND_SIZE; ++i){
        data->cardsInOpponentsHand[i] = data->cards[data->deckIndex++];
        data->cardsInOpponentsHand[i].has_been_played = false;
    }
    data->playerChoice = 0;
    data->playersPlayedCard = 0;
    data->opponentsPlayedCard = 0;
    data->amountOfDiscards = 0;
    data->tricksPlayed = 0;
    data->opponentHasLead = false;
    data->betLocked = false;
    data->tricksWon = 0;
    data->lastTrickWon = false;
    data->perkBonusThisHand = 0;
}

bool HandsAreEmpty(const GameData* data){
    for(int i = 0; i < data->HAND_SIZE; ++i){
        if(!data->cardsInPlayersHand[i].has_been_played) return false;
    }
    return true;
}

// Motståndarens svar när spelaren leder, i kollegans prioritetsordning:
// samma färg (högre, lika, lägre), sedan annan färg (lägre, lika, högre). Returnerar -1 om inga kort finns kvar.
static int ChooseOpponentCard(const GameData* data, const Card& p){
    struct Pass { bool sameSuit; int rel; };           // rel: 1 = högre, 0 = lika, -1 = lägre
    static const Pass passes[6] = {
        {true, 1}, {true, 0}, {true, -1},
        {false, -1}, {false, 0}, {false, 1}
    };
    for(const Pass& pass : passes){
        for(int i = 0; i < data->HAND_SIZE; ++i){
            const Card& o = data->cardsInOpponentsHand[i];
            if(o.has_been_played) continue;
            if((o.suit == p.suit) != pass.sameSuit) continue;
            int rel = (o.rank > p.rank) - (o.rank < p.rank);
            if(rel == pass.rel) return i;
        }
    }
    return -1;
}

// Datorn leder med sitt högsta kort. Returnerar -1 om inga kort finns kvar.
static int ChooseOpponentLead(const GameData* data){
    int best = -1;
    for(int i = 0; i < data->HAND_SIZE; ++i){
        const Card& o = data->cardsInOpponentsHand[i];
        if(o.has_been_played) continue;
        if(best < 0 || o.rank > data->cardsInOpponentsHand[best].rank) best = i;
    }
    return best;
}

static bool PlayerHasSuit(const GameData* data, int suit){
    for(int i = 0; i < data->HAND_SIZE; ++i){
        const Card& c = data->cardsInPlayersHand[i];
        if(!c.has_been_played && c.suit == suit) return true;
    }
    return false;
}

static TrickOutcome DiscardOrPlay(GameData* data, bool play){
    TrickOutcome out;
    int idx = data->playerChoice - 1;
    if(idx < 0 || idx >= data->HAND_SIZE) return out;

    Card& chosen = data->cardsInPlayersHand[idx];
    if(chosen.has_been_played) return out;             // kortet är redan spelat

    if(play){
        Card answer;
        bool opponentLeads = data->opponentHasLead;

        if(opponentLeads){
            answer = data->opponentLeadCard;
            // Spelaren måste följa färg om hen kan. Ogiltigt val: inget händer, valet står kvar.
            if(chosen.suit != answer.suit && PlayerHasSuit(data, answer.suit)) return out;
        }
        else{
            int o = ChooseOpponentCard(data, chosen);
            if(o < 0) return out;                      // motståndaren har inga kort kvar
            answer = data->cardsInOpponentsHand[o];
            data->cardsInOpponentsHand[o].has_been_played = true;
        }

        data->playersPlayedCard   = chosen.cardImageNumber;
        data->opponentsPlayedCard = answer.cardImageNumber;
        out.playerCard   = chosen;
        out.opponentCard = answer;
        chosen.has_been_played = true;

        int playerRank = chosen.rank + PlayerRankBonus(data);
        if(playerRank > 14) playerRank = 14;                        // ess stannar på 14
        int opponentRank = answer.rank;
        bool sameSuit = (chosen.suit == answer.suit);

        if(opponentLeads){                             // datorn leder, spelaren följer
            if(sameSuit && playerRank > opponentRank) out.result = TrickResult::PLAYER_WINS;
            else                                      out.result = TrickResult::OPPONENT_WINS;
        }
        else{                                          // spelaren leder, datorn följer
            if(sameSuit && opponentRank > playerRank) out.result = TrickResult::OPPONENT_WINS;
            else                                      out.result = TrickResult::PLAYER_WINS;
        }

        data->tricksPlayed++;
        data->betLocked = true;                   // spelar du utan att trycka place_bet låses insatsen ändå
        data->opponentHasLead = false;

        // Vinner datorn leder den nästa stick och lägger ut sitt kort direkt.
        if(out.result == TrickResult::OPPONENT_WINS){
            int lead = ChooseOpponentLead(data);
            if(lead >= 0){
                data->cardsInOpponentsHand[lead].has_been_played = true;
                data->opponentLeadCard    = data->cardsInOpponentsHand[lead];
                data->opponentHasLead     = true;
                //data->playersPlayedCard   = 0;
                //data->opponentsPlayedCard = data->opponentLeadCard.cardImageNumber;
            }
        }
    }
    else{
        // Kast: max 3, och bara innan första sticket.
         if(data->betLocked || data->tricksPlayed > 0 || data->amountOfDiscards >= MAX_DISCARDS) return out;
        if(data->deckIndex + 2 > data->DECK_SIZE) return out;      // leken är slut

        chosen = data->cards[data->deckIndex++];                   // spelaren byter kortet
        chosen.has_been_played = false;

        int lowest = -1;                                           // motståndaren kastar sitt lägsta kort
        for(int i = 0; i < data->HAND_SIZE; ++i){
            const Card& o = data->cardsInOpponentsHand[i];
            if(!o.has_been_played && (lowest < 0 || o.rank < data->cardsInOpponentsHand[lowest].rank)) lowest = i;
        }
        if(lowest >= 0){
            data->cardsInOpponentsHand[lowest] = data->cards[data->deckIndex++];
            data->cardsInOpponentsHand[lowest].has_been_played = false;
        }
        data->amountOfDiscards++;
    }

    data->playerChoice = 0;
    return out;
}






TrickOutcome HandleCardInput(GameData* data, float mx, float my, bool mousePressedNow){
    TrickOutcome out;
    if(data->timeToGoToTheShop) return out;            // tangent 1-3 används också i butiken

    bool p = KeyPressed(&data->input, SDL_SCANCODE_P);
    bool d = KeyPressed(&data->input, SDL_SCANCODE_D);
    SDL_FRect playerCardRects[5] = {
        data->mainPanel->player_1_rect,
        data->mainPanel->player_2_rect,
        data->mainPanel->player_3_rect,
        data->mainPanel->player_4_rect,
        data->mainPanel->player_5_rect
    };

    

    if(data->playerChoice > 0){
        if(p && !d)      out = DiscardOrPlay(data, true);
        else if(d && !p) out = DiscardOrPlay(data, false);
    }

    static const SDL_Scancode keys[5] = { SDL_SCANCODE_1, SDL_SCANCODE_2, SDL_SCANCODE_3, SDL_SCANCODE_4, SDL_SCANCODE_5 };
    for(int i = 0; i < 5; ++i){
        if(KeyPressed(&data->input, keys[i])) data->playerChoice = i + 1;
    }
    
        // Klick på ett kort väljer det, precis som tangent 1-5
    if(mousePressedNow){
        for(int i = data->HAND_SIZE - 1; i >= 0; --i){
            if(data->cardsInPlayersHand[i].has_been_played) continue;
            SDL_FRect r = GetPlayerCardRect(data, i);
            float lift = r.h * 0.15f;                   // inkludera ytan som kortet lyfts upp i
            if(mx >= r.x && mx <= r.x + r.w && my >= r.y - lift && my <= r.y + r.h){
                data->playerChoice = i + 1;
                break;
            }
        }
    }
    return out;
}


SDL_FRect GetPlayerCardRect(const GameData* data, int i){
    if(data->mainPanel == nullptr) return SDL_FRect{0, 0, 0, 0};
    const MainPanel* p = data->mainPanel;
    switch(i){
        case 0: return p->player_1_rect;
        case 1: return p->player_2_rect;
        case 2: return p->player_3_rect;
        case 3: return p->player_4_rect;
        case 4: return p->player_5_rect;
    }
    return SDL_FRect{0, 0, 0, 0};
}

// Motståndaren i duellen är tills vidare cpu 1
static SDL_FRect GetOpponentCardRect(const GameData* data, int i){
    if(data->mainPanel == nullptr) return SDL_FRect{0, 0, 0, 0};
    const MainPanel* p = data->mainPanel;
    switch(i){
        case 0: return p->cpu_2_1_rect;
        case 1: return p->cpu_2_2_rect;
        case 2: return p->cpu_2_3_rect;
        case 3: return p->cpu_2_4_rect;
        case 4: return p->cpu_2_5_rect;
    }
    return SDL_FRect{0, 0, 0, 0};
}


void DrawHands(GameData* data, SDL_Renderer* renderer){
    if(data->mainPanel == nullptr) return;
    const bool SHOW_OPPONENTS_CARDS = false;            // false = motståndarens kort ritas med baksidan

    for(int i = 0; i < data->HAND_SIZE; ++i){                       // motståndarens hand
        const Card& c = data->cardsInOpponentsHand[i];
        if(c.has_been_played) continue;
        SDL_FRect r = GetOpponentCardRect(data, i);
        SPRITE_ID id = SHOW_OPPONENTS_CARDS ? (SPRITE_ID)c.cardImageNumber : SPRITE_ID::Back;
        SDL_RenderTexture(renderer, GetSprite(id, data->spriteBuffer)->texture, NULL, &r);
    }

    for(int i = 0; i < data->HAND_SIZE; ++i){                       // spelarens hand
        const Card& c = data->cardsInPlayersHand[i];
        if(c.has_been_played) continue;
        SDL_FRect r = GetPlayerCardRect(data, i);
        if(data->playerChoice == i + 1) r.y -= r.h * 0.15f;         // valt kort lyfts
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)c.cardImageNumber, data->spriteBuffer)->texture, NULL, &r);
    }

    if(data->playersPlayedCard > 0){                                // spelade kort
        SDL_FRect r = data->mainPanel->player_show_rect;
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)data->playersPlayedCard, data->spriteBuffer)->texture, NULL, &r);
    }
    if(data->opponentsPlayedCard > 0){
        SDL_FRect r = data->mainPanel->cpu_2_show_rect;
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)data->opponentsPlayedCard, data->spriteBuffer)->texture, NULL, &r);
    }
}

/*
void DrawHands(GameData* data, SDL_Renderer* renderer) {
    if (data == nullptr || data->mainPanel == nullptr) return;

    MainPanel* panel = data->mainPanel;

    // CPU 1
    Card* cpu1_hand[] = {
        &data->cpu1_hand.cards[0],
        &data->cpu1_hand.cards[1],
        &data->cpu1_hand.cards[2],
        &data->cpu1_hand.cards[3],
        &data->cpu1_hand.cards[4]
    };

    Sprite* cpu1_sprites[] = {
        panel->cpu_1_1, panel->cpu_1_2, panel->cpu_1_3,
        panel->cpu_1_4, panel->cpu_1_5
    };

    SDL_FRect* cpu1_rects[] = {
        &panel->cpu_1_1_rect, &panel->cpu_1_2_rect,
        &panel->cpu_1_3_rect, &panel->cpu_1_4_rect,
        &panel->cpu_1_5_rect
    };

    // CPU 2
    Card* cpu2_hand[] = {
        &data->cpu2_hand.cards[0],
        &data->cpu2_hand.cards[1],
        &data->cpu2_hand.cards[2],
        &data->cpu2_hand.cards[3],
        &data->cpu2_hand.cards[4]
    };

    Sprite* cpu2_sprites[] = {
        panel->cpu_2_1, panel->cpu_2_2, panel->cpu_2_3,
        panel->cpu_2_4, panel->cpu_2_5
    };

    SDL_FRect* cpu2_rects[] = {
        &panel->cpu_2_1_rect, &panel->cpu_2_2_rect,
        &panel->cpu_2_3_rect, &panel->cpu_2_4_rect,
        &panel->cpu_2_5_rect
    };

    // CPU 3
    Card* cpu3_hand[] = {
        &data->cpu3_hand.cards[0],
        &data->cpu3_hand.cards[1],
        &data->cpu3_hand.cards[2],
        &data->cpu3_hand.cards[3],
        &data->cpu3_hand.cards[4]
    };

    Sprite* cpu3_sprites[] = {
        panel->cpu_3_1, panel->cpu_3_2, panel->cpu_3_3,
        panel->cpu_3_4, panel->cpu_3_5
    };

    SDL_FRect* cpu3_rects[] = {
        &panel->cpu_3_1_rect, &panel->cpu_3_2_rect,
        &panel->cpu_3_3_rect, &panel->cpu_3_4_rect,
        &panel->cpu_3_5_rect
    };

    // Player
    Card* player_hand[] = {
        &data->player_hand.cards[0],
        &data->player_hand.cards[1],
        &data->player_hand.cards[2],
        &data->player_hand.cards[3],
        &data->player_hand.cards[4]
    };

    Sprite* player_sprites[] = {
        panel->player_1, panel->player_2, panel->player_3,
        panel->player_4, panel->player_5
    };

    SDL_FRect* player_rects[] = {
        &panel->player_1_rect, &panel->player_2_rect,
        &panel->player_3_rect, &panel->player_4_rect,
        &panel->player_5_rect
    };

    for (int i = 0; i < 5; ++i) {
        cpu1_sprites[i] = GetSprite(
            (SPRITE_ID)cpu1_hand[i]->cardImageNumber,
            data->spriteBuffer
        );

        SDL_RenderTextureRotated(
            renderer,
            cpu1_sprites[i]->texture,
            nullptr,
            cpu1_rects[i],
            90.0,
            nullptr,
            SDL_FLIP_NONE
        );

        cpu2_sprites[i] = GetSprite(
            (SPRITE_ID)cpu2_hand[i]->cardImageNumber,
            data->spriteBuffer
        );

        SDL_RenderTexture(
            renderer,
            cpu2_sprites[i]->texture,
            nullptr,
            cpu2_rects[i]
        );

        cpu3_sprites[i] = GetSprite(
            (SPRITE_ID)cpu3_hand[i]->cardImageNumber,
            data->spriteBuffer
        );

        SDL_RenderTextureRotated(
            renderer,
            cpu3_sprites[i]->texture,
            nullptr,
            cpu3_rects[i],
            90.0,
            nullptr,
            SDL_FLIP_NONE
        );

        player_sprites[i] = GetSprite(
            (SPRITE_ID)player_hand[i]->cardImageNumber,
            data->spriteBuffer
        );

        SDL_RenderTexture(
            renderer,
            player_sprites[i]->texture,
            nullptr,
            player_rects[i]
        );
    }
}
*/
/*
// Ritar händerna i spelpanelens yta, så att layouten följer panelen.
void DrawHands(GameData* data, SDL_Renderer* renderer){
    if(data->mainPanel == nullptr) return;
    const bool SHOW_OPPONENTS_CARDS = true;            // false = motståndarens kort ritas med baksidan


    SDL_FRect area = data->mainPanel->gamePanel.rect;
    float cardW   = area.w * 0.10f;                    // kortbredd, 10 % av spelpanelen
    float cardH   = cardW * 4.0f / 3.0f;               // kortformat 3:4
    float gap     = cardW * 0.20f;
    float handW   = data->HAND_SIZE * cardW + (data->HAND_SIZE - 1) * gap;
    float startX  = area.x + (area.w - handW) / 2.0f;
    float topY    = area.y + area.h * 0.05f;
    float bottomY = area.y + area.h - cardH - area.h * 0.05f;
    float midY    = area.y + (area.h - cardH) / 2.0f;
    float centerX = area.x + area.w / 2.0f;

    for(int i = 0; i < data->HAND_SIZE; ++i){                       // motståndarens hand, uppe
        const Card& c = data->cardsInOpponentsHand[i];
        if(c.has_been_played) continue;
        SDL_FRect r { startX + i * (cardW + gap), topY, cardW, cardH };
        SPRITE_ID id = SHOW_OPPONENTS_CARDS ? (SPRITE_ID)c.cardImageNumber : SPRITE_ID::Back;
        SDL_RenderTexture(renderer, GetSprite(id, data->spriteBuffer)->texture, NULL, &r);
    }

    for(int i = 0; i < data->HAND_SIZE; ++i){                       // spelarens hand, nere
        const Card& c = data->cardsInPlayersHand[i];
        if(c.has_been_played) continue;
        SDL_FRect r = GetPlayerCardRect(data, i);
        if(data->playerChoice == i + 1) r.y -= cardH * 0.15f;       // valt kort lyfts
       SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)c.cardImageNumber, data->spriteBuffer)->texture, NULL, &r);
    }

    if(data->playersPlayedCard > 0){                                // spelade kort i mitten
        SDL_FRect r { centerX - cardW - gap, midY, cardW, cardH };
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)data->playersPlayedCard, data->spriteBuffer)->texture, NULL, &r);
    }
    if(data->opponentsPlayedCard > 0){
        SDL_FRect r { centerX + gap, midY, cardW, cardH };
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)data->opponentsPlayedCard, data->spriteBuffer)->texture, NULL, &r);
    }

}
*/