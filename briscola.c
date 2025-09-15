#include "briscola.h"

/* cards owned by the players
 * E.g. The suit and rank of the third card of the second players are stored in:
 *      suit[1][2] and rank[1][2]
 * NOTE: to indicate that a card has been played (and is unavailable) assign value '\0' to the corresponding suit.
 */
char suit[PLAYERS][CARDS_PER_PLAYER];
char rank[PLAYERS][CARDS_PER_PLAYER];

int lead;    // lead player
int partner; // partner (i.e., teammate of lead player)

/**********************************************************/
/*         HELPER FUNCTIONS DECLARATION                   */
/**********************************************************/

/* returns true if players p1 and p2 are teammates,
 * and false otherwise */
bool teammates(int p1, int p2);

/* returns the highest-ranked card of a given player, where:
 * - suit = target_suit if equal = true
 * - suit <> target_suit if equal = false
 * The value returned is the index of the card within suit[player]/rank[player]
 * If such a card is unavailable, it returns -1.
 * If target_suit == 0, it returns the highest-ranked card of player (independent of the suit).
 * In this case, the value of equal is irrelevant.
 */
int find_max(int player, char target_suit, bool equal);

/* returns the lowest-ranked card of a given player, where:
 * - suit = target_suit if equal = true
 * - suit <> target_suit if equal = false
 * The value returned is the index of the card within suit[player]/rank[player]
 * If such a card is unavailable, it returns -1.
 * If target_suit == 0, it returns the lowest-ranked card of player (independent of the suit).
 * In this case, the value of equal is irrelevant.
 */
int find_min(int player, char target_suit, bool equal);

/*  returns a card of a given player with suit=target_suit,
 *  and rank equal to the lowest rank available greater than target_rank.
 *  The value returned is the index of the card within suit[player]/rank[player]
 *  If such card is not available, returns -1
 */
int find_relative_min(int player, char target_suit, char target_rank);

/**********************************************************/
/*         HELPER FUNCTIONS DEFINITION                    */
/**********************************************************/

char get_value(char rank) {
    if (rank == 'J')
        return 8;
    if (rank == 'Q')
        return 9;
    if (rank == 'K')
        return 10;
    if (rank == 'A')
        return 11;
    return (rank - '0');
}

bool teammates(int p1, int p2) {
    if ((p1 == lead && p2 == partner) || (p1 == partner && p2 == lead))
        return true;
    if (p1 == lead || p1 == partner || p2 == lead || p2 == partner)
        return false;
    return true;
}

int find_max(int player, char target_suit, bool equal) {
    int index = -1;
    for (int i = 0; i < CARDS_PER_PLAYER; i++) {
        if (suit[player][i]!=0 && (target_suit == 0 || (equal && suit[player][i]==target_suit) || (!equal && suit[player][i]!=target_suit))) {
            if (index == -1 || get_value(rank[player][i]) > get_value(rank[player][index]))
                index = i;
        }
    }
    return index;
}

int find_min(int player, char target_suit, bool equal) {
    int index = -1;
    for (int i = 0; i < CARDS_PER_PLAYER; i++) {
        if (suit[player][i]!=0 && (target_suit == 0 || (equal && suit[player][i]==target_suit) || (!equal && suit[player][i]!=target_suit))) {
            if (index == -1 || get_value(rank[player][i]) < get_value(rank[player][index]))
                index = i;
        }
    }
    return index;
}

int find_relative_min(int player, char target_suit, char target_rank) {
    int index = -1;
    for (int i = 0; i < CARDS_PER_PLAYER; i++) {
        if (suit[player][i]!=0 && (suit[player][i]==target_suit) && (get_value(rank[player][i]) > get_value(target_rank))) {
            if (index == -1 || get_value(rank[player][i]) < get_value(rank[player][index]))
                index = i;
        }
    }
    return index;
}

/**********************************************************/
/*         CORE   FUNCTIONS                               */
/**********************************************************/

/* COMPLETE THESE FUNCTIONS */

