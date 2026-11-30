#include "gameplay.h"
#include "FEHLCD.h"
#include "FEHUtility.h"

// Main Menu Function Prototypes
void mainmenu();
void statistics();
void instructions();
void credits();
void returnToMainmenu();

// Controls overall program execution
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

    // Display title
    LCD.SetFontScale(1.25);
    LCD.WriteAt("ZOMBIE SURVIVAL", 65, 15);

    // Display subtitle
    LCD.SetFontScale(1.0);
    LCD.WriteAt("Main Menu", 105, 55);

    // Create four menu buttons
    FEHIcon::Icon buttons[4];

    buttons[0].SetProperties("Play Game", 10, 80, 145, 50, WHITE, WHITE);
    buttons[1].SetProperties("Statistics", 10, 145, 145, 50, WHITE, WHITE);
    buttons[2].SetProperties("Instructions", 165, 80, 145, 50, WHITE, WHITE);
    buttons[3].SetProperties("Credits", 165, 145, 145, 50, WHITE, WHITE);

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
                instructions();
                return;
            }

            // Credits button
            else if (buttons[3].Pressed(x, y, 0))
            {
                buttons[3].WhilePressed(x, y);
                credits();
                return;
            }
        }

        LCD.Update();
        Sleep(0.02);
    }
}

// Display game statistics
void statistics()
{
    LCD.Clear();
    LCD.SetFontColor(WHITE);

    LCD.SetFontScale(1.25);
    LCD.WriteAt("Statistics", 100, 15);

    LCD.SetFontScale(1.0);
    LCD.WriteAt("High Score: 0", 20, 70);
    LCD.WriteAt("Total Kills: 0", 20, 100);
    LCD.WriteAt("Highest Level: 1", 20, 130);

    returnTomainmenu();
}

// Display game instructions
void instructions()
{
    LCD.Clear();
    LCD.SetFontColor(WHITE);

    LCD.SetFontScale(1.25);
    LCD.WriteAt("Instructions", 80, 15);

    LCD.SetFontScale(0.85);
    LCD.WriteAt("Use arrow keys to move.", 10, 60);
    LCD.WriteAt("Shoot incoming zombies.", 10, 85);
    LCD.WriteAt("Survive each level.", 10, 110);
    LCD.WriteAt("Avoid the zombies.", 10, 135);
    LCD.WriteAt("Press ESC to exit.", 10, 160);

    returnTomainmenu();
}

// Display developer credits
void credits()
{
    LCD.Clear();
    LCD.SetFontColor(WHITE);

    LCD.SetFontScale(1.25);
    LCD.WriteAt("Credits", 115, 15);

    LCD.SetFontScale(1.0);
    LCD.WriteAt("Zombie Survival", 70, 60);
    LCD.WriteAt("Developed by:", 80, 90);
    LCD.WriteAt("Eason Wang", 80, 120);
    LCD.WriteAt("Carson Donley", 80, 145);

    returnTomainmenu();
}

// Display back button and wait for user input
void returnTomainmenu()
{
    float x, y;

    LCD.SetFontScale(1.0);

    FEHIcon::Icon back_button;

    back_button.SetProperties(
        "Back", 100, 190, 120, 40, WHITE, WHITE
    );

    back_button.Draw();
    LCD.Update();

    while (1)
    {
        if (LCD.Touch(&x, &y))
        {
            if (back_button.Pressed(x, y, 0))
            {
                back_button.WhilePressed(x, y);
                return;
            }
        }

        LCD.Update();
        Sleep(0.02);
    }
}