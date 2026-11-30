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