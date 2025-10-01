//****************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************
//
//  File:     boop.cpp
//
//  Author:   Jack Hensley
//  Email:    jh652123@ohio.edu
//
//  Usage:    Implementation of boop class. 
//
//****************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************************

#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>
#include "colors.h"
#include "game.h"
#include "boop.h"

using namespace main_savitch_14;

Boop::Boop(){ //same as restart(), minus the instructions
    p1seeds = p2seeds = 8; //players start with 8 seeds
    p1chicks = p2chicks = 0; //players start with 0 chicks
    turn_type = "newmove";
    for(int r = 0; r < 6; r++){ //iterate through every row
        for(int c = 0; c < 6; c++){ //iterate through every column
            board[r][c].set_state("empty"); //set every space to empty (calls Space::set_state(std::string state))
        }
    }
    game::restart(); //calls the game restart function
}

void Boop::restart(){ //resets board and corrects all piece counters
    p1seeds = p2seeds = 8; //players start with 8 seeds
    p1chicks = p2chicks = 0; //players start with 0 chicks
    turn_type = "newmove";
    for(int r = 0; r < 6; r++){ //iterate through every row
        for(int c = 0; c < 6; c++){ //iterate through every column
            board[r][c].set_state("empty"); //set every space to empty (calls Space::set_state(std::string state))
        }
    }
    game::restart(); //calls the game restart function

    //brief instructions on how to make a move is given to the players upon starting a new game
    std::cout << "\nTo make a move, use the following format: pCr\n";
    std::cout << "*YOUR MOVE MUST BE 3 CHARACTERS*  -ex: cB3\n\n";
    std::cout << "    p = piece played (s or c - with s being your seeds and c your chicks)\n";
    std::cout << "    C = column letter (A, B, C, D ,E, or F)\n";
    std::cout << "    r = row number (1, 2, 3, 4, 5, or 6)\n\n";
    std::cout << "seed:   .          chick: (o,o)\n                          <( )> \n\n";
}

void Boop::display_status()const{
    std::cout << "        A       B       C       D       E       F\n"; //column labels
    for(int r = 0; r < 6; r++){ //iterate through each row, calling two display functions each time to print each line once (two lines per row)
        std::cout << "    +-------+-------+-------+-------+-------+-------+\n"; 
        display_L1(r);
        display_L2(r);
    }
    std::cout << "    +-------+-------+-------+-------+-------+-------+\n\n";
    std::cout << RED << "\tPlayer 1                  " << BLUE << "Player 2 \n\n" << RESET; 
    std::cout << RED << "\t seeds: " << p1seeds << BLUE << "                  seeds: " << p2seeds << std::endl << RESET; //p1 and p2 seed count displayed
    std::cout << RED << "\tchicks: " << p1chicks << BLUE << "                 chicks: " << p2chicks << std::endl << std::endl << RESET; //p1 and p2 chick count displayed
    if(game::next_mover() == HUMAN) {std::cout << RED << "Your move, player 1!\n" << RESET;}
    else {std::cout << BLUE << "Your move, player 2!\n" << RESET;}
    if(turn_type == "removingthree"){
        std::cout << "You have at least one group of three on the board. Enter the direction and center\nspace of the group you'd like to remove using the following format (dCr)\n\n";
        std::cout << "    d = direction of group (h - horizontal, v - vertical, i - incline, d - decline)\n";
        std::cout << "    C = column letter (A, B, C, D , E, or F)\n";
        std::cout << "    r = row number (1, 2, 3, 4, 5, or 6)\n\n";
    }
    else if (turn_type == "removingone"){
        std::cout << "All of your pieces are on the board. Please select one to remove using the following format (Cr)\n\n";
        std::cout << "    C = column letter (A, B, C, D, E, or F)\n";
        std::cout << "    r = row number (1, 2, 3, 4, 5, or 6)\n\n";
    }
}

