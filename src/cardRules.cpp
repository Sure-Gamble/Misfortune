// cardRules.cpp
//261228
#include "cardRules.h"
#include "gameState.h"
#include "imgui/imgui.h"
#include "panel.h"
#include "input.h"
#include "perkEffects.h"
#include "spriteLibrary.h"
#include "SDL3/SDL_mouse.h"
#include "SDL3/SDL_scancode.h"
#include "SDL3/SDL_rect.h"
#include <string>

static const int MAX_DISCARDS = 3;     // antal kast (byten) per hand

static const float DEAL_INTERVAL_SECONDS = 0.08f;   // tid mellan två utdelade kort
static const float DEAL_FLIGHT_SECONDS   = 0.5f;    // så länge är ett kort på väg
static const float DEAL_START_DELAY      = 0.3f;    // väntar så att högen hinner glida på plats

static const float DISCARD_FLIGHT_SECONDS = 0.4f;   // flygtid vid kast
static const float DISCARD_STEP_SECONDS   = 0.1f;   // tid mellan spelarens och varje motståndares kast
static const float DISCARD_TURN_SECONDS = 0.45f;   // tid mellan spelarens och varje motståndares kast
static const float PLAY_FLIGHT_SECONDS    = 0.4f;   // flygtid för utspelat kort
static const float WIGGLE_SECONDS = 0.2f;    // hur länge wigglen varar
static const float WIGGLE_DEGREES = 20.0f;   // största utslaget åt vardera hållet

static SDL_FRect GetOpponentCardRect(const GameData* data, int opp, int i);   // definieras längre ner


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



static void ClearFlights(GameData* data){
    for(int i = 0; i < MAX_FLYING_CARDS; ++i) data->flyingCards[i].active = false;
}

static void StartFlight(GameData* data, int kind, int spriteID, SDL_FRect from, SDL_FRect to, float delay, float duration, float angleFrom, float angleTo, int owner, int slot){
    for(int i = 0; i < MAX_FLYING_CARDS; ++i){
        FlyingCard& f = data->flyingCards[i];
        if(f.active) continue;
        f.active    = true;
        f.kind      = kind;
        f.spriteID  = spriteID;
        f.from      = from;
        f.to        = to;
        f.delay     = delay;
        f.t         = 0.0f;
        f.duration  = duration;
        f.angleFrom = angleFrom;
        f.angleTo   = angleTo;
        f.owner     = owner;
        f.slot      = slot;
        return;
    }
}


// Översta kortet i dealer-högen, där nya kort lämnar högen.
static SDL_FRect TopOfDeckRect(const GameData* data){
    SDL_FRect r = data->deckRect;
    r.x += 2 * 3.0f;
    r.y -= 2 * 3.0f;
    return r;
}

// Ett kast: det gamla kortet flyger till discard-högen, ett nytt kommer från dealer-högen.
static void StartDiscardFlights(GameData* data, int owner, int slot, int oldSpriteID, SDL_FRect handRect, float delay){
    float handAngle = (owner >= 1) ? 90.0f : 0.0f;        // sidospelarnas kort ligger roterade
    if(owner < 0) data->playerCardVisible[slot] = false;
    else          data->opponentCardVisible[owner][slot] = false;
    StartFlight(data, FLIGHT_TO_DISCARD, oldSpriteID, handRect, data->mainPanel->deckBox.discard_pile_rect,
                delay, DISCARD_FLIGHT_SECONDS, handAngle, 0.0f, owner, -1);
    StartFlight(data, FLIGHT_TO_HAND, (int)SPRITE_ID::Back, TopOfDeckRect(data), handRect,
                delay + 0.15f, DISCARD_FLIGHT_SECONDS, 0.0f, handAngle, owner, slot);
}


