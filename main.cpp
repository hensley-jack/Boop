/*************************************************************************
   Patricia Lindner	Ohio University		Fall 2023
*************************************************************************/

#include <iostream>
#include "boop.h"
#include "colors.h"

using namespace std;
using namespace main_savitch_14;


int main(){
   Boop mygame;
   game::who winner = mygame.play();

   if(winner == game::HUMAN) cout << RED << "Player 1 Wins!\n\n" << RESET;
   else cout << BLUE << "\nPlayer 2 Wins!\n\n" << RESET;

   return 0;
}