void Boop::display_L1(int row)const{ //only called by display_status()
    std::string ownership;
    std::cout << " " << (row + 1) << "  |";
    for(int c = 0; c < 6; c++){ //iterate through each column
        ownership = board[row][c].get_state(); //set ownership string to state of each space
        if(ownership == "empty"){ // empty space
            std::cout << "       ";
        }
        else if(ownership.at(1) == '1'){ //player 1  (RED)
            if(ownership.at(2) == 's'){ //p1 seed
                std::cout << RED << "   .   " << RESET;
            }
            else{ //p1 chick
                std::cout << RED << " (o,o) " << RESET;
            }
        }
        else{ //player 2 (BLUE)
            if(ownership.at(2) == 's'){ //p2 seed
                std::cout << BLUE << "   .   " << RESET;
            }
            else{ // p1 seed
                std::cout << BLUE << " (o,o) " << RESET;
            }
        }
        std::cout << "|";
    }
    std::cout << std::endl;
}


void Boop::display_L2(int row)const{ //only called by displayed_status()
    std::string ownership;
    std::cout << "    |";
    for(int c = 0; c < 6; c++){
        ownership = board[row][c].get_state(); //set ownership string to state of each space
        if(ownership == "empty" || ownership.at(2) == 's'){ //empty space OR seed (bottom row is blank for seeds)
            std::cout << "       ";
        }
        else if(ownership.at(1) == '1'){ //player 1 (RED)
            std::cout << RED << " <( )> " << RESET;
        }
        else{ //player 2 (BLUE)
            std::cout << BLUE << " <( )> " << RESET;
        }
        std::cout << "|";
    }
    std::cout << std::endl;
}

bool Boop::is_legal(const std::string& move)const{
    if(turn_type == "newmove"){
        if(move.length() != 3){ //checks for improper length of move (must be 3 characters)
            return false;
        }
        char ch = tolower(move.at(0)); //character
        int r = move.at(2) - '1'; //row int
        int c = toupper(move.at(1)) - 'A'; //column int
        if(c < 0 || 5 < c || r < 0 || 5 < r){ //checks bounds of board
            return false;
        }
        if(!board[r][c].is_empty()){ //checks if space requested is empty
            return false;
        }
        if(ch == 's'){ //checks for seed
            if(next_mover() == HUMAN){ //checks which player made move
                if(p1seeds > 0){ //if player has the seeds, move is legal
                    return true;
                }
            }
            else{
                if(p2seeds > 0){ //if player has the seeds, move is legal
                    return true;
                }
            }
        }
        else if(ch == 'c'){ //checks for chick
            if(next_mover() == HUMAN){ //checks which player made move
                if(p1chicks > 0){ //if player has the chicks, move is legal
                    return true;
                }
            }
            else{
                if(p2chicks > 0){ //if player has the chicks, move is legal
                    return true;
                }
            }
        }
        return false; //if char is not s or c, player entered improper character char.
    }
    else if(turn_type == "removingthree"){
        if(move.length() != 3){
            return false;
        }
        int r = move.at(2) - '1';
        int c = toupper(move.at(1)) - 'A';
        char direction = tolower(move.at(0));
        return is_group_of_three(r, c, direction);
    }
    else{ //removingone
        if(move.length() != 2){
            return false;
        }
        int r = move.at(1) - '1';
        int c = toupper(move.at(0)) - 'A';
        if(next_mover() == HUMAN){ // p1
            if(board[r][c].get_owner() == 1){
                return true;
            }
            return false;
        }
        else{ // p2
            if(board[r][c].get_owner() == 2){
                return true;
            }
            return false;
        }
    }
}

void Boop::make_move(const std::string& move){
    if(turn_type == "newmove"){ //new move 
        make_new_move(move);
    }
    else if(turn_type == "removingthree"){ //removes a group of 3
        remove_group(move);
    }
    else if(turn_type == "removingone"){ //removes 1 piece
        remove_piece(move);
    }
}

