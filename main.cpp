#include "FEHLCD.h"

//Main Menu Function Prototypes
void mainmenu(); 
void playgame();
void statistics();
void instructions();
void credits();
void returnTomainmenu();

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

int main()
{
    mainmenu();
    while (1) {
        LCD.Update();
        // Never end
    }
    return 0;
}

void mainmenu()
{
    LCD.WriteRC("Main Menu", 1.5, 8.5);

<<<<<<< Updated upstream
    FEHIcon::Icon [1];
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
=======
    FEHIcon::Icon buttons[4]; // Create four buttons for the main menu

    // Set properties for each button
    buttons[0].SetProperties("Play Game", 30, 80, 150, 50, WHITE, WHITE);
    buttons[1].SetProperties("Statistics", 30, 130, 150, 50, WHITE, WHITE);
    buttons[2].SetProperties("Instructions", 180, 80, 150, 50, WHITE, WHITE);
    buttons[3].SetProperties("Credits", 180, 130, 150, 50, WHITE, WHITE);

    for (int i=0; i<4; i++)
    {
        buttons[i].Draw(); // Draw each button to the screen
    }

>>>>>>> Stashed changes
}