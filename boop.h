//****************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************
//
//  File:     boop.h
//
//  Author:   Jack Hensley
//  Email:    jh652123@ohio.edu
//
//  Usage:    Allows user to play Boop, a terminal based game. This class is a child of the parent class, game.
//
//      Seed:     .            Chick:     (o,o)
//                                        <( )>
// 
//****************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************

#include <iostream>
#include <iomanip>
#include "game.h"
#include "space.h"
#include "colors.h"

#ifndef BOOP_H
#define BOOP_H

using namespace main_savitch_14;

class Boop: public game{
    public:
        /**
        * @brief boop constructor - calls restart()
        */     
        Boop();

        /**
        * @brief displays the board, calling display_L1 and display_L2
        */     
        void display_status()const;
        void display_L1(int row)const; //is passed the row # by display_status()
        void display_L2(int row)const; //is passed the row # by display_status()

        /**
        * @brief checks if move is valid
        * 
        * @param move - string including data for move player wants to make(xYz)
        * @return bool - returns true if valid, false is not
        */     
        bool is_legal(const std::string& move)const;

        /**
        * @brief makes move 
        *         -make_move calls necessary move function based on turn_type variable (make_new_move, remove_group, remove_piece)  
        * 
        * @param move - string including data for move player wants to make(xYz)
        */     
        void make_move(const std::string& move);
            void make_new_move(const std::string& move); //player can place a piece on the board
            void remove_group(const std::string& move); //player has group of 3, player removes them and recieves 3 chicks
            void remove_piece(const std::string& move); //no pieces left, player removes 1, giving them a chick

        /**
        * @brief boops all necessary pieces
        *         -booper calls each directional function
        * 
        * @param ch - piece placed
        * @param c - column of new piece
        * @param r - row of new piece
        */
        void booper(char& ch, int& c, int& r);
            void up(char& ch, int& c, int& r);
            void up_right(char& ch, int& c, int& r);
            void right(char& ch, int& c, int& r);
            void down_right(char& ch, int& c, int& r);
            void down(char& ch, int& c, int& r);
            void down_left(char& ch, int& c, int& r);
            void left(char& ch, int& c, int& r);
            void up_left(char& ch, int& c, int& r);

        /**
        * @brief checks if player has a group of 3
        * 
        * @return bool - returns true if they have 1 <= groups
        */     
        bool has_group_of_three()const;

        /**
        * @brief checks if paramateres entered are a group of 3
        * 
        * @param r - row of center piece
        * @param c - column of center piece
        * @param direction - direction of group of 3
        * @return bool - returns true if there is a group of three cats with the direction and center space entered
        */     
        bool is_group_of_three(int& r, int& c, char& direction)const;

        /**
        * @brief checks if paramaters entered are a group of 3 cats
        * 
        * @param r - row of center piece
        * @param c - column of center piece
        * @param direction - direction of group of 3 cats
        * @return bool - returns true if it is a group of 3 cats
        */     
        bool is_three_cats(int& r, int& c, char& direction) const;

        /**
        * @brief checks if a player has 3 cats at location entered
        * 
        * @param r - row of center piece
        * @param c - column of center piece
        * @param direction - direction of group of 3 cats
        * @return bool - returns true if player has group of 3 cats at this location
        */     
        bool has_three_cats(int& r, int& c, char& direction, int& player) const;
        
        /**
        * @brief checks if player has placed all 8 pieces
        * 
        * @return bool - returns true if play has empty inventory
        */     
        bool eight_on_board()const;

        /**
        * @brief resets board and all values. 
        */     
        void restart();

        //over ridden functions, not currently used
        game* clone() const{return nullptr;}
        void compute_moves(std::queue<std::string>& moves) const{};

        /**
        * @brief evaluates who's winning
        * 
        * @return int - returns 0 if no winner/tie, returns -1 if player 1's winning, 
        */     
        int evaluate() const;

        /**
        * @brief checks if either player won (3 cats in a row)
        * 
        * @return bool - returns true if a player had 3 cats in a row
        */     
        bool is_game_over() const;

    private:
        //board size and spaces
        static const int rows = 6;
        static const int columns = 6;
        Space board[rows][columns];  

        //piece count for both players & types of pieces
        int p1seeds;
        int p1chicks;
        int p2seeds;
        int p2chicks;

        //keeps track of what type of move player must make
        std::string turn_type;
};

#endif