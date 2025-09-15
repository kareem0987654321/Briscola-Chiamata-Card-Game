/*Program #2: briscola chiamata
 *Usage:
 * - Enter the number of tricks to be played
 * - Enter the 40 card sequence, ending with letter 'E'
 *
 * This program will take in the number of tricks and sequence of cards from input by the player.
 * It will shuffle the cards so each player has 8 cards.
 * The program will simulate the game briscola chiamata for the specified number of tricks.
 * Finally, it will output the cards played during each trick, cards won/score fore each team.
 *
 * Kareem Elkassem, March 31, 2025
 */

#include "briscola.h"

/* global variables to hold the suit and rank of each card */
extern char suit[PLAYERS][CARDS_PER_PLAYER];
extern char rank[PLAYERS][CARDS_PER_PLAYER];

/* global variables for lead and partner number */
extern int lead;
extern int partner;


int main(void) {

  int numtricks;    // initializing the numtrick variable

  /* Prompting player to enter number of tricks and sequence of cards */
  printf("Enter the number of tricks and the cards in the deck (terminated by 'E'):\n");
  scanf("%d", &numtricks);
  deal_cards();    // calling the deal cards function to shuffle cards
  /* loops to print out the cards */
  for (int i = 0; i < PLAYERS; i++) {
    printf("player %d:: ", i);
    for (int j = 0; j < CARDS_PER_PLAYER; j++) {
      printf("%c%c ", suit[i][j], rank[i][j]);
    }
    printf("\n");
  }

  /* declaring variables */
  char briscola = find_briscola();    // calling briscola function to pick lead, partner, briscola
  int winner = lead;    // set winner to lead for first round
  int player = lead;    // set player to lead for first round

  char team0[40][2];    // array to hold number of cards won for suit/rank for team 0
  char team1[40][2];    // array to hold number of cards won for suit/rank for team 1
  int team0count = 0;    // counter for team0
  int team1count = 0;    // counter for team1
  int team0score = 0;    // initialize score for team0
  int team1score = 0;    // initialize score for team1
  int trickfound = 0;    // flag for finding if trick is played

  /* loop for the number of tricks */
  for (int i = 0; i < numtricks ; i++) {
    char suitplayed [5] = {0};    // initializing array for the suits played holding 5 cards
    char rankplayed [5] = {0};    // initializing array for the ranks played holding 5 cards
    int playcount = 0;    // initializing counter to track the order of play



    int cardindex = first_player_strategy(winner, briscola);    // setting cardindex to first player strategy
    suitplayed [playcount] = suit[winner][cardindex];    // card played equal to the winner for first player
    rankplayed[playcount] = rank[winner][cardindex];
    char winsuit = suit[winner][cardindex];    // initializing winning card to winner
    char winrank = rank[winner][cardindex];
    suit[winner][cardindex] = '\0';    // card was used
    rank[winner][cardindex] = '\0';
    playcount++;    // increment play count

    /* Loop to perform strategy for 3 middle players */
    for (int j = 1; j < PLAYERS-1; j++) {
      player = (player + 1) % PLAYERS;    // initializing player to loop depending on player #
      cardindex = middle_player_strategy(player, winner, winsuit, winrank, briscola);    // set cardindex
      suitplayed[playcount] = suit[player][cardindex];    // adding new card played to array
      rankplayed[playcount] = rank[player][cardindex];
      playcount++;    // incrementing play count

      /* checks to see if there is a new winner */
      if (suit[player][cardindex] == winsuit) {
        if (get_value(rank[player][cardindex]) > get_value(winrank)){
          winsuit = suit[player][cardindex];    // if logic fits scenario, winning card updates
          winrank = rank[player][cardindex];
          winner = player;    // the winner updates to the player
        }
      }
      if (suit[player][cardindex] != winsuit) {
        if (suit[player][cardindex] == briscola) {
          winsuit = suit[player][cardindex];    // if logic fits scenario, winning card updates
          winrank = rank[player][cardindex];
          winner = player;    // the winner update to the player
        }
      }
      suit[player][cardindex] = '\0';    // card was used
      rank[player][cardindex] = '\0';
    }

    /* logic for last player */
    player = (player + 1 ) % PLAYERS;    // set player to the current player
    if ((player == 0 || player == 1 || player == 2 || player == 3 || player == 4)) {
      cardindex = last_player_strategy(player, winner, winsuit, winrank, briscola);    // set cardindex
      suitplayed [playcount] = suit[player][cardindex];    // card played now entered into array
      rankplayed [playcount] = rank[player][cardindex];
      playcount++;    // increment play count
    }
    /* checks to see if there is a new winner for last player */
    if (suit[player][cardindex] == winsuit) {
      if (get_value(rank[player][cardindex]) > get_value(winrank)){
        winsuit = suit[player][cardindex];    // if logic fits scenario, winning card updates
        winrank = rank[player][cardindex];
        winner = player;    // the winner updates to player
      }
    }
    if (suit[player][cardindex] != winsuit) {
      if (suit[player][cardindex] == briscola) {
        winsuit = suit[player][cardindex];    // if logic fits scenario, winning card updates
        winrank = rank[player][cardindex];
        winner = player;    // winner updates to player
      }
    }
    suit[player][cardindex] = '\0';    // card was used
    rank[player][cardindex] = '\0';

    /* choosing winning cards and score for team 0*/
    if (winner == lead || winner == partner) {
      for (int k = 0; k < playcount; k++) {
        team0[team0count][0] = suitplayed[k];    // team0 suit = to suitplayed if team 0
        team0[team0count][1] = rankplayed[k];    // team0 rank = to rankplayed if team 0
        team0score += get_value(rankplayed[k]);    // get score by adding rankplayed
        team0count++;    // increment teamcount for the loop to indicate order of cards
      }
    } else {
      /* choosing winning cards and score for team 1 */
      for (int k = 0; k < playcount; k++) {
        team1[team1count][0] = suitplayed[k];    // team1 suit = to suitplayed if team 1
        team1[team1count][1] = rankplayed[k];    // team1 rank = to rankplayed if team 0
        team1score += get_value(rankplayed[k]);    // get score by adding rankplayed
        team1count++;    // increment teamcount for the loop to indicate order of cards
      }
    }

    /* printing out number of tricks, cards played, and the winner*/
    if (playcount > 0) {
      trickfound = 1;    // flag to mark that a trick was played so we can print
      printf("trick %d:: cards played: [", i);

      /* loop to print out the 5 cards played per trick */
      for (int k = 0; k < PLAYERS; k++) {
        printf(" %c%c", suitplayed[k], rankplayed[k]);
      }
      player = winner;    // set current player to winner for the next round
      printf(" ], winner: %d\n", winner);
    }

    }

  /* printing the cards won and the score after all tricks played*/
  if (trickfound) {    // condition to make sure trick was played
    printf("team 0:: cards won: [");
    /* loop to print out the 5 cards (i), the suit(0) and rank (1) for team 0 */
    for (int i = 0; i < team0count; i++) {
      printf(" %c%c", team0[i][0], team0[i][1]);
    }
    printf(" ], score: %d\n", team0score);

    printf("team 1:: cards won: [");

    /* loop to print out the 5 cards(i), the suit(0) and rank (1) for team 1 */
    for (int i = 0; i < team1count; i++) {
      printf(" %c%c", team1[i][0], team1[i][1]);
    }
    printf(" ], score: %d\n", team1score);
  }
}