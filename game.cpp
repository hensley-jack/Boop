// File: game.cpp

#include <cassert>    // Provides assert
#include <climits>    // Provides INT_MAX and INT_MIN
#include <iostream>   // Provides cin, cout
#include <queue>      // Provides queue<string>
#include <string>     // Provides string
#include "game.h"     // Provides definition of game class

using namespace std;

namespace main_savitch_14
{
    game::who game::play( )
    {
		restart( );

		while (!is_game_over( ))
		{
			display_status( );

			make_human_move( );
		}
		display_status( );

		return winning();		
    }

    void game::display_message(const string& message) const
    {
		cout << message;
    }

    string game::get_user_move( ) const
    {
		string answer;

		getline(cin, answer);
		return answer;
    }

    game::who game::winning( ) const
    {
		int value = evaluate( ); // Evaluate based on move that was just made.

		if (value > 0)
			return COMPUTER;
		else if (value < 0)
			return HUMAN;
		else
			return NEUTRAL;
    }

    void game::make_human_move( )
    {
        string move;

		move = get_user_move( );
		while (!is_legal(move))
		{
			display_message("Illegal move -- Move format: pCr  (piece, column, row)\n");
			move = get_user_move( );
		}
		make_move(move);
		}
} // End of namespace