void Boop::make_new_move(const std::string& move){
    char ch = tolower(move.at(0)); //character 
    int c = toupper(move.at(1)) - 'A'; //
    int r = move.at(2) - '1';

    if(game::next_mover() == HUMAN){ //checks if player 1
        if(ch == 's'){ //checks for seed
            board[r][c].set_state("p1s"); //set state
            p1seeds--; //deincrement
        }
        else{ //else, must be chick
            board[r][c].set_state("p1c"); //set state
            p1chicks--; //deincrement
        }
    }
    else{ //must be player 2
        if(ch == 's'){ //checks for seed
            board[r][c].set_state("p2s"); //set state
            p2seeds--; //deincrement
        }
        else{ //else, must be chick
            board[r][c].set_state("p2c"); //set state
            p2chicks--; //deincrement
        }
    }
    booper(ch, c, r); //boops pieces
    if(is_game_over()){ //checks for 3 cats of either player
        return;
    }
    if(has_group_of_three()){ //checks for three in a row
        turn_type = "removingthree";
        return;
    }
    else if(eight_on_board()){ //checks for all 8 pieces on board
        turn_type = "removingone";
        return;
    }
    game::make_move(move); //calls the make_move function thats a part of game class
}

void Boop::booper(char& ch, int& c, int& r){ //calls functions that boop(check) pieces in every direction
    up(ch, c, r);
    up_right(ch, c, r);
    right(ch, c, r);
    down_right(ch, c, r);
    down(ch, c, r);
    down_left(ch, c, r);
    left(ch, c, r);
    up_left(ch, c, r);
}

void Boop::up(char& ch, int& c, int& r){ //tries to boop space above piece
    if(r - 1 < 0 || board[r - 1][c].is_empty()){ // checks if space above is out of bounds or empty
        return;
    }
    else if(ch == 's' && board[r - 1][c].get_piece() == 'c'){ // checks if new piece is capable of booping other pieces
        return;
    }
    else if(r - 2 < 0){ //checks if piece gets pushed off board
        if(board[r - 1][c].get_owner() == 1){ //p1
            if(board[r - 1][c].get_piece() == 's'){ //seed 
                p1seeds++;
            }
            else{ //chick
                p1chicks++;
            }
        }
        else{ //p2
            if(board[r - 1][c].get_piece() == 's'){ //seed 
                p2seeds++;
            }
            else{ //chick
                p2chicks++;
            }
        }
        board[r - 1][c].set_state("empty"); //empties previous space
        return;
    }
    else if(!board[r - 2][c].is_empty()){ //checks if piece is blocking piece from being booped
        return;
    }
    else{ //regular boop must occur
        board[r - 2][c].set_state(board[r - 1][c].get_state()); //moves 1 above
        board[r - 1][c].set_state("empty"); //empties previous space
    }
}

void Boop::up_right(char& ch, int& c, int& r){ //tries to boop space above and to the right of current
    if(r - 1 < 0 || c + 1 > 5 || board[r - 1][c + 1].is_empty()){ // checks if space above is out of bounds or empty
        return;
    }
    else if(ch == 's' && board[r - 1][c + 1].get_piece() == 'c'){ // checks if new piece is capable of booping other pieces
        return;
    }
    else if(r - 2 < 0 || c + 2 > 5){ //checks if piece gets pushed off board
        if(board[r - 1][c + 1].get_owner() == 1){ //p1
            if(board[r - 1][c + 1].get_piece() == 's'){ //seed 
                p1seeds++;
            }
            else{ //chick
                p1chicks++;
            }
        }
        else{ //p2
            if(board[r - 1][c + 1].get_piece() == 's'){ //seed 
                p2seeds++;
            }
            else{ //chick
                p2chicks++;
            }
        }
        board[r - 1][c + 1].set_state("empty"); //empties previous space
        return;
    }
    else if(!board[r - 2][c + 2].is_empty()){ //checks if piece is blocking piece from being booped
        return;
    }
    else{ //regular boop must occur
        board[r - 2][c + 2].set_state(board[r - 1][c + 1].get_state()); //moves 1 above and right
        board[r - 1][c + 1].set_state("empty"); //empties previous space
    }
}

