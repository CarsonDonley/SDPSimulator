#include "gameplay.h"
#include "FEHLCD.h"
#include "FEHUtility.h"

// Main Menu Function Prototypes
void mainmenu();
void statistics();
void instructions();
void credits();
void returnTomainmenu();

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
    LCD.Clear();

    LCD.SetFontColor(WHITE);

    LCD.SetFontScale(1.75);
    LCD.WriteRC("ZOMBIE SURVIVAL", 0.5, 8.5);

    LCD.SetFontScale(1.5);
    LCD.WriteRC("Main Menu", 1.5, 8.5);

    FEHIcon::Icon buttons[4];

    // Set properties for each button
    buttons[0].SetProperties("Play Game", 20, 80, 150, 50, WHITE, WHITE);
    buttons[1].SetProperties("Statistics", 20, 145, 150, 50, WHITE, WHITE);
    buttons[2].SetProperties("Instructions", 170, 80, 150, 50, WHITE, WHITE);
    buttons[3].SetProperties("Credits", 170, 145, 150, 50, WHITE, WHITE);

    LCD.SetFontScale(1.0);

    // Draw buttons
    for (int i = 0; i < 4; i++)
    {
        buttons[i].Draw();
    }

    LCD.Update();

    float x, y;

    // Wait for user to select a button
    while (1)
    {
        if (LCD.Touch(&x, &y))
        {
            // Play Game button
            if (buttons[0].Pressed(x, y, 0))
            {
                buttons[0].WhilePressed(x, y);

                LCD.Clear();

                playgame();

                return;
            }

            // Statistics button
            else if (buttons[1].Pressed(x, y, 0))
            {
                buttons[1].WhilePressed(x, y);

                // statistics();
                // Implement later
            }

            // Instructions button
            else if (buttons[2].Pressed(x, y, 0))
            {
                buttons[2].WhilePressed(x, y);

                // instructions();
                // Implement later
            }

            // Credits button
            else if (buttons[3].Pressed(x, y, 0))
            {
                buttons[3].WhilePressed(x, y);

                // credits();
                // Implement later
            }
        }

        LCD.Update();
        Sleep(0.02);
    }
}