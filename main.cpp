#include "gameplay.h"
#include "FEHLCD.h"
#include "FEHUtility.h"

// Main Menu Function Prototypes
void mainmenu();
void statistics();
void instructions();
void credits();
void returnToMainmenu();

int main()
{
    while (1)
    {
        mainmenu();
    }

    return 0;
}

// Display main menu and handle button selections
void mainmenu()
{
    LCD.Clear(); // Clear the screen

    LCD.SetFontColor(WHITE); // Set font color to white

    LCD.SetFontScale(1.25); // Set font scale for the title
    LCD.WriteAt("ZOMBIE SURVIVAL", 65, 15); // Title of game to the screen

    LCD.SetFontScale(1.0); // Set font scale for the subtitle
    LCD.WriteAt("Main Menu", 105, 55); // Subtitle of game to the screen

    FEHIcon::Icon buttons[4]; // Create an array of 4 buttons for the main menu

    // Set properties for each button
    buttons[0].SetProperties("Play Game", 20, 80, 150, 50, WHITE, WHITE);
    buttons[1].SetProperties("Statistics", 20, 145, 150, 50, WHITE, WHITE);
    buttons[2].SetProperties("Instructions", 170, 80, 150, 50, WHITE, WHITE);
    buttons[3].SetProperties("Credits", 170, 145, 150, 50, WHITE, WHITE);

    LCD.SetFontScale(1.0); // Set font scale for button text

    // Draw buttons
    for (int i = 0; i < 4; i++)
    {
        buttons[i].Draw();
    }

    LCD.Update(); // Update the screen to show the buttons

    float x, y; // Variables to store touch coordinates

    // Wait for user to select a button
    while (1)
    {
        if (LCD.Touch(&x, &y))
        {
            // Play Game button
            if (buttons[0].Pressed(x, y, 0))
            {
                buttons[0].WhilePressed(x, y);

                LCD.Clear(); // Clear the screen

                playgame();

                return;
            }

            // Statistics button
            else if (buttons[1].Pressed(x, y, 0))
            {
              buttons[1].WhilePressed(x, y);

             statistics();
             return;
            }

            // Instructions button
            else if (buttons[2].Pressed(x, y, 0))
            {
                buttons[2].WhilePressed(x, y);

             //instructions
            }

            // Credits button
            else if (buttons[3].Pressed(x, y, 0))
            {
                buttons[3].WhilePressed(x, y);

                //credits
            }
        }

        LCD.Update(); // Update the screen to reflect any changes
        Sleep(0.02); // Sleep for 20 milliseconds
    }
}

void statistics()
{
    LCD.Clear(); // Clear the screen

    LCD.SetFontColor(WHITE); // Set font color to white

    LCD.SetFontScale(1.25); // Set font scale for the title
    LCD.WriteAt("Statistics", 100, 15); // Title of statistics screen
    
    LCD.Update(); // Update the screen to show statistics
}