void deal_cards() {
    char suitinput;
    char rankinput;
    for (int j = 0; j < CARDS_PER_PLAYER; j++) {
        for (int i = 0; i < PLAYERS; i++) {
            scanf(" %c%c", &suitinput, &rankinput);
            suit[i][j] = suitinput;
            rank[i][j] = rankinput;
        }
    }
}
char find_briscola() {
    int maxscore [5];
    int scoreD [5] = {0,0,0,0,0};
    int scoreC [5] = {0,0,0,0,0};
    int scoreS [5] = {0,0,0,0,0};
    int scoreH [5] = {0,0,0,0,0};
    char briscarray [5];
    char briscola;
    int maxnum = -1;
    lead = 0;
    partner = -1;
    int minrank = 12;
    int partnerrank;

    for (int i = 0; i < PLAYERS; i++) {
        for (int j = 0; j < CARDS_PER_PLAYER; j++) {
            char currentsuit = suit[i][j];
            char currentrank = rank[i][j];

            if (currentsuit == 'D') {
                scoreD[i] +=get_value(currentrank);
            }
            if (currentsuit == 'C') {
                scoreC[i] +=get_value(currentrank);
            }
            if (currentsuit == 'S') {
                scoreS[i] +=get_value(currentrank);
            }
            if (currentsuit == 'H') {
                scoreH[i] +=get_value(currentrank);
            }
        }

        if (scoreD[i] > scoreC[i] && scoreD[i] >= scoreS[i] && scoreD[i] >= scoreH[i]) {
            maxscore[i] = scoreD[i];
            briscarray[i] = 'D';
        }
        if (scoreC[i] >= scoreS[i] && scoreC[i] >= scoreH[i] && scoreC[i] >= scoreD[i]) {
            maxscore[i] = scoreC[i];
            briscarray[i] = 'C';
        }
        if (scoreS[i] > scoreH[i] && scoreS[i] > scoreD[i] && scoreS[i] > scoreC[i] ) {
            maxscore[i] = scoreS[i];
            briscarray[i] = 'S';
        }
        if (scoreH[i] >= scoreS[i] && scoreH[i] > scoreD[i] && scoreH[i] > scoreC[i]) {
            maxscore[i] = scoreH[i];
            briscarray[i] = 'H';
        }
    }
    for (int k =0; k < 5; k++) {
        if (maxscore[k] > maxnum) {
            maxnum = maxscore[k];
            briscola = briscarray[k];
            lead = k;
        }
    }
    for (int i = 0; i < PLAYERS; i++) {
        if (i == lead) continue;
        for (int j = 0; j < CARDS_PER_PLAYER; j++) {
            if (suit[i][j] == briscola) {
                partnerrank = get_value(rank[i][j]);
                if (partnerrank < minrank) {
                    minrank = partnerrank;
                    partner = i;
                }
            }
        }
    }
    printf("briscola = %c, lead player = %d, partner = %d ", briscola, lead, partner);
    printf("\n");
    return briscola;

}

int first_player_strategy(int player, char briscola) {
    int cardone = find_min(player, briscola, false);
    if (cardone == -1) {
return find_min(player, 0, false);
    }
    return cardone;

}

int middle_player_strategy(int player, int winner, char win_suit, char win_rank, char briscola) {
    int cardmid = -1;
    if (win_suit == briscola) {
        if (teammates(player, winner) == true) {
            cardmid = find_max(player, briscola, false);
        }
        if (teammates(player,winner) == false) {
            cardmid = find_relative_min(player, briscola, win_rank);
        }
    }
    if (win_suit != briscola) {
        cardmid = find_min(player, briscola, true);
    }
    if (cardmid == -1) {
        cardmid = find_min(player, briscola, false);

        if (cardmid == -1) {
            cardmid = find_min(player, 0, false);
        }
        }
    return cardmid;
}

int last_player_strategy(int player, int winner, char win_suit, char win_rank, char briscola) {
int cardfinal = -1;
    if (teammates(player, winner) == true) {
        cardfinal = find_max(player, briscola, false);
        if (cardfinal == -1) {
            cardfinal = find_min(player, 0, false);
        }
    }
    if (teammates(player, winner) == false) {
        if (win_suit != briscola) {
            int check = find_max(player, win_suit,true);
            if (check != -1 && get_value(rank[player][check]) > get_value(win_rank) ) {
                cardfinal = check;
            }
            if (cardfinal == -1){
                cardfinal = find_min(player, briscola, true);
            }
            }

        if (win_suit == briscola) {
            cardfinal = find_relative_min(player, briscola, win_rank);
        }
    }
    if (cardfinal == -1) {
        cardfinal = find_min(player, briscola, false);
        if (cardfinal == -1) {
            cardfinal = find_min(player, 0, false);
        }
    }
    return cardfinal;
}
