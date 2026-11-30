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
void draw_player();

// Game Variables
int player_health;
int kills;
int level;
int score;
float time_remaining;

// Player Variables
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
    if (player_x < 12)
    {
        player_x = 12;
    }

    if (player_x > 307)
    {
        player_x = 307;
    }
}

// Detect keyboard input for player movement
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

// Draw all game objects and statistics
void draw_game()
{
    LCD.Clear();

    draw_player();

    // Display statistics
    LCD.SetFontColor(WHITE);

    LCD.WriteAt("Health:", 5, 5);
    LCD.WriteAt(player_health, 90, 5);

    LCD.WriteAt("Score:", 200, 5);
    LCD.WriteAt(score, 275, 5);

    LCD.WriteAt("Level:", 5, 25);
    LCD.WriteAt(level, 90, 25);

    LCD.Update();
}

// Draw the player's character using multiple shapes
void draw_player()
{
    // Body
    LCD.SetFontColor(0x556B2F);
    LCD.FillRectangle(player_x - 8, player_y - 5, 16, 14);

    // Head
    LCD.SetFontColor(0xDEB887);
    LCD.FillRectangle(player_x - 6, player_y - 15, 12, 10);

    // Helmet
    LCD.SetFontColor(0x39472C);
    LCD.FillRectangle(player_x - 8, player_y - 18, 16, 5);

    // Eyes
    LCD.SetFontColor(BLACK);
    LCD.FillRectangle(player_x - 4, player_y - 12, 2, 2);
    LCD.FillRectangle(player_x + 2, player_y - 12, 2, 2);

    // Arms
    LCD.SetFontColor(0xDEB887);
    LCD.FillRectangle(player_x - 12, player_y - 4, 4, 10);
    LCD.FillRectangle(player_x + 8, player_y - 4, 4, 10);

    // Legs
    LCD.SetFontColor(0x444444);
    LCD.FillRectangle(player_x - 7, player_y + 9, 6, 7);
    LCD.FillRectangle(player_x + 1, player_y + 9, 6, 7);

    // Weapon
    LCD.SetFontColor(0xAAAAAA);
    LCD.FillRectangle(player_x - 2, player_y - 16, 4, 18);
}