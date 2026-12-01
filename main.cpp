#include "gameplay.h"
#include "FEHLCD.h"
#include "FEHUtility.h"
#include <FEHImages.h>

// Main Menu Function Prototypes
void statistics();
void instructions();
void credits();
//void returnToMainmenu();

// Controls overall program execution
int main()
{
    while (1)
    {
    LCD.Clear(); // Clear the screen
    LCD.SetFontColor(WHITE); // Set font color to white

    FEHImage background; // Create an image object for the background

    background.Open("newmenubackground.png"); // open the background image file

    background.Draw(0, 0); // Draw the background image at the top-left corner of the screen

    // Display subtitle
    LCD.SetFontScale(1.0);
    LCD.WriteAt("Main Menu", 105, 90);

    // Draw four rectangles
    LCD.DrawRectangle(50, 110, 120, 40); // Play Game button
    LCD.DrawRectangle(50, 160, 120, 40); // Statistics button
    LCD.DrawRectangle(170, 110, 120, 40); // Instructions button
    LCD.DrawRectangle(170, 160, 120, 40); // Credits button

    LCD.SetFontColor(DARKOLIVEGREEN); // Set font color to fill rectangles
    LCD.FillRectangle(52, 112, 117, 37); // Fill Play Game button
    LCD.FillRectangle(52, 162, 117, 37); // Fill Statistics button
    LCD.FillRectangle(172, 112, 117, 37); // Fill Instructions button
    LCD.FillRectangle(172, 162, 117, 37); // Fill Credits button

    LCD.SetFontColor(WHITE); // Set font color for button labels
    LCD.SetFontScale(0.85); // Set font scale for button labels

    // Display button labels
    LCD.WriteAt("Play Game", 60, 120);
    LCD.WriteAt("Statistics", 60, 170);
    LCD.WriteAt("Instructions", 170, 120);
    LCD.WriteAt("Credits", 190, 170);

    LCD.Update(); // Update the screen to show the buttons

    float x, y;
        while(!LCD.Touch(&x, &y)) // Wait for a touch input
        {}
        while(LCD.Touch(&x, &y)) // Wait for the touch to be released
        {}
            // Testing if Play Game button was pressed
            if (x >= 50 && x <= 170 && y >= 110 && y <= 150) // Check if touch coordinates are within Play Game button bounds
            {
                playgame();
            }

            // Testing if Statistics button was pressed
            else if (x >= 50 && x <= 170 && y >= 160 && y <= 200) // Check if touch coordinates are within Statistics button bounds
            {
                statistics();
            }

            // Testing if Instructions button was pressed
            else if (x >= 170 && x <= 290 && y >= 110 && y <= 150) // Check if touch coordinates are within Instructions button bounds
            {
                instructions();
            }

            // Testing if Credits button was pressed
            else if (x >= 170 && x <= 290 && y >= 160 && y <= 200) // Check if touch coordinates are within Credits button bounds
            {
                credits();
            }

        LCD.Update(); // Update the screen to check for touch input

    }
}

// Display game statistics
void statistics()
{
    float x_position,y_position; // Variables to store touch coordinates
    float x_trash, y_trash; // Variables to store touch coordinates for release detection

    LCD.Clear(); // Clear the screen
    LCD.SetFontColor(WHITE); // Set font color to white

    LCD.SetFontScale(1.25); // Set font scale for the title
    LCD.WriteAt("Statistics", 100, 15); //  Display the title

    LCD.SetFontScale(1.0); // Set font scale for the statistics
    LCD.WriteAt("High Score: 0", 20, 70); // Display high score with placeholder value
    LCD.WriteAt("Total Kills: 0", 20, 100); // Display total kills with placeholder value
    LCD.WriteAt("Highest Level: 1", 20, 130); // Display highest level reached with placeholder value

    LCD.Update(); // Update the screen to show the statistics
    //returnTomainmenu(); // Call function to display back button and wait for user input
    
    while(!LCD.Touch(&x_position, &y_position))
    {}
    while(LCD.Touch(&x_trash, &y_trash))
    {}
}

// Display game instructions
void instructions()
{
    float x_position,y_position; // Variables to store touch coordinates
    float x_trash, y_trash; // Variables to store touch coordinates for release detection

    LCD.Clear(); // Clear the screen
    LCD.SetFontColor(WHITE); // Set font color to white

    LCD.SetFontScale(1.25); // Set font scale for the title
    LCD.WriteAt("Instructions", 80, 15); //

    // Display instructions with smaller font scale
    LCD.SetFontScale(0.85);
    LCD.WriteAt("Use arrow keys to move.", 10, 60);
    LCD.WriteAt("Shoot incoming zombies.", 10, 85);
    LCD.WriteAt("Survive each level.", 10, 110);
    LCD.WriteAt("Avoid the zombies.", 10, 135);
    LCD.WriteAt("Press ESC to exit.", 10, 160);

    LCD.Update(); // Update the screen to show the instructions

    while(!LCD.Touch(&x_position, &y_position))
    {}
    while(LCD.Touch(&x_trash, &y_trash))
    {}

    //returnTomainmenu(); // Call function to display back button and wait for user input
}

// Display developer credits
void credits()
{
    float x_position,y_position; // Variables to store touch coordinates
    float x_trash, y_trash; // Variables to store touch coordinates for release detection
    LCD.Clear(); // Clear the screen
    LCD.SetFontColor(WHITE); // Set font color to white

    LCD.SetFontScale(1.25); // Set font scale for the title
    LCD.WriteAt("Credits", 115, 15); // Display the title

    LCD.SetFontScale(1.0); // Set font scale for the credits
    LCD.WriteAt("Zombie Survival", 70, 60); // Display game name
    LCD.WriteAt("Developed by:", 80, 90); // Display developer credit label
    LCD.WriteAt("Eason Wang", 80, 120); // Display developer name
    LCD.WriteAt("Carson Donley", 80, 145); // Display developer name

    LCD.Update(); // Update the screen to show the credits

    while(!LCD.Touch(&x_position, &y_position))
    {}
    while(LCD.Touch(&x_trash, &y_trash))
    {}
    //returnTomainmenu(); // Call function to display back button and wait for user input
}

// Display back button and wait for user input
/*void returnTomainmenu()
{
    float x, y; // Variables to store touch coordinates

    LCD.SetFontScale(1.0); // Set font scale for the back button

    FEHIcon::Icon back_button; // Create an icon for the back button

    back_button.SetProperties("Back", 100, 190, 120, 40, WHITE, WHITE); // Set properties for the back button

    back_button.Draw(); // Draw the back button on the screen
    LCD.Update(); // Update the screen to show the back button

    while (1) // Loop to wait for user input that keeps repeating until the back button is pressed
    {
        if (LCD.Touch(&x, &y)) // Check if the screen has been touched and get the touch coordinates
        {
            if (back_button.Pressed(x, y, 0)) // Check if the back button was pressed
            {
                back_button.WhilePressed(x, y); // Wait while the back button is being pressed
                return; // Return to the previous menu (main menu)
            }
        }

        LCD.Update(); // Update the screen
    }
}*/