// Ett kort åt gången, medsols: spelaren (nere), motståndare 1 (vänster), 0 (uppe), 2 (höger)
static void StartDealAnimation(GameData* data){
    ClearFlights(data);
    for(int i = 0; i < data->HAND_SIZE; ++i) data->playerCardVisible[i] = false;
    for(int o = 0; o < MAX_OPPONENTS; ++o){
        for(int i = 0; i < data->HAND_SIZE; ++i) data->opponentCardVisible[o][i] = false;
    }

    if(data->mainPanel == nullptr){                      // ingen layout än: visa korten direkt
        for(int i = 0; i < data->HAND_SIZE; ++i) data->playerCardVisible[i] = true;
        for(int o = 0; o < MAX_OPPONENTS; ++o){
            for(int i = 0; i < data->HAND_SIZE; ++i) data->opponentCardVisible[o][i] = true;
        }
        data->dealing = false;
        return;
    }

    SDL_FRect deck = data->mainPanel->deckBox.deck_dealing_rect;
    deck.x += 2 * 3.0f;      // samma förskjutning som översta kortet i högen (k = 2)
    deck.y -= 2 * 3.0f;



    static const int seatOrder[4] = { -1, 1, 0, 2 };     // -1 = spelaren
    float delay = DEAL_START_DELAY;
    for(int i = 0; i < data->HAND_SIZE; ++i){
        for(int s = 0; s < 4; ++s){
            int seat = seatOrder[s];
            if(seat >= data->opponentCount) continue;    // motståndare som inte är med
            if(seat < 0){
                StartFlight(data, FLIGHT_TO_HAND, (int)SPRITE_ID::Back, deck, GetPlayerCardRect(data, i), delay, DEAL_FLIGHT_SECONDS, 0.0f, 0.0f, -1, i);
            }
            else{
                float angle = (seat == 0) ? 0.0f : 90.0f;
                StartFlight(data, FLIGHT_TO_HAND, (int)SPRITE_ID::Back, deck, GetOpponentCardRect(data, seat, i), delay, DEAL_FLIGHT_SECONDS, 0.0f, angle, seat, i);
            }
            delay += DEAL_INTERVAL_SECONDS;
        }
    }
    data->dealing = true;
}

bool CardsAreMoving(const GameData* data){
    for(int i = 0; i < MAX_FLYING_CARDS; ++i){
        if(data->flyingCards[i].active) return true;
    }
    return false;
}




void UpdateCardAnimations(GameData* data, float dt){

    if(data->wiggleTimer > 0.0f) data->wiggleTimer -= dt;
    if(data->wigglePending && !CardsAreMoving(data)){          // alla kort har landat: starta wigglen
        data->wigglePending = false;
        data->wiggleTimer   = WIGGLE_SECONDS;
        data->wiggleSeat    = data->lastTrickWinner;
    }

    for(int i = 0; i < MAX_FLYING_CARDS; ++i){
        FlyingCard& f = data->flyingCards[i];
        if(!f.active) continue;
        if(f.delay > 0.0f){
            f.delay -= dt;
            if(f.delay <= 0.0f && f.kind == FLIGHT_TO_HAND) f.from = TopOfDeckRect(data);   // startar från högens verkliga läge
            continue;
        }
        f.t += dt / f.duration;
        if(f.t >= 1.0f){
            f.active = false;
            if(f.kind == FLIGHT_TO_HAND){
                if(f.slot >= 0){
                    if(f.owner < 0) data->playerCardVisible[f.slot] = true;
                    else            data->opponentCardVisible[f.owner][f.slot] = true;
                }
            }
            else if(f.kind == FLIGHT_TO_DISCARD){
                data->discardPileCount++;
                data->discardPileTop = f.spriteID;
            }
            else if(f.kind == FLIGHT_TO_TRICK){
                data->trickPileCount[f.slot]++;
                data->trickPileTop[f.slot] = (f.owner == 1) ? f.spriteID : (int)SPRITE_ID::Back;   // owner 1 = lägg framsidan upp
            }
            else{
                if(f.owner < 0) data->playerPlayedVisible = true;
                else            data->opponentPlayedVisible[f.owner] = true;
            }            
        }
    }
    if(data->dealing && !CardsAreMoving(data)) data->dealing = false;
}

