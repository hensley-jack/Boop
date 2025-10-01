//************************************************************************************************************************************************************************************************************************************************************
//
//  File:     space.h
//
//  Author:   Jack Hensley
//  Email:    jh652123@ohio.edu
//
//  Usage:    Allows for spaces in a board game to hold various states. 
//            Default state is "empty", but due to this class's flexibility,
//            any string could be set as the state of the space.
//************************************************************************************************************************************************************************************************************************************************************

#include <iostream>
#include <iomanip>

#ifndef SPACE_H
#define SPACE_H

class Space{
    public:
        /**
        * @brief space constructor
        */     
        Space() {state = "empty";}

        /**
        * @brief state setter for space
        * 
        * @param s - string containing the state to set the space to
        */     
        void set_state(std::string s) {state = s;}

        /**
        * @brief state getter for space
        * 
        * @return std::string - returns the state of the space
        */     
        std::string get_state()const {return state;}

        /**
        * @brief piece getter for space
        * 
        * @return char - returns type of piece
        */  
        char get_piece()const {return state.at(2);}

        /**
        * @brief owner getter for space
        * 
        * @return int - 0 if empty, 1 for player 1, 2 for player 2
        */  
        int get_owner()const {if(is_empty()){return 0;} else if(state.at(1) == '1'){return 1;} else{return 2;}}

        /**
        * @brief checks is space is empty
        * 
        * @return bool - returns true if empty, false is not
        */     
        bool is_empty()const {if(state == "empty"){return true;} else{return false;}}

    private:
        std::string state; //Boop can set the state of its spaces to one of the following: empty, p1s, p1c, p2s, or p2c
};

#endif