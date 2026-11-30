#include "FEHLCD.h"

//Game Play Function Prototypes
void initialize_game();
void initialize_level(); 
void process_key_input(); 
void player_move(int direction);
void update_objects();
void check_collisions(); 
void update_timer(); 
void draw_game();

// declaring game variables
int player_health;
int kills;
int level;
int score;
float time_remaining;

// Player Position
float player_x;
const float player_y = 220;
float player_speed = 3;

void mainmenu()
{
    LCD.WriteRC("Main Menu", 1.5, 8.5);

    FEHIcon::Icon buttons[1];
}

// controls gameplay and calls other gameplay functions when needed
void playgame()
{

}

// initialize game variables and reset player health
void initialize_game() 
{
    // initialzing game variables
    player_health = 100; 
    kills = 0; 
    level = 1; 
    score = 0; 
    time_remaining = 30.0; 
    player_x = 160;

}
// responsible for player movement (left to right)
void player_move(int direction)
{
    player_x += direction * player_speed;

    // prevent player from leaving the screen
    if (player_x < 10)
    {
        player_x = 10;
    }

    if (player_x > 309)
    {
        player_x = 309;
    }
}
//draws game

void draw_game()
{
    LCD.Clear();

    LCD.SetFontColor(BLUE);
    LCD.FillRectangle(player_x - 10, player_y - 10, 20, 20);

    LCD.Update();
}