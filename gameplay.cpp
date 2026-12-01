#include "FEHLCD.h"
#include "FEHKeyboard.h"
#include "FEHUtility.h"
#include "gameplay.h"

// Gameplay Function Prototypes
void initialize_game();
void initialize_level();
void process_key_input();
void update_objects();
void check_collisions();
void update_timer();
void draw_game();

// Game Variables
int kills;
int level;
int score;
float time_remaining;

// ==============================
// PLAYER CLASS
// ==============================

class Player
{
private:
    float x; // Player's x-coordinate
    const float y = 220; // Player's y-coordinate (fixed at the bottom of the screen)
    float speed; // Player's movement speed
    int health; // Player's health (0-100)

public:
    // Constructor
    Player() //Initialize player with default values
    {
        x = 160; 
        speed = 3;
        health = 100;
    }

    // Reset player for a new game
    void reset()
    {
        x = 160;
        health = 100;
    }

    // Move player horizontally
    void move(int direction)
    {
        x += direction * speed; // Move player left or right based on direction (-1 for left, 1 for right)

        // Prevent player from leaving the screen
        if (x < 12)
        {
            x = 12;
        }

        if (x > 307)
        {
            x = 307;
        }
    }

    // Reduce player health
    void take_damage(int damage)
    {
        health -= damage;

        if (health < 0) // Ensure health does not go below 0
        {
            health = 0;
        }
    }

    // Check if player is alive
    bool is_alive()
    {
        return health > 0;
    }

    // Return player health
    int get_health()
    {
        return health;
    }

    // Return player x-coordinate
    float get_x()
    {
        return x;
    }

    // Return player y-coordinate
    float get_y()
    {
        return y;
    }

    // Draw player character
    void draw()
    { // Draw player as a simple character with body, head, helmet, eyes, arms, legs, and weapon: Used ai for the player character representation in the game
        // Body
        LCD.SetFontColor(0x556B2F);
        LCD.FillRectangle(x - 8, y - 5, 16, 14);

        // Head
        LCD.SetFontColor(0xDEB887);
        LCD.FillRectangle(x - 6, y - 15, 12, 10);

        // Helmet
        LCD.SetFontColor(0x39472C);
        LCD.FillRectangle(x - 8, y - 18, 16, 5);

        // Eyes
        LCD.SetFontColor(BLACK);
        LCD.FillRectangle(x - 4, y - 12, 2, 2);
        LCD.FillRectangle(x + 2, y - 12, 2, 2);

        // Arms
        LCD.SetFontColor(0xDEB887);
        LCD.FillRectangle(x - 12, y - 4, 4, 10);
        LCD.FillRectangle(x + 8, y - 4, 4, 10);

        // Legs
        LCD.SetFontColor(0x444444);
        LCD.FillRectangle(x - 7, y + 9, 6, 7);
        LCD.FillRectangle(x + 1, y + 9, 6, 7);

        // Weapon
        LCD.SetFontColor(0xAAAAAA);
        LCD.FillRectangle(x - 2, y - 16, 4, 18);
    }
};

// ==============================
// ZOMBIE CLASS
// ==============================

class Zombie
{
private:
    float x;
    float y;
    float speed;
    int health;
    bool alive;

public:
    // Constructor
    Zombie() // Initialize zombie with default values
    {
        x = 0;
        y = 0;
        speed = 1;
        health = 1;
        alive = false;
    }

    // Initialize zombie
    void spawn(float start_x, float start_speed, int start_health)
    {
        x = start_x;
        y = 50;
        speed = start_speed;
        health = start_health;
        alive = true;
    }

    // Move zombie downward
    void move()
    {
        if (alive)
        {
            y += speed;
        }
    }

    // Reduce zombie health
    void take_damage(int damage)
    {
        health -= damage;

        if (health <= 0)
        {
            health = 0;
            alive = false;
        }
    }

    // Check if zombie is alive
    bool is_alive()
    {
        return alive;
    }

    // Return zombie x-coordinate
    float get_x()
    {
        return x;
    }

    // Return zombie y-coordinate
    float get_y()
    {
        return y;
    }

    // Draw zombie character
    void draw()
    {
        if (!alive)
        {
            return;
        }

        // Head
        LCD.SetFontColor(0x8DB600);
        LCD.FillRectangle(x - 6, y - 12, 12, 10);

        // Body
        LCD.SetFontColor(0x526B34);
        LCD.FillRectangle(x - 8, y - 2, 16, 12);

        // Eyes
        LCD.SetFontColor(RED);
        LCD.FillRectangle(x - 4, y - 9, 2, 2);
        LCD.FillRectangle(x + 2, y - 9, 2, 2);

        // Arms
        LCD.SetFontColor(0x8DB600);
        LCD.FillRectangle(x - 12, y, 4, 10);
        LCD.FillRectangle(x + 8, y, 4, 10);

        // Legs
        LCD.SetFontColor(0x444444);
        LCD.FillRectangle(x - 7, y + 10, 6, 7);
        LCD.FillRectangle(x + 1, y + 10, 6, 7);
    }
};

// ==============================
// GAME OBJECTS
// ==============================

Player player;

const int max_zombies = 20;
int num_zombies = 5;

Zombie zombies[max_zombies];

// ==============================
// GAMEPLAY FUNCTIONS
// ==============================

// Controls gameplay and calls other gameplay functions
void playgame()
{
    initialize_game();
    initialize_level();

    while (player.is_alive())
    {
        process_key_input();
        update_objects();
        draw_game();

        // Exit gameplay when Escape is pressed
        if (Keyboard.isPressed(KEY_ESCAPE))
        {
            break;
        }

        Sleep(0.02);
    }
}

// Initialize game variables and reset player
void initialize_game()
{
    player.reset();

    kills = 0;
    level = 1;
    score = 0;
    time_remaining = 30.0;
}

// Initialize zombies for the current level
void initialize_level()
{
    num_zombies = 5;

    for (int i = 0; i < num_zombies; i++)
    {
        zombies[i].spawn(40 + i * 60, 0.5, 1);
    }

    time_remaining = 30.0;
}

// Detect keyboard input for player movement
void process_key_input()
{
    if (Keyboard.isPressed(KEY_LEFT))
    {
        player.move(-1);
    }
    else if (Keyboard.isPressed(KEY_RIGHT))
    {
        player.move(1);
    }
}

// Update positions of game objects
void update_objects()
{
    for (int i = 0; i < num_zombies; i++)
    {
        if (zombies[i].is_alive())
        {
            zombies[i].move();

            // Remove zombies that reach the bottom
            if (zombies[i].get_y() > 222)
            {
                zombies[i].take_damage(100);
            }
        }
    }
}

// Draw all game objects and statistics
void draw_game()
{
    LCD.Clear();
    LCD.SetFontScale(1.0);

    // Draw player
    player.draw();

    // Draw zombies
    for (int i = 0; i < num_zombies; i++)
    {
        zombies[i].draw();
    }

    // Display statistics
    LCD.SetFontColor(WHITE);

    LCD.WriteAt("HP:", 5, 5);
    LCD.WriteAt(player.get_health(), 45, 5);

    LCD.WriteAt("Score:", 190, 5);
    LCD.WriteAt(score, 265, 5);

    LCD.WriteAt("Level:", 5, 25);
    LCD.WriteAt(level, 80, 25);

    LCD.Update();
}