// cardRules.cpp (ersätter UpdateDeckPile)
void UpdateDeckPile(GameData* data, float dt){
    if(data->mainPanel == nullptr) return;
    const DeckBox* d = &data->mainPanel->deckBox;

    SDL_FRect deckTarget    = d->deck_inactive_rect;              // nere, utanför bordet
    SDL_FRect discardTarget = d->deck_inactive_rect;
    if(data->dealing) deckTarget = d->deck_dealing_rect;          // mitten under utdelningen
    else{
        GameplayPhase p = GetGameplayPhase(data);
        if(p == GameplayPhase::DISCARD || p == GameplayPhase::BET){
            deckTarget    = d->deck_discardfase_rect;
            discardTarget = d->discard_pile_rect;
        }
    }

    float k = dt * 8.0f;                                          // glidhastighet, större = snabbare
    if(k > 1.0f) k = 1.0f;
    data->deckRect.x += (deckTarget.x - data->deckRect.x) * k;
    data->deckRect.y += (deckTarget.y - data->deckRect.y) * k;
    data->deckRect.w += (deckTarget.w - data->deckRect.w) * k;
    data->deckRect.h += (deckTarget.h - data->deckRect.h) * k;

    data->discardRect.x += (discardTarget.x - data->discardRect.x) * k;
    data->discardRect.y += (discardTarget.y - data->discardRect.y) * k;
    data->discardRect.w += (discardTarget.w - data->discardRect.w) * k;
    data->discardRect.h += (discardTarget.h - data->discardRect.h) * k;
}






// Delar ut fem kort var. Anroparen ska ha blandat leken och satt deckIndex.
void DealHands(GameData* data){
    data->opponentCount = data->opponentCountNext;
    for(int i = 0; i < data->HAND_SIZE; ++i){
        data->cardsInPlayersHand[i] = data->cards[data->deckIndex++];
        data->cardsInPlayersHand[i].has_been_played = false;
    }
    for(int o = 0; o < data->opponentCount; ++o){
        for(int i = 0; i < data->HAND_SIZE; ++i){
            data->cardsInOpponentsHand[o][i] = data->cards[data->deckIndex++];
            data->cardsInOpponentsHand[o][i].has_been_played = false;
        }
    }
    data->playerChoice = 0;
    data->playersPlayedCard = 0;
    for(int o = 0; o < MAX_OPPONENTS; ++o) data->opponentsPlayedCard[o] = 0;
    data->amountOfDiscards = 0;
    data->tricksPlayed = 0;
    data->opponentHasLead = false;
    data->opponentLeader = 0;
    data->betLocked = false;
    data->tricksWon = 0;
    data->lastTrickWon = false;
    data->perkBonusThisHand = 0;
    data->lastTrickWinner = -1;
    data->playerPlayedVisible = true;
    for(int o = 0; o < MAX_OPPONENTS; ++o) data->opponentPlayedVisible[o] = true;
    data->opponentLeadSlot = 0;
    data->discardPileCount = 0;
    data->discardPileTop = 0;
    data->wiggleTimer   = 0.0f;
    data->wiggleSeat    = -1;
    data->wigglePending = false;
    data->opponentLeadWaiting = false;
    for(int s = 0; s < 5; ++s){
        data->trickPileCount[s] = 0;
        data->trickPileTop[s]   = 0;
    }
    StartDealAnimation(data);
}

// Byter antal motståndare. Delar ut en ny hand direkt om leken räcker, annars gäller det från nästa hand.
void SetOpponentCount(GameData* data, int n){
    if(n < 1) n = 1;
    if(n > MAX_OPPONENTS) n = MAX_OPPONENTS;
    data->opponentCountNext = n;
    int needed = (data->HAND_SIZE + 3) * (1 + n);               // händer plus 3 kast var
    if(data->deckIndex + needed <= data->DECK_SIZE) DealHands(data);
}


// Platsen för stickhög 0-4
static SDL_FRect GetTrickPileRect(const GameData* data, int i){
    if(data->mainPanel == nullptr) return SDL_FRect{0, 0, 0, 0};
    const auto& w = data->mainPanel->wonHands;
    switch(i){
        case 0: return w.won_1_rect;
        case 1: return w.won_2_rect;
        case 2: return w.won_3_rect;
        case 3: return w.won_4_rect;
        case 4: return w.won_5_rect;
    }
    return SDL_FRect{0, 0, 0, 0};
}