void Boop::right(char& ch, int& c, int& r){ //tries to boop space to the right of current
    if(c + 1 > 5 || board[r][c + 1].is_empty()){ // checks if space above is out of bounds or empty
        return;
    }
    else if(ch == 's' && board[r][c + 1].get_piece() == 'c'){ // checks if new piece is capable of booping other pieces
        return;
    }
    else if(c + 2 > 5){ //checks if piece gets pushed off board
        if(board[r][c + 1].get_owner() == 1){ //p1
            if(board[r][c + 1].get_piece() == 's'){ //seed 
                p1seeds++;
            }
            else{ //chick
                p1chicks++;
            }
        }
        else{ //p2
            if(board[r][c + 1].get_piece() == 's'){ //seed 
                p2seeds++;
            }
            else{ //chick
                p2chicks++;
            }
        }
        board[r][c + 1].set_state("empty"); //empties previous space
        return;
    }
    else if(!board[r][c + 2].is_empty()){ //checks if piece is blocking piece from being booped
        return;
    }
    else{ //regular boop must occur
        board[r][c + 2].set_state(board[r][c + 1].get_state()); //moves 1 right
        board[r][c + 1].set_state("empty"); //empties previous space
    }
}

void Boop::down_right(char& ch, int& c, int& r){ //tries to boop space below and to the right of current
    if(r + 1 > 5 || c + 1 > 5 || board[r + 1][c + 1].is_empty()){ // checks if space to bottom right is out of bounds or empty
        return;
    }
    else if(ch == 's' && board[r + 1][c + 1].get_piece() == 'c'){ // checks if new piece is capable of booping other pieces
        return;
    }
    else if(r + 2 > 5 || c + 2 > 5){ //checks if piece gets pushed off board
        if(board[r + 1][c + 1].get_owner() == 1){ //p1
            if(board[r + 1][c + 1].get_piece() == 's'){ //seed 
                p1seeds++;
            }
            else{ //chick
                p1chicks++;
            }
        }
        else{ //p2
            if(board[r + 1][c + 1].get_piece() == 's'){ //seed 
                p2seeds++;
            }
            else{ //chick
                p2chicks++;
            }
        }
        board[r + 1][c + 1].set_state("empty"); //empties previous space
        return;
    }
    else if(!board[r + 2][c + 2].is_empty()){ //checks if piece is blocking piece from being booped
        return;
    }
    else{ //regular boop must occur
        board[r + 2][c + 2].set_state(board[r + 1][c + 1].get_state()); //moves 1 below and right
        board[r + 1][c + 1].set_state("empty"); //empties previous space
    }
}

void Boop::down(char& ch, int& c, int& r){ //tries to boop space below piece
    if(r + 1 > 5 || board[r + 1][c].is_empty()){ // checks if space below is out of bounds or empty
        return;
    }
    else if(ch == 's' && board[r + 1][c].get_piece() == 'c'){ // checks if new piece is capable of booping other pieces
        return;
    }
    else if(r + 2 > 5){ //checks if piece gets pushed off board
        if(board[r + 1][c].get_owner() == 1){ //p1
            if(board[r + 1][c].get_piece() == 's'){ //seed 
                p1seeds++;
            }
            else{ //chick
                p1chicks++;
            }
        }
        else{ //p2
            if(board[r + 1][c].get_piece() == 's'){ //seed 
                p2seeds++;
            }
            else{ //chick
                p2chicks++;
            }
        }
        board[r + 1][c].set_state("empty"); //empties previous space
        return;
    }
    else if(!board[r + 2][c].is_empty()){ //checks if piece is blocking piece from being booped
        return;
    }
    else{ //regular boop must occur
        board[r + 2][c].set_state(board[r + 1][c].get_state()); //moves 1 below
        board[r + 1][c].set_state("empty"); //empties previous space
    }
}

