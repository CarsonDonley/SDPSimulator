#include "gameplay.h"
#include "FEHLCD.h"

//Main Menu Function Prototypes
void mainmenu(); 
void playgame();
void statistics();
void instructions();
void credits();
void returnTomainmenu();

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

}