// Flyttar korten som ligger på bordet till stickets hög. Ligger ditt kort överst med framsidan upp om du vann.
static void CollectTrick(GameData* data){
    if(data->mainPanel == nullptr) return;
    int slot = data->tricksPlayed - 1;                    // stick 1 hamnar i hög 0
    if(slot < 0 || slot >= 5) return;
    SDL_FRect to = GetTrickPileRect(data, slot);
    bool playerWon = (data->lastTrickWinner < 0);

    float d = 0.0f;
    for(int o = 0; o < data->opponentCount; ++o){
        if(data->opponentsPlayedCard[o] <= 0) continue;
        StartFlight(data, FLIGHT_TO_TRICK, data->opponentsPlayedCard[o], GetOpponentShowRect(data, o), to,
                    d, PLAY_FLIGHT_SECONDS, 0.0f, 0.0f, 0, slot);
        d += DEAL_INTERVAL_SECONDS;
    }
    if(data->playersPlayedCard > 0){                       // ditt kort flyger sist, så det hamnar överst
        StartFlight(data, FLIGHT_TO_TRICK, data->playersPlayedCard, data->mainPanel->player_show_rect, to,
                    d, PLAY_FLIGHT_SECONDS, 0.0f, 0.0f, playerWon ? 1 : 0, slot);
    }
}

// Samlar sista sticket när handen är slut och tömmer bordet så att korten inte ritas dubbelt.
void CollectLastTrick(GameData* data){
    CollectTrick(data);                                  // flygningarna kopierar kortens bild, så vi kan nollställa direkt
    data->playersPlayedCard   = 0;
    data->playerPlayedVisible = false;
    for(int o = 0; o < data->opponentCount; ++o){
        data->opponentsPlayedCard[o]   = 0;
        data->opponentPlayedVisible[o] = false;
    }
    data->wigglePending = false;
    data->wiggleTimer   = 0.0f;
}


void ClearTable(GameData* data){
    CollectTrick(data);
    data->playersPlayedCard = 0;
    data->wiggleTimer   = 0.0f;
    data->wigglePending = false;
    for(int o = 0; o < MAX_OPPONENTS; ++o) data->opponentsPlayedCard[o] = 0;
    if(data->opponentHasLead){
        data->opponentLeadWaiting = false;
        int w = data->opponentLeader;
        data->opponentsPlayedCard[w] = data->opponentLeadCard.cardImageNumber;
        if(data->mainPanel != nullptr){
            data->opponentPlayedVisible[w] = false;
            StartFlight(data, FLIGHT_TO_TABLE, data->opponentLeadCard.cardImageNumber,
                        GetOpponentCardRect(data, w, data->opponentLeadSlot), GetOpponentShowRect(data, w),
                        0.0f, PLAY_FLIGHT_SECONDS, (w == 0) ? 0.0f : 90.0f, 0.0f, w, -1);
        }
    }
}

/*

    if(data->opponentHasLead){
        int w = data->opponentLeader;
        data->opponentsPlayedCard[w] = data->opponentLeadCard.cardImageNumber;
        if(data->mainPanel != nullptr){
            data->opponentPlayedVisible[w] = false;
            StartFlight(data, FLIGHT_TO_TABLE, data->opponentLeadCard.cardImageNumber,
                        GetOpponentCardRect(data, w, data->opponentLeadSlot), GetOpponentShowRect(data, w),
                        0.0f, PLAY_FLIGHT_SECONDS, (w == 0) ? 0.0f : 90.0f, 0.0f, w, -1);
        }
    }
}

*/


bool HandsAreEmpty(const GameData* data){
    for(int i = 0; i < data->HAND_SIZE; ++i){
        if(!data->cardsInPlayersHand[i].has_been_played) return false;
    }
    return true;
}


// Vilken fas handen är i. Räknas ut från spelets tillstånd.
GameplayPhase GetGameplayPhase(const GameData* data){
    if(HandsAreEmpty(data)) return GameplayPhase::RESOLVE;
    if(data->betLocked || data->tricksPlayed > 0) return GameplayPhase::PLAY;
    if(data->amountOfDiscards < MAX_DISCARDS) return GameplayPhase::DISCARD;
    return GameplayPhase::BET;
}


// Motståndare o svarar på ledarkortet p. Samma färg (högre, lika, lägre), sedan annan färg (lägre, lika, högre).
static int ChooseOpponentCard(const GameData* data, int opp, const Card& p){
    struct Pass { bool sameSuit; int rel; };
    static const Pass passes[6] = {
        {true, 1}, {true, 0}, {true, -1},
        {false, -1}, {false, 0}, {false, 1}
    };
    for(const Pass& pass : passes){
        for(int i = 0; i < data->HAND_SIZE; ++i){
            const Card& o = data->cardsInOpponentsHand[opp][i];
            if(o.has_been_played) continue;
            if((o.suit == p.suit) != pass.sameSuit) continue;
            int rel = (o.rank > p.rank) - (o.rank < p.rank);
            if(rel == pass.rel) return i;
        }
    }
    return -1;
}