void Boop::down_left(char& ch, int& c, int& r){//tries to boop space below and to the left of current
    if(r + 1 > 5 || c - 1 < 0 || board[r + 1][c - 1].is_empty()){ // checks if space to bottom left is out of bounds or empty
        return;
    }
    else if(ch == 's' && board[r + 1][c - 1].get_piece() == 'c'){ // checks if new piece is capable of booping other pieces
        return;
    }
    else if(r + 2 > 5 || c - 2 < 0){ //checks if piece gets pushed off board
        if(board[r + 1][c - 1].get_owner() == 1){ //p1
            if(board[r + 1][c - 1].get_piece() == 's'){ //seed 
                p1seeds++;
            }
            else{ //chick
                p1chicks++;
            }
        }
        else{ //p2
            if(board[r + 1][c - 1].get_piece() == 's'){ //seed 
                p2seeds++;
            }
            else{ //chick
                p2chicks++;
            }
        }
        board[r + 1][c - 1].set_state("empty"); //empties previous space
        return;
    }
    else if(!board[r + 2][c - 2].is_empty()){ //checks if piece is blocking piece from being booped
        return;
    }
    else{ //regular boop must occur
        board[r + 2][c - 2].set_state(board[r + 1][c - 1].get_state()); //moves 1 below and left
        board[r + 1][c - 1].set_state("empty"); //empties previous space
    }
}

void Boop::left(char& ch, int& c, int& r){//tries to boop space to the left of current
    if(c - 1 < 0 || board[r][c - 1].is_empty()){ // checks if space to left is out of bounds or empty
        return;
    }
    else if(ch == 's' && board[r][c - 1].get_piece() == 'c'){ // checks if new piece is capable of booping other pieces
        return;
    }
    else if(c - 2 < 0){ //checks if piece gets pushed off board
        if(board[r][c - 1].get_owner() == 1){ //p1
            if(board[r][c - 1].get_piece() == 's'){ //seed 
                p1seeds++;
            }
            else{ //chick
                p1chicks++;
            }
        }
        else{ //p2
            if(board[r][c - 1].get_piece() == 's'){ //seed 
                p2seeds++;
            }
            else{ //chick
                p2chicks++;
            }
        }
        board[r][c - 1].set_state("empty"); //empties previous space
        return;
    }
    else if(!board[r][c - 2].is_empty()){ //checks if piece is blocking piece from being booped
        return;
    }
    else{ //regular boop must occur
        board[r][c - 2].set_state(board[r][c - 1].get_state()); //moves 1 left
        board[r][c - 1].set_state("empty"); //empties previous space
    }
}

void Boop::up_left(char& ch, int& c, int& r){//tries to boop space above and to the left of current
    if(r - 1 < 0 || c - 1 < 0 || board[r - 1][c - 1].is_empty()){ // checks if space above is out of bounds or empty
        return;
    }
    else if(ch == 's' && board[r - 1][c - 1].get_piece() == 'c'){ // checks if new piece is capable of booping other pieces
        return;
    }
    else if(r - 2 < 0 || c - 2 < 0){ //checks if piece gets pushed off board
        if(board[r - 1][c - 1].get_owner() == 1){ //p1
            if(board[r - 1][c - 1].get_piece() == 's'){ //seed 
                p1seeds++;
            }
            else{ //chick
                p1chicks++;
            }
        }
        else{ //p2
            if(board[r - 1][c - 1].get_piece() == 's'){ //seed 
                p2seeds++;
            }
            else{ //chick
                p2chicks++;
            }
        }
        board[r - 1][c - 1].set_state("empty"); //empties previous space
        return;
    }
    else if(!board[r - 2][c - 2].is_empty()){ //checks if piece is blocking piece from being booped
        return;
    }
    else{ //regular boop must occur
        board[r - 2][c - 2].set_state(board[r - 1][c - 1].get_state()); //moves 1 above and left
        board[r - 1][c - 1].set_state("empty"); //empties previous space
    }
}

