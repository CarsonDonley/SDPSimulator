#include "FEHLCD.h"
#include "FEHKeyboard.h"
#include "FEHUtility.h"
#include "gameplay.h"

// Gameplay Function Prototypes
void initialize_game();
void initialize_level();
void process_key_input();
void player_move(int direction);
void update_objects();
void check_collisions();
void update_timer();
void draw_game();

// Declaring game variables
int player_health;
int kills;
int level;
int score;
float time_remaining;

// Player Position
float player_x;
const float player_y = 220;
float player_speed = 3;

// Controls gameplay and calls other gameplay functions
void playgame()
{
    initialize_game();

    while (player_health > 0)
    {
        process_key_input();
        draw_game();

        if (Keyboard.isPressed(KEY_ESCAPE))
        {
            break;
        }

        Sleep(0.02);
    }
}

// Initialize game variables and reset player health
void initialize_game()
{
    player_health = 100;
    kills = 0;
    level = 1;
    score = 0;
    time_remaining = 30.0;
    player_x = 160;
}

// Responsible for horizontal player movement
void player_move(int direction)
{
    player_x += direction * player_speed;

    // Prevent player from leaving the screen
    if (player_x < 10)
    {
        player_x = 10;
    }

    if (player_x > 309)
    {
        player_x = 309;
    }
}

// draws the game
void draw_game()
{
    LCD.Clear();

    LCD.SetFontColor(BLUE);
    LCD.FillRectangle(player_x - 10, player_y - 10, 20, 20);

    LCD.Update();
}

// detects keyboard input for player movement
void process_key_input()
{
    if (Keyboard.isPressed(KEY_LEFT))
    {
        player_move(-1);
    }
    else if (Keyboard.isPressed(KEY_RIGHT))
    {
        player_move(1);
    }
}