// Motståndare opp leder med sitt högsta kort.
static int ChooseOpponentLead(const GameData* data, int opp){
    int best = -1;
    for(int i = 0; i < data->HAND_SIZE; ++i){
        const Card& o = data->cardsInOpponentsHand[opp][i];
        if(o.has_been_played) continue;
        if(best < 0 || o.rank > data->cardsInOpponentsHand[opp][best].rank) best = i;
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
    if(chosen.has_been_played) return out;

    int n = data->opponentCount;

    if(play){
        bool opponentLeads = data->opponentHasLead;
        Card leadCard = opponentLeads ? data->opponentLeadCard : chosen;

        // Spelaren måste följa färg om hen kan. Ogiltigt val: inget händer.
        if(opponentLeads && chosen.suit != leadCard.suit && PlayerHasSuit(data, leadCard.suit)) return out;

        // Alla andra motståndare väljer kort. Hittar någon inget avbryts innan något ändrats.
        int pick[MAX_OPPONENTS];
        for(int o = 0; o < n; ++o){
            pick[o] = -1;
            if(opponentLeads && o == data->opponentLeader) continue;   // ledaren ligger redan ute
            pick[o] = ChooseOpponentCard(data, o, leadCard);
            if(pick[o] < 0) return out;
        }

        Card played[MAX_OPPONENTS];
        for(int o = 0; o < n; ++o){
            if(pick[o] >= 0){
                played[o] = data->cardsInOpponentsHand[o][pick[o]];
                data->cardsInOpponentsHand[o][pick[o]].has_been_played = true;
            }
            else played[o] = data->opponentLeadCard;
        }

        // Vem vinner? Plats 0 = spelaren, 1+o = motståndare o. Högst rank i ledarens färg, lika går till den som ledde.
        int playerRank = chosen.rank + PlayerRankBonus(data);
        if(playerRank > 14) playerRank = 14;
        int bestSeat, bestRank;
        if(opponentLeads){ bestSeat = 1 + data->opponentLeader; bestRank = leadCard.rank; }
        else             { bestSeat = 0;                         bestRank = playerRank; }
        if(chosen.suit == leadCard.suit && playerRank > bestRank){ bestSeat = 0; bestRank = playerRank; }
        for(int o = 0; o < n; ++o){
            if(played[o].suit == leadCard.suit && played[o].rank > bestRank){ bestSeat = 1 + o; bestRank = played[o].rank; }
        }

        data->lastTrickWinner = bestSeat - 1;      // -1 = spelaren, annars motståndarens nummer
        data->wigglePending = true;

        data->playersPlayedCard = chosen.cardImageNumber;
        for(int o = 0; o < n; ++o) data->opponentsPlayedCard[o] = played[o].cardImageNumber;

            {
            SDL_FRect pr = GetPlayerCardRect(data, idx);
            pr.y -= pr.h * 0.15f;                                  // kortet är lyft när det är valt
            data->playerPlayedVisible = false;
            StartFlight(data, FLIGHT_TO_TABLE, chosen.cardImageNumber, pr, data->mainPanel->player_show_rect,
                        0.0f, PLAY_FLIGHT_SECONDS, 0.0f, 0.0f, -1, -1);
            float d = 0.15f;
            for(int o = 0; o < n; ++o){
                if(pick[o] < 0) continue;                          // ledaren ligger redan ute
                data->opponentPlayedVisible[o] = false;
                StartFlight(data, FLIGHT_TO_TABLE, played[o].cardImageNumber,
                            GetOpponentCardRect(data, o, pick[o]), GetOpponentShowRect(data, o),
                            d, PLAY_FLIGHT_SECONDS, (o == 0) ? 0.0f : 90.0f, 0.0f, o, -1);
                d += DISCARD_STEP_SECONDS;
            }
        }

        out.playerCard   = chosen;
        out.opponentCard = (bestSeat > 0) ? played[bestSeat - 1] : played[0];
        out.result       = (bestSeat == 0) ? TrickResult::PLAYER_WINS : TrickResult::OPPONENT_WINS;
        chosen.has_been_played = true;

        data->tricksPlayed++;
        data->betLocked = true;
        data->opponentHasLead = false;

        // Vinner en motståndare leder hen nästa stick och lägger ut sitt kort.
        if(bestSeat > 0){
            int w = bestSeat - 1;
            int lead = ChooseOpponentLead(data, w);
            if(lead >= 0){
                data->cardsInOpponentsHand[w][lead].has_been_played = true;
                data->opponentLeadCard = data->cardsInOpponentsHand[w][lead];
                data->opponentHasLead  = true;
                data->opponentLeader   = w;
                data->opponentLeadSlot = lead;
                data->opponentLeadWaiting = true;
            }
        }
    }
    else{
        // Kast: max 3, och bara innan första sticket.
        if(data->betLocked || data->tricksPlayed > 0 || data->amountOfDiscards >= MAX_DISCARDS) return out;
        if(data->deckIndex + 1 + n > data->DECK_SIZE) return out;     // leken är slut

int oldID = chosen.cardImageNumber;
        SDL_FRect pr = GetPlayerCardRect(data, idx);
        pr.y -= pr.h * 0.15f;
        chosen = data->cards[data->deckIndex++];
        chosen.has_been_played = false;
        float d = 0.0f;
        StartDiscardFlights(data, -1, idx, oldID, pr, d);
        d += DISCARD_TURN_SECONDS;

        for(int opp = 0; opp < n; ++opp){                              // varje motståndare kastar sitt lägsta kort
            int lowest = -1;
            for(int i = 0; i < data->HAND_SIZE; ++i){
                const Card& o = data->cardsInOpponentsHand[opp][i];
                if(!o.has_been_played && (lowest < 0 || o.rank < data->cardsInOpponentsHand[opp][lowest].rank)) lowest = i;
            }
            if(lowest >= 0){
                int oppOldID = data->cardsInOpponentsHand[opp][lowest].cardImageNumber;
                data->cardsInOpponentsHand[opp][lowest] = data->cards[data->deckIndex++];
                data->cardsInOpponentsHand[opp][lowest].has_been_played = false;
                StartDiscardFlights(data, opp, lowest, oppOldID, GetOpponentCardRect(data, opp, lowest), d);
                d += DISCARD_TURN_SECONDS;
            }
        }
        data->amountOfDiscards++;
    }

    data->playerChoice = 0;
    return out;
}




// Vilket av spelarens kort musen ligger över (0-4), eller -1. Högra kortet ligger överst.
static int PlayerCardAt(const GameData* data, float mx, float my){
    for(int i = data->HAND_SIZE - 1; i >= 0; --i){
        if(data->cardsInPlayersHand[i].has_been_played || !data->playerCardVisible[i]) continue;
        SDL_FRect r = GetPlayerCardRect(data, i);
        float lift = r.h * 0.15f;                   // inkludera ytan som kortet lyfts upp i
        if(mx >= r.x && mx <= r.x + r.w && my >= r.y - lift && my <= r.y + r.h) return i;
    }
    return -1;
}



TrickOutcome HandleCardInput(GameData* data, float mx, float my, bool mousePressedNow){
    TrickOutcome out;
    if(data->timeToGoToTheShop) return out;            // tangent 1-3 används också i butiken

    static const SDL_Scancode oppKeys[3] = { SDL_SCANCODE_Y, SDL_SCANCODE_U, SDL_SCANCODE_I };
    for(int i = 0; i < 3; ++i){
        if(KeyPressed(&data->input, oppKeys[i])){ SetOpponentCount(data, i + 1); return out; }
    }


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
    // Musen: vänsterklick väljer, vänsterklick på valt kort spelar. Högerklick kastar (bara i kastfasen).
    SDL_MouseButtonFlags buttons = SDL_GetMouseState(nullptr, nullptr);
    bool rightDown = (buttons & SDL_BUTTON_RMASK) != 0;
    static bool rightWasDown = false;
    bool rightPressedNow = rightDown && !rightWasDown;
    rightWasDown = rightDown;

    if(mousePressedNow){
        int hit = PlayerCardAt(data, mx, my);
        if(hit >= 0){
            if(data->playerChoice == hit + 1) out = DiscardOrPlay(data, true);   // andra klicket: spela
            else                              data->playerChoice = hit + 1;      // första klicket: välj
        }
    }
    if(rightPressedNow){
        int hit = PlayerCardAt(data, mx, my);
        if(hit >= 0 && GetGameplayPhase(data) == GameplayPhase::DISCARD){
            data->playerChoice = hit + 1;
            out = DiscardOrPlay(data, false);                                    // högerklick: kasta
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




// Motståndare 0 = uppe (cpu_2), 1 = vänster (cpu_1), 2 = höger (cpu_3)
static SDL_FRect GetOpponentCardRect(const GameData* data, int opp, int i){
    if(data->mainPanel == nullptr || opp < 0 || opp >= MAX_OPPONENTS || i < 0 || i >= 5) return SDL_FRect{0, 0, 0, 0};
    const MainPanel* p = data->mainPanel;
    const SDL_FRect seats[MAX_OPPONENTS][5] = {
        { p->cpu_2_1_rect, p->cpu_2_2_rect, p->cpu_2_3_rect, p->cpu_2_4_rect, p->cpu_2_5_rect },
        { p->cpu_1_1_rect, p->cpu_1_2_rect, p->cpu_1_3_rect, p->cpu_1_4_rect, p->cpu_1_5_rect },
        { p->cpu_3_1_rect, p->cpu_3_2_rect, p->cpu_3_3_rect, p->cpu_3_4_rect, p->cpu_3_5_rect }
    };
    SDL_FRect r = seats[opp][i];
    if(opp == 0) return r;                                  // uppe: ritas som den är

    // Sidorna: ett stående kort med samma mittpunkt som kollegans plats. Ritas det vridet 90 grader
    // fyller det platsens liggande yta utan att sträckas.
    const SDL_FRect& deck = p->deckBox.deck_dealing_rect;
    float fh = r.w;                                         // ytans höjd efter 90 graders vridning
    float fw = fh * deck.w / deck.h;
    float cx = r.x + r.w / 2.0f;
    float cy = r.y + r.h / 2.0f;
    return SDL_FRect{ cx - fw / 2.0f, cy - fh / 2.0f, fw, fh };
}

// Var motståndarens utspelade kort ligger: 0 = uppe (cpu_2), 1 = vänster (cpu_1), 2 = höger (cpu_3)
SDL_FRect GetOpponentShowRect(const GameData* data, int opp){
    const MainPanel* p = data->mainPanel;
    switch(opp){
        case 0:  return p->cpu_2_show_rect;
        case 1:  return p->cpu_1_show_rect;
        default: return p->cpu_3_show_rect;
    }
}

// Vinkeln på det vinnande kortet: 0 -> +45 -> -45 -> 0 under WIGGLE_SECONDS.
static float WiggleAngle(const GameData* data, int seat){
    if(data->wiggleTimer <= 0.0f || data->wiggleSeat != seat) return 0.0f;
    float t = 1.0f - data->wiggleTimer / WIGGLE_SECONDS;     // 0 till 1
    if(t < 0.0f) t = 0.0f;
    if(t > 1.0f) t = 1.0f;
    if(t < 0.25f){ float u = t / 0.25f;          return  WIGGLE_DEGREES * (u * u * (3.0f - 2.0f * u)); }
    if(t < 0.75f){ float u = (t - 0.25f) / 0.5f; return  WIGGLE_DEGREES * (1.0f - 2.0f * (u * u * (3.0f - 2.0f * u))); }
    float u = (t - 0.75f) / 0.25f;               return -WIGGLE_DEGREES * (1.0f - (u * u * (3.0f - 2.0f * u)));
}


// cardRules.cpp (ersätter hela DrawHands)
void DrawHands(GameData* data, SDL_Renderer* renderer){
    if(data->mainPanel == nullptr) return;
    const bool SHOW_OPPONENTS_CARDS = false;            // false = motståndarnas kort ritas med baksidan

    // Dealer-högen, några kort lite förskjutna så att den ser ut som en hög
    if(data->deckIndex < data->DECK_SIZE){
        SDL_Texture* back = GetSprite(SPRITE_ID::Back, data->spriteBuffer)->texture;
        for(int k = 0; k < 3; ++k){
            SDL_FRect r = data->deckRect;
            r.x += k * 3.0f;
            r.y -= k * 3.0f;
            SDL_RenderTexture(renderer, back, NULL, &r);
        }
    }

    if(data->discardPileCount > 0){
        int n = data->discardPileCount;
        if(n > 4) n = 4;
        for(int k = 0; k < n; ++k){
            SDL_FRect r = data->discardRect;
            r.x += k * 3.0f;
            r.y -= k * 3.0f;
            SPRITE_ID id = (k == n - 1) ? (SPRITE_ID)data->discardPileTop : SPRITE_ID::Back;
            SDL_RenderTexture(renderer, GetSprite(id, data->spriteBuffer)->texture, NULL, &r);
        }
    }

    for(int s = 0; s < 5; ++s){                                     // stickhögar nere till vänster
        int n = data->trickPileCount[s];
        if(n <= 0) continue;
        SDL_FRect base = GetTrickPileRect(data, s);
        int shown = (n > 4) ? 4 : n;
        for(int k = 0; k < shown; ++k){
            SDL_FRect r = base;
            r.x += k * 2.0f;
            r.y -= k * 2.0f;
            SPRITE_ID id = (k == shown - 1) ? (SPRITE_ID)data->trickPileTop[s] : SPRITE_ID::Back;
            SDL_RenderTexture(renderer, GetSprite(id, data->spriteBuffer)->texture, NULL, &r);
        }
    }
    

    for(int opp = 0; opp < data->opponentCount; ++opp){             // motståndarnas händer
        for(int i = 0; i < data->HAND_SIZE; ++i){
            const Card& c = data->cardsInOpponentsHand[opp][i];
            bool leadWaiting = data->opponentLeadWaiting && opp == data->opponentLeader && i == data->opponentLeadSlot;
            if((c.has_been_played && !leadWaiting) || !data->opponentCardVisible[opp][i]) continue;
            SDL_FRect r = GetOpponentCardRect(data, opp, i);
            SPRITE_ID id = SHOW_OPPONENTS_CARDS ? (SPRITE_ID)c.cardImageNumber : SPRITE_ID::Back;
            SDL_Texture* tex = GetSprite(id, data->spriteBuffer)->texture;
            if(opp == 0) SDL_RenderTexture(renderer, tex, NULL, &r);
            else         SDL_RenderTextureRotated(renderer, tex, NULL, &r, 90.0, NULL, SDL_FLIP_NONE);
        }
    }

    for(int i = 0; i < data->HAND_SIZE; ++i){                       // spelarens hand
        const Card& c = data->cardsInPlayersHand[i];
        if(c.has_been_played || !data->playerCardVisible[i]) continue;
        SDL_FRect r = GetPlayerCardRect(data, i);
        if(data->playerChoice == i + 1) r.y -= r.h * 0.15f;
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)c.cardImageNumber, data->spriteBuffer)->texture, NULL, &r);
    }

    if(data->playersPlayedCard > 0 && data->playerPlayedVisible){                 // utspelade kort
        SDL_FRect r = data->mainPanel->player_show_rect;
        SDL_RenderTextureRotated(renderer, GetSprite((SPRITE_ID)data->playersPlayedCard, data->spriteBuffer)->texture, NULL, &r, WiggleAngle(data, -1), NULL, SDL_FLIP_NONE);
    }
    for(int opp = 0; opp < data->opponentCount; ++opp){
        if(data->opponentsPlayedCard[opp] <= 0 || !data->opponentPlayedVisible[opp]) continue;
        SDL_FRect r = GetOpponentShowRect(data, opp);
        SDL_RenderTextureRotated(renderer, GetSprite((SPRITE_ID)data->opponentsPlayedCard[opp], data->spriteBuffer)->texture, NULL, &r, WiggleAngle(data, opp), NULL, SDL_FLIP_NONE);
    }

    // Kort som är på väg, överst
    for(int i = 0; i < MAX_FLYING_CARDS; ++i){
        const FlyingCard& f = data->flyingCards[i];
        if(!f.active || f.delay > 0.0f) continue;                   // väntar fortfarande i högen
        float u = (f.t > 1.0f) ? 1.0f : f.t;
        float e = u * u * (3.0f - 2.0f * u);                        // mjuk start och stopp
        SDL_FRect r {
            f.from.x + (f.to.x - f.from.x) * e,
            f.from.y + (f.to.y - f.from.y) * e,
            f.from.w + (f.to.w - f.from.w) * e,
            f.from.h + (f.to.h - f.from.h) * e
        };
        float angle = f.angleFrom + (f.angleTo - f.angleFrom) * e;
        SDL_RenderTextureRotated(renderer, GetSprite((SPRITE_ID)f.spriteID, data->spriteBuffer)->texture, NULL, &r, angle, NULL, SDL_FLIP_NONE);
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