bool Boop::has_group_of_three()const{
    char direction;
    for(int r = 0; r < 6; r++){ //iterates through rows
        for(int c = 0; c < 6; c++){ //iterates through columns
            for(int i = 0; i < 4; i++){ //iterates through directions
                if(i % 4 == 0) {direction = 'h';}
                else if(i % 4 == 1) {direction = 'v';}
                else if(i % 4 == 2) {direction = 'i';}
                else {direction = 'd';}
                if(is_group_of_three(r, c, direction)){ //checks for any group of 3 @ location and direction
                    return true;
                }
            }
        }
    }
    return false;
}

bool Boop::is_group_of_three(int& r, int& c, char& direction)const{ //r and c give coordinates of center piece, with direction of the group (h, v, i, d)
    int player = 2;
    if(game::next_mover() == HUMAN){
        player = 1;
    }
    if(direction == 'h'){ //horizontal
        if(c - 1 < 0 || c + 1 > 5){ //bound checking
            return false;
        }
        if(board[r][c - 1].get_owner() == player && board[r][c].get_owner() == player && board[r][c + 1].get_owner() == player){ //checks for ownership of three spaces
            return true;
        }
    }
    else if(direction == 'v'){ //vertical
        if(r - 1 < 0 || r + 1 > 5){ //bound checking
            return false;
        }
        if(board[r - 1][c].get_owner() == player && board[r][c].get_owner() == player && board[r + 1][c].get_owner() == player){ //checks for ownership of three spaces
            return true;
        }
    }
    else if(direction == 'i'){ //incline
        if(r - 1 < 0 || c - 1 < 0 || r + 1 > 5 || c + 1 > 5){ //bound checking
            return false;
        }
        if(board[r + 1][c - 1].get_owner() == player && board[r][c].get_owner() == player && board[r - 1][c + 1].get_owner() == player){ //checks for ownership of three spaces
            return true;
        }
    }
    else if(direction == 'd'){ //decline
        if(r - 1 < 0 || c - 1 < 0 || r + 1 > 5 || c + 1 > 5){ //bound checking
            return false;
        }
        if(board[r - 1][c - 1].get_owner() == player && board[r][c].get_owner() == player && board[r + 1][c + 1].get_owner() == player){ //checks for ownership of three spaces
            return true;
        }
    }
    return false; //direction is not valid OR not a group of three
}

bool Boop::eight_on_board()const{
    if(game::next_mover() == HUMAN){ // p1
        if(p1seeds == 0 && p1chicks == 0){ //no pieces left (all on board)
            return true;
        }
    }   
    else{ // p2
        if(p2seeds == 0 && p2chicks == 0){ //no pieces left (all on board)
            return true;
        }
    }
    return false; 
}

void Boop::remove_group(const std::string& move){
    int r = move.at(2) - '1';
    int c = toupper(move.at(1)) - 'A';
    char direction = tolower(move.at(0));
    if(direction == 'h'){ //horizontal
        board[r][c - 1].set_state("empty");
        board[r][c].set_state("empty");
        board[r][c + 1].set_state("empty");
    }
    else if(direction == 'v'){ //vertical
        board[r - 1][c].set_state("empty");
        board[r][c].set_state("empty");
        board[r + 1][c].set_state("empty");
    }
    else if(direction == 'i'){ //incline
        board[r + 1][c - 1].set_state("empty");
        board[r][c].set_state("empty");
        board[r - 1][c + 1].set_state("empty");
    }
    else if(direction == 'd'){ //decline
        board[r - 1][c - 1].set_state("empty");
        board[r][c].set_state("empty");
        board[r + 1][c + 1].set_state("empty");
    }

    if(game::next_mover() == HUMAN){ //player 1
        p1chicks += 3;
    }
    else{ //player 2
        p2chicks += 3;
    }
    turn_type = "newmove";
    game::make_move(move);
}


