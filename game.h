// File: game.h (part of the namespace main_savitch_14)
// This code comes from an old textbook used for CS 2401 at Ohio University
// This class can be used as a basis to create any game


#ifndef MAIN_SAVITCH_GAME
#define MAIN_SAVITCH_GAME
#include <queue>   // Provides queue<string>
#include <string>  // Provides string

namespace main_savitch_14
{
    class game
    {
		public:
			// ENUM TYPE
			enum who { HUMAN, NEUTRAL, COMPUTER }; // Possible game outcomes
			
			// CONSTRUCTOR and DESTRUCTOR
			game( ) { move_number = 0; }
			virtual ~game( ) { }
			
			// Plays one game
			who play( );

		protected:
			virtual void display_message(const std::string& message) const;
			
			virtual std::string get_user_move( ) const;
			
			virtual who last_mover( ) const 
				{ return (move_number % 2 == 1 ? HUMAN : COMPUTER); }
			
			virtual int moves_completed( ) const { return move_number; }
			
			virtual who next_mover( ) const
				{ return (move_number % 2 == 0 ? HUMAN : COMPUTER); }
			
			virtual who opposite(who player) const
				{ return (player == HUMAN) ? COMPUTER : HUMAN; }
			
			virtual who winning( ) const;

			// Have the next player make a specified move:
			virtual void make_move(const std::string& move) { ++move_number; }

			// Restart the game from the beginning:
			virtual void restart( ) { move_number = 0; }

			// Return a pointer to a copy of myself:
			virtual game* clone( ) const = 0;

			// Compute all the moves that the next player can make:
			virtual void compute_moves(std::queue<std::string>& moves) const = 0;

			// Display the status of the current game:
			virtual void display_status( ) const = 0;

			// Evaluate a board status
			virtual int evaluate( ) const = 0;

			// Return true if the current game is finished:
			virtual bool is_game_over( ) const = 0;

			// Return true if the given move is legal for the next player:
			virtual bool is_legal(const std::string& move) const = 0;

		private:
			// MEMBER VARIABLES
			int move_number;	// Number of moves made so far
		
			void make_human_move( );
	};
}

#endif