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
void player_move();
void update_objects();
void check_collisions(); 
void update_timer(); 
void draw_game();

int main()
{
    
    while (1) {
        LCD.Update();
        // Never end
    }
    return 0;
}

void mainmenu()
{
    LCD.WriteRC("Main Menu", 1.5, 8.5);

    FEHIcon::Icon [1];
}

void playgame()
{

}