void Boop::remove_piece(const std::string& move){ //allows player to remove a piece and get a chick (if they have no more pieces left in inventory)
    int r = move.at(1) - '1'; 
    int c = toupper(move.at(0)) - 'A';
    board[r][c].set_state("empty"); //empties space
    if(game::next_mover() == HUMAN){ //player 1
        p1chicks++;
    }
    else{ //player 2
        p2chicks++;
    }
    turn_type = "newmove";
    game::make_move(move);
}

bool Boop::is_game_over()const{
    char direction;
    for(int r = 0; r < 6; r++){ //iterates through each row
        for(int c = 0; c < 6; c++){ //iterates through each column
            for(int i = 0; i < 4; i++){ //goes through each direction
                if(i % 4 == 0) {direction = 'h';}
                else if(i % 4 == 1) {direction = 'v';}
                else if(i % 4 == 2) {direction = 'i';}
                else {direction = 'd';}
                if(is_three_cats(r, c, direction)){ //checks for three cats at direction and space
                    return true;
                }
            }
        }
    }
    return false; //no group of 3 cats found
}

int Boop::evaluate()const{
    char direction;
    bool p1group = false; //variables for storing if a player has group of 3 cats
    bool p2group = false;
    for(int player = 1; player < 3; player++){ //iterates through both players
        for(int r = 0; r < 6; r++){ //iterates through each row
            for(int c = 0; c < 6; c++){ //iterates through each column
                for(int i = 0; i < 4; i++){ //iterates through each direction
                    if(i % 4 == 0) {direction = 'h';}
                    else if(i % 4 == 1) {direction = 'v';}
                    else if(i % 4 == 2) {direction = 'i';}
                    else {direction = 'd';}
                    if(has_three_cats(r, c, direction, player)){ //checks if player has group of three cats
                        if(player == 1){
                            p1group = true;
                        }
                        else{ //player 2
                            p2group = true;
                        }
                    }
                }
            }
        }
    }
    if(p1group == p2group){ //both don't have group of 3 cats OR both have group of 3 cats 
        return 0;
    }
    else if(p1group){ //player 1 wins
        return -1;
    }
    else if(p2group){ //player 2 wins
        return 1;
    }
    return 0; //not necessary, but prevents warnings
}

bool Boop::is_three_cats(int& r, int& c, char& direction)const{
    if(direction == 'h'){ //horizontal
        if(c - 1 < 0 || c + 1 > 5){ //bound checking
            return false;
        }
        if((board[r][c - 1].get_state() == "p1c" && board[r][c].get_state() == "p1c" && board[r][c + 1].get_state() == "p1c") || (board[r][c - 1].get_state() == "p2c" && board[r][c].get_state() == "p2c" && board[r][c + 1].get_state() == "p2c")){ //checks for three chicks in a row of either player
            return true;
        }
    }
    else if(direction == 'v'){ //vertical
        if(r - 1 < 0 || r + 1 > 5){ //bound checking
            return false;
        }
        if((board[r - 1][c].get_state() == "p1c" && board[r][c].get_state() == "p1c" && board[r + 1][c].get_state() == "p1c") || (board[r - 1][c].get_state() == "p2c" && board[r][c].get_state() == "p2c" && board[r + 1][c].get_state() == "p2c")){ //checks for three chicks in a row of either player
            return true;
        }
    }
    else if(direction == 'i'){ //incline
        if(r - 1 < 0 || c - 1 < 0 || r + 1 > 5 || c + 1 > 5){ //bound checking
            return false;
        }
        if((board[r + 1][c - 1].get_state() == "p1c" && board[r][c].get_state() == "p1c" && board[r - 1][c + 1].get_state() == "p1c") || (board[r + 1][c - 1].get_state() == "p2c" && board[r][c].get_state() == "p2c" && board[r - 1][c + 1].get_state() == "p2c")){ //checks for three chicks in a row of either player
            return true;
        }
    }
    else if(direction == 'd'){ //decline
        if(r - 1 < 0 || c - 1 < 0 || r + 1 > 5 || c + 1 > 5){ //bound checking
            return false;
        }
        if((board[r - 1][c - 1].get_state() == "p1c" && board[r][c].get_state() == "p1c" && board[r + 1][c + 1].get_state() == "p1c") || (board[r - 1][c - 1].get_state() == "p2c" && board[r][c].get_state() == "p2c" && board[r + 1][c + 1].get_state() == "p2c")){ //checks for three chicks in a row of either player
            return true;
        }
    }
    return false; //direction is not valid OR not a group of three
}

