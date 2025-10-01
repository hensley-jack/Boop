# Boop Game (Class Project)

Boop is a simple, terminal based game where two players will take turns placing pieces on the board. To win, a player must upgrade 3 seeds to chicks, and place them in a row.

How to play:

-Both players start with 8 seeds.
-To place a seed, enter your move using the format pCr (piece, column row) -[s or c, A - F, 1 - 6]
-Be careful not to boop your own pieces! (Or do! The booping feature can be helpful to yourself)

-3 seeds placed in a row results in 3 chicks. (They will be removed from the board and placed in player's inventory)
-To turn a group of 3 seeds into 3 chicks, use the format dCr, with d representing the direction of the group. [h - horizontal, v - vertical, i - incline, d - decline]

-3 chicks placed wins the game! 

How to run:

-compile: g++ -Wall *.cpp
-run: ./a.out

My Contributions:
-Fully designed boop.cpp (main gameplay mechanics), boop.h, space.h.

-This project was one of the largest I worked on, spending 30+ hours designing, implementing, debugging, and testing. I learned a lot working on this 
 and the skill that I improved the most while building this was definitely debugging. Additionally, this project solidified my understanding and ability
 to work with object-oritented programming. 

Gameplay:
![Boop gameplay](boopgameplay.png)