bool Boop::has_three_cats(int& r, int& c, char& direction, int& player)const{
    if(direction == 'h'){ //horizontal
        if(c - 1 < 0 || c + 1 > 5){ //bound checking
            return false;
        }
        if(player == 1){
            if(board[r][c - 1].get_state() == "p1c" && board[r][c].get_state() == "p1c" && board[r][c + 1].get_state() == "p1c"){ //checks for three chicks in a row of player 1
                return true;
            }
        }
        else{ //player 2
            if(board[r][c - 1].get_state() == "p2c" && board[r][c].get_state() == "p2c" && board[r][c + 1].get_state() == "p2c"){ //checks for three chicks in a row of player 2
                return true;
            }
        }
    }
    else if(direction == 'v'){ //vertical
        if(r - 1 < 0 || r + 1 > 5){ //bound checking
            return false;
        }
        if(player == 1){
            if(board[r - 1][c].get_state() == "p1c" && board[r][c].get_state() == "p1c" && board[r + 1][c].get_state() == "p1c"){ //checks for three chicks in a row of player 1
                return true;
            }
        }
        else{ //player 2
            if(board[r - 1][c].get_state() == "p2c" && board[r][c].get_state() == "p2c" && board[r + 1][c].get_state() == "p2c"){ //checks for three chicks in a row of player 2
                return true;
            }
        }
    }
    else if(direction == 'i'){ //incline
        if(r - 1 < 0 || c - 1 < 0 || r + 1 > 5 || c + 1 > 5){ //bound checking
            return false;
        }
        if(player == 1){
            if(board[r + 1][c - 1].get_state() == "p1c" && board[r][c].get_state() == "p1c" && board[r - 1][c + 1].get_state() == "p1c"){ //checks for three chicks in a row of player 1
                return true;
            }
        }
        else{ //player 2
            if(board[r + 1][c - 1].get_state() == "p2c" && board[r][c].get_state() == "p2c" && board[r - 1][c + 1].get_state() == "p2c"){ //checks for three chicks in a row of player 2
                return true;
            }
        }
    }
    else if(direction == 'd'){ //decline
        if(r - 1 < 0 || c - 1 < 0 || r + 1 > 5 || c + 1 > 5){ //bound checking
            return false;
        }
        if(player == 1){
            if(board[r - 1][c - 1].get_state() == "p1c" && board[r][c].get_state() == "p1c" && board[r + 1][c + 1].get_state() == "p1c"){ //checks for three chicks in a row of player 1
                return true;
            }
        }
        else{ //player 2
            if(board[r - 1][c - 1].get_state() == "p2c" && board[r][c].get_state() == "p2c" && board[r + 1][c + 1].get_state() == "p2c"){ //checks for three chicks in a row of player 2
                return true;
            }
        }
    }
    return false; //direction is not valid OR not a group of three
}