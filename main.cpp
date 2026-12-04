#include <FEHLCD.h>
#include <FEHUtility.h>
#include <FEHImages.h>
#include <FEHKeyboard.h>

// Main Menu Function Prototypes
void statistics();
void instructions();
void credits();
void returnTomainmenu();

//Gameplay Function Prototypes
void initialize_game();
void initialize_game_variables();
void initialize_level();
void initialize_zombies();
void process_key_input();
void check_collisions();
void check_level_complete();
void update_objects();
void save_stats();
void draw_game();
void playgame();
void death_screen();
void victory_screen();

// Global Game Variables
int kills; // Number of zombies killed
int level; // Current game level
int score; // Player's score
int high_score = 0; // Variable to save player's high score
int high_level = 1; // Variable to save player's highest level
int combined_kills = 0; //Saves number of kills over time
int zombie_count; // initializes number of zombies in each level to assist with spawning zombies function
int next_zombie; // assists as counter variable in spawning zombies function
float time_remaining; // Time remaining for the current level
float x_position, y_position; // Variables to store touch coordinates
float x_trash, y_trash; // Variables to store touch coordinates for release detection
float time_since_last_shot; // Time since the last projectile was fired
float time_of_last_shot; // Time when the last projectile was fired
float zombie_x_positions[10]; // Array to store x-coordinates for zombie spawning
float zombie_speed; // Variable to store zombie speed
float zombie_spawn_interval; // Interval between zombie spawns
float time_of_last_zombie_spawn; // Time since the last zombie was spawned
float zombie_damage; // Damage dealt by zombies to the player
float player_damage; // Damage dealt by the projectile to the zombies
bool buttonPressed = false; // Flag to track if a button has been pressed
bool game_won = false; // Flag to track if the game has been won
bool images_loaded = false; // Flag to track if images have been loaded

FEHImage playerImage; // Image for the player character
FEHImage zombieImage;// Image for the zombie character
FEHImage MenubackgroundImage; // Image for the game background
FEHImage projectileImage; // Image for the projectile
FEHImage lvl1backgroundImage; // Image for level 1 background
FEHImage lvl2backgroundImage; // Image for level 2 background
FEHImage lvl3backgroundImage; // Image for level 3 background
FEHImage victoryScreen; // Image for victory screen background


// Player Class Definition
class Player
{
    private: 
        int x_player; // player x-coordinate
        const int y_player = 220; // player y-coordinate
        int health; // player health
        float speed; // player movement speed
        bool alive; // player alive status

    public:
        // Constructor
        Player()
        {
            x_player = 160;
            health = 100;
            speed = 5.0;
            alive = true;
        }
        void draw()
        {
            playerImage.Draw(x_player-9,y_player-24); // Draw player image compensating for image size
        }
        void move(int direction)
        {
            x_player = x_player + direction * speed; // Update player x-coordinate based on direction and speed
            if (x_player < 12)
            {
                x_player = 12; // prevent player from moving off left edge compensating for image size
            }
            if (x_player > 308)
            {
                x_player = 308; // prevent player from moving off right edge compensating for image size
            }
        }
        int get_x()
        {
            return x_player; // Return player x-coordinate
        }
        int get_y()
        {
            return y_player; // Return player y-coordinate
        }
        int get_health()
        {
            return health; // Return player health
        }

        void take_damage(int damage)
        {
            health -= damage; // Reduce player health by damage amount
            if (health <= 0)
            {
                health = 0; // Set health to 0 if it goes below 0
                alive = false; // Set player alive status to false
            }
        }

        bool is_alive()
        {
            return alive; // Return player alive status
        }
        
        void reset()
        {
            x_player = 160;
            health = 100;
            alive = true;
        }
};

Player player; // player object representing the player character

// Zombie Class Definition
class Zombie
{
    private:
        int x_zombie; // zombie x-coordinate
        float y_zombie; // zombie y-coordinate
        int health; // zombie health
        float speed; // zombie movement speed
        bool alive; // zombie alive status

    public:
        // Constructor
        Zombie()
        {
            x_zombie = 0;
            y_zombie = 0;
            health = 100;
            speed = 1.0;
            alive = false;
        }
        void spawn(int start_x, int start_y, float start_speed)
        {
            x_zombie = start_x; // Set zombie x-coordinate
            y_zombie = start_y; // Set zombie y-coordinate
            speed = start_speed; // Set zombie movement speed
            health = 100; // Set zombie health
            alive = true; // Set zombie alive status to true
        }
        void draw()
        {
            if (alive)
            {
                zombieImage.Draw(x_zombie-12,y_zombie-15); // Draw zombie image compensating for image size
            }
        }
        void move()
        {
            if (alive)
            {
                y_zombie += speed; // Update zombie y-coordinate based on speed
            }
        }
        float get_y()
        {
            return y_zombie; // Return zombie y-coordinate
        }
        float get_x()
        {
            return x_zombie; // Return zombie x-coordinate
        }
        bool is_alive()
        {
            return alive; // Return zombie alive status
        }
        void take_damage(int damage)
        {
            health -= damage; // Reduce zombie health by damage amount
            if (health <= 0)
            {
                health = 0; // Set health to 0 if it goes below 0
                alive = false; // Set zombie alive status to false
            }
        }
        void deactivate()
        {
            alive = false; //Decativates zombies for restarting game
        }
    };

Zombie zombies[10]; // Array of zombie objects representing the zombies in the game

class Projectiles 
{
    private:
        int x_projectile; // projectile x-coordinate
        int y_projectile; // projectile y-coordinate
        float speed; // projectile movement speed
        bool active; // projectile active status
    
    public:
        // Constructor
        Projectiles()
        {
            x_projectile = 0;
            y_projectile = 195; // Set initial y-coordinate for projectile
            speed = 5.0;
            active = false;
        }

        void spawn(int start_x)
        {
            x_projectile = start_x; // Set projectile x-coordinate
            active = true; // Set projectile active status to true
        }

        void move()
        {
            if (active)
            {
                y_projectile -= speed; // Update projectile y-coordinate based on speed
            }
        }
        void draw()
        {
            if (active)
            {
                projectileImage.Draw(x_projectile, y_projectile); // Draw projectile image at its current position
            }
        }
        bool is_active()
        {
            return active; // Return projectile active status
        }
        void deactivate_projectile()
        {
                active = false; // Set projectile active status to false
                y_projectile = 195; // Reset projectile y-coordinate for next spawn
        }
        float get_x()
        {
            return x_projectile; // return the x position of the projectile
        }
        float get_y()
        {
            return y_projectile; // return the y position of the projectile
        }
};
Projectiles projectiles[50]; // Array of projectile objects representing the projectiles in the game

// Controls overall program execution
int main()
{
    while (1)
    {
    LCD.Clear(); // Clear the screen
    LCD.SetFontColor(WHITE); // Set font color to white


    MenubackgroundImage.Open("newmenubackground.png"); // open the background image file

    MenubackgroundImage.Draw(0, 0); // Draw the background image at the top-left corner of the screen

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
    LCD.WriteAt("Play Game", 65, 120);
    LCD.WriteAt("Statistics", 60, 170);
    LCD.WriteAt("Instructions", 170, 120);
    LCD.WriteAt("Credits", 195, 170);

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

void playgame()
{   
    initialize_game(); // Initialize game variables and load images
    initialize_level(); // Initialize the current level and spawn zombies

    while(player.is_alive()) // Continue the game loop while the player is alive
    {
        process_key_input(); // Check for player input and move the player accordingly

        initialize_zombies(); //Call initialize zombies function to spawn zombies at different time intervals

        update_objects(); // Update the positions of all game objects
        draw_game(); // Redraw the game screen with updated positions
        check_collisions(); // Check for collisions between the player and zombies, and the projectiles and zombies
        check_level_complete(); //call function to check if level is complete
        
        time_since_last_shot = TimeNow() - time_of_last_shot; // Update the time since the last projectile was fired

        if (buttonPressed)
        {
            break; //breaks out of game and goes back to main menu
        }

        if (Keyboard.isPressed(KEY_ESCAPE)) // Check if the Escape key is pressed
        {
            break; // Exit the game loop and return to the main menu
        }
        Sleep(0.02); // Pause for a short duration to control game speed
    }
    
    if (!player.is_alive() && !game_won)
    {
        death_screen(); // Display the death screen when the player is dead
    }
    save_stats();
}

// Display game statistics
void statistics()
{   
    LCD.Clear(); // Clear the screen
    LCD.SetFontColor(WHITE); // Set font color to white

    LCD.SetFontScale(1.25); // Set font scale for the title
    LCD.WriteAt("Statistics", 100, 15); //  Display the title

    LCD.SetFontScale(1.0); // Set font scale for the statistics

    //Display high score
    LCD.WriteAt("High Score:", 20, 70);
    LCD.WriteAt(high_score, 160, 70); 

    //Display total kills
    LCD.WriteAt("Total Kills:", 20, 100);
    LCD.WriteAt(combined_kills, 180, 100);

    //Display highest level reached
    LCD.WriteAt("Highest Level:", 20, 130); 
    LCD.WriteAt(high_level, 200, 130);

    LCD.Update(); // Update the screen to show the statistics
    returnTomainmenu(); // Call function to display back button and wait for user input
    
    do
    {
    while(!LCD.Touch(&x_position, &y_position))
    {}
    while(LCD.Touch(&x_trash, &y_trash))
    {}
    if (x_position >= 10 && x_position <= 60 && y_position >= 210 && y_position <= 230) // Check if touch coordinates are within back button bounds
    {
        buttonPressed = true; // Set buttonPressed to true to exit the loop and return to the main menu
    }
    } while(buttonPressed == false);
}

// Display game instructions
void instructions()
{
    LCD.Clear(); // Clear the screen
    LCD.SetFontColor(WHITE); // Set font color to white

    LCD.SetFontScale(1.25); // Set font scale for the title
    LCD.WriteAt("Instructions", 80, 15); //

    // Display instructions with smaller font scale
    LCD.SetFontScale(0.75);
    LCD.WriteAt("Use arrow keys to move.", 10, 55);
    LCD.WriteAt("Character shoots as you move.", 10, 80);
    LCD.WriteAt("Shoot incoming zombies.", 10, 105);
    LCD.WriteAt("Survive each level.", 10, 130);
    LCD.SetFontScale(0.7);
    LCD.WriteAt("Lose health if zombies reach bottom.", 10, 155);
    LCD.SetFontScale(0.75);

    LCD.Update(); // Update the screen to show the instructions
    returnTomainmenu(); // Call function to display back button and wait for user input

    do // Loop until the back button is pressed
    {
    while(!LCD.Touch(&x_position, &y_position))
    {}
    while(LCD.Touch(&x_trash, &y_trash))
    {}
    if (x_position >= 10 && x_position <= 60 && y_position >= 210 && y_position <= 230) // Check if touch coordinates are within back button bounds
    {
        buttonPressed = true; // Set buttonPressed to true to exit the loop and return to the main menu
    }
    } while(buttonPressed == false);
}

// Display developer credits
void credits()
{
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
    returnTomainmenu(); // Call function to display back button and wait for user input

    do
    {
    while(!LCD.Touch(&x_position, &y_position))
    {}
    while(LCD.Touch(&x_trash, &y_trash))
    {}
    if (x_position >= 10 && x_position <= 60 && y_position >= 210 && y_position <= 230) // Check if touch coordinates are within back button bounds
    {
        buttonPressed = true; // Set buttonPressed to true to exit the loop and return to the main menu
    }
    } while(buttonPressed == false);
}

// Display back button in the bottom left corner of the screen
void returnTomainmenu()
{
    LCD.SetFontScale(1.0); // Set font scale for the back button
    LCD.SetFontColor(WHITE); // Set font color for the back button
    LCD.WriteAt("Back", 10, 210); // Display the back button label

    LCD.Update(); // Update the screen to show the back button
}

void death_screen()
{
    LCD.Clear(); // Clear the screen
    LCD.SetFontColor(WHITE); // Set font color to white
    LCD.SetFontScale(1.5);
    LCD.WriteAt("You Died!", 79, 40);

    LCD.SetFontScale(1.0);

    //Write final score to the screen
    LCD.WriteAt("Final Score:", 60, 90);
    LCD.WriteAt(score, 210, 90);

    //Write zombies killed to the screen
    LCD.WriteAt("Zombies Killed:", 60, 120);
    LCD.WriteAt(kills, 250, 120);

    //Write level reached to the screen
    LCD.WriteAt("Level Reached:", 60, 150);
    LCD.WriteAt(level, 250, 150);
    

    LCD.Update(); // Update screen

    returnTomainmenu(); // Call function to display back button and wait for user input

    do
    {
    while(!LCD.Touch(&x_position, &y_position))
    {}
    while(LCD.Touch(&x_trash, &y_trash))
    {}
    if (x_position >= 10 && x_position <= 60 && y_position >= 210 && y_position <= 230) // Check if touch coordinates are within back button bounds
    {
        buttonPressed = true; // Set buttonPressed to true to exit the loop and return to the main menu
    }
    } while(buttonPressed == false);

}
void initialize_game()
{  
    game_won = false;
    buttonPressed = false; //resetting back button boolean value
    player.reset(); //Resetting player position and health
    kills = 0; // Reset kills to 0
    level = 1; // Reset level to 1
    score = 0; // Reset score to 0
    next_zombie = 0; // Reset zombie spawner variable to 0
    time_since_last_shot = 0; //Resetting time since last shot
    time_of_last_shot = TimeNow(); //Setting time of last shot to now
    time_of_last_zombie_spawn = TimeNow(); //Setting time of last zombie spawn to now

    for(int i=0; i<10; i++)
    {
        zombies[i].deactivate(); // deactivates zombies that were left from last level
    }

    for(int i=0; i<50; i++)
    {
        projectiles[i].deactivate_projectile(); //deactivating all remaining projectiles left on the screen
    }

    if (images_loaded == false) // Check if images have already been loaded
    {
        playerImage.Open("small_player.png"); // Load player image
        zombieImage.Open("small_zombie.png"); // Load zombie image
        lvl1backgroundImage.Open("lvl1background.png"); // Load background 1 image
        lvl2backgroundImage.Open("lvl2background.png"); // Load background 2 image
        lvl3backgroundImage.Open("lvl3background.png"); // Load background 3 image
        projectileImage.Open("projectile.png"); // Load projectile image
        victoryScreen.Open("victory_screen.png");
        images_loaded = true; // Set images_loaded to true to prevent reloading
    }
}

void initialize_level()
{

    switch (level) // Determine zombie spawn positions based on the current level
    {
        case 1:
            zombie_x_positions[0] = 100;
            zombie_x_positions[1] = 150;
            zombie_x_positions[2] = 200;

            zombie_count = 3; // set zombie count
            zombie_speed = 1; // Set zombie speed for level 1
            zombie_damage = 40; // Set zombie damage for level 1
            player_damage = 100; // Set player damage for level 1
            zombie_spawn_interval = 2.0; // Set zombie spawn interval for level 1
            break;
        case 2:
            zombie_x_positions[0] = 30;
            zombie_x_positions[1] = 180;
            zombie_x_positions[2] = 130;
            zombie_x_positions[3] = 100;
            zombie_x_positions[4] = 200;

            zombie_count = 5; // set zombie count
            zombie_speed = 1.5; // Set zombie speed for level 2
            zombie_damage = 50; // Set zombie damage for level 2
            player_damage = 50; // Set player damage for level 2
            zombie_spawn_interval = 1.0; // Set zombie spawn interval for level 2
            break;
        case 3:
            zombie_x_positions[0] = 120;
            zombie_x_positions[1] = 70;
            zombie_x_positions[2] = 20;
            zombie_x_positions[3] = 170;
            zombie_x_positions[4] = 70;
            zombie_x_positions[5] = 270;

            zombie_count = 6; // Set zombie count
            zombie_speed = 1.25; // Set zombie speed for level 3
            zombie_damage = 50; // Set zombie damage for level 3
            player_damage = 34; // Set player damage for level 3
            zombie_spawn_interval = 0.5; // Set zombie spawn interval for level 3
            break;
    }
    next_zombie = 0; // initialize zombie spawn counter variable to 0
    time_of_last_zombie_spawn = TimeNow();
}

void initialize_zombies()
{
    if (next_zombie < zombie_count) //Checking if all zombies have been spawned
    {
         if (TimeNow() - time_of_last_zombie_spawn >= zombie_spawn_interval) //Only spawning zombie if zombie spawn interval has passed
        {
            zombies[next_zombie].spawn(zombie_x_positions[next_zombie], 0, zombie_speed);

            next_zombie++; //Incrementing next_zombie counter variable
            time_of_last_zombie_spawn = TimeNow();
        }
    }
}
void draw_game()
{
    LCD.Clear(); // clear the screen

    switch (level) // Switch case statement to update level background screen
    {
        case 1:
        lvl1backgroundImage.Draw(0, 0); // Draw the level 1 background image
        break;

        case 2:
        lvl2backgroundImage.Draw(0,0); // Draw the level 2 background image
        break;

        case 3:
        lvl3backgroundImage.Draw(0,0); // Draw the level 3 background image
        break;
    }

    player.draw(); //Call the draw function for the player

    for (int i = 0; i < 10; i++) // Loop through all projectiles
    {
        if (projectiles[i].is_active()) // Check if the projectile is active
        {
            projectiles[i].draw(); // Call the draw function for the projectile
        }
    }

    for (int i = 0; i < 10; i++) // Drawing Zombies to screen
    {
    zombies[i].draw();
    }

    LCD.SetFontScale(1.0); // Set font scale for game screen labels
    LCD.SetFontColor(WHITE); // Set font color for game screen labels

    LCD.WriteAt("HP:", 5, 5); // Display player health label
    LCD.WriteAt(player.get_health(), 45, 5); // Display player health value

    LCD.WriteAt("Score:", 190, 5); // Display score label
    LCD.WriteAt(score, 265, 5); // Display score value

    LCD.WriteAt("Level:", 5, 25); // Display level label
    LCD.WriteAt(level, 80, 25); // Display level value
    
    LCD.Update(); // Update the screen to show the game elements
}

void process_key_input()
{
    if (Keyboard.isPressed(KEY_LEFT)) // Check if left arrow key is pressed
    {
        player.move(-1); // Move player left
    }
    if (Keyboard.isPressed(KEY_RIGHT)) // Check if right arrow key is pressed
    {
        player.move(1); // Move player right
    }
    if ((Keyboard.isPressed(KEY_LEFT) || Keyboard.isPressed(KEY_RIGHT)) && time_since_last_shot >= 0.2) // Spawn projectile when either left or right arrow key is pressed and cooldown time has passed
    {
        for (int i = 0; i < 50; i++) // Loop through all projectiles
        {
            if (!projectiles[i].is_active()) // Check if the projectile is not active
            {
                projectiles[i].spawn(player.get_x()); // Spawn projectile at player's position
                time_of_last_shot = TimeNow(); // Reset time of last shot
                break; // Exit the loop once a inactive projectile is found and spawned
            }
        }
    }
}

void check_level_complete()
{
    int dead_zombies = 0;
    for (int i=0; i<zombie_count; i++) //checking if all zombies for the level are alive or not
    {
        if(!zombies[i].is_alive()) // Incrememnting dead zombies
        {
            dead_zombies ++;
        }

        if(dead_zombies == zombie_count &&
        next_zombie == zombie_count &&
        player.is_alive())
        {
            if (level<3) // making sure levels does not exceed 3 levels
            {
            level++; // incrementing levels

            //Displaying screen to show that next level is coming
            LCD.Clear();
            LCD.SetBackgroundColor(BLACK);
            LCD.WriteAt("Level", 100, 100);
            LCD.WriteAt(level, 180, 100);
            LCD.Update();
            Sleep(1.0);

            initialize_level(); //calling initialize level function
            }

            else
            {
                victory_screen();
            }
        }
}
}

void update_objects()
{
    for (int i = 0; i < 10; i++) // Loop through all zombies
    {
        if (zombies[i].is_alive()) // Check if the zombie is alive
        {
            zombies[i].move(); // Move the zombie down the screen
        }
    }
    
    for (int i = 0; i < 50; i++) // Loop through all projectiles
    {
        if (projectiles[i].is_active()) // Check if the projectile is active
        {
            projectiles[i].move(); // Move the projectile up the screen
            
            if (projectiles[i].get_y() <= 0)
                {
                    projectiles[i].deactivate_projectile(); // Deactivate the projectile if it moves off the top of the screen
                }
         }
    }
}

void check_collisions()
{
    for (int i = 0; i<10; i++) // Loop through all zombies
    {
        if (zombies[i].is_alive()) // check if each zombie is alive
        {
            if (zombies[i].get_y() >= player.get_y())  
            {
                player.take_damage(zombie_damage); // Reduce player health by zombie damage
                    zombies[i].deactivate(); // Kill the zombie upon collision with the player
            }
        }
    }
        for (int i = 0; i<50; i++) // loop through all projectiles
        {
            if (projectiles[i].is_active()) //checks if projectile is active
            {
                for (int j = 0; j<10; j++)
                {
                    if(zombies[j].is_alive()) //checks if zombie is alive 
                    {
                        // Checks if projectile and zombie positions overlap in x and y
                        if(projectiles[i].get_x() >= zombies[j].get_x()-12 && projectiles[i].get_x() <= zombies[j].get_x() + 12 
                            && projectiles[i].get_y() >= zombies[j].get_y() -15 && projectiles[i].get_y() <= zombies[j].get_y()+15)
                            {
                                zombies[j].take_damage(player_damage); //Zombie takes damage set in player_damage variable
                                projectiles[i].deactivate_projectile(); //Projectile deactivates when it hits a zombie

                                if (!zombies[j].is_alive()) //Check if zombie is dead
                                {
                                    kills++;
                                    score += 100;
                                }
                            }
                   
                    }
                }
            }
         }
}

void save_stats()
{
    
    if(level > high_level)
    {
        high_level = level;
    }

    if(score > high_score)
    {
        high_score = score;
    }

    combined_kills += kills;
}

void victory_screen()
{
    LCD.Clear(); // Clear Screen
    game_won = true; //setting value of game won boolean variable to true
    victoryScreen.Draw(0,0); //Drawing victory screen as background

    LCD.SetFontColor(WHITE); //Setting font color for displaying stats on victory screen
    LCD.SetFontScale(1.0); //Setting font scale for displaying stats on victory screen

    //Displaying score of Round
    LCD.WriteAt("Score:",40,100); 
    LCD.WriteAt(score, 110, 100);

    //Displaying Final Health
    LCD.WriteAt("Final Health:", 40, 130); 
    LCD.WriteAt(player.get_health(), 200, 130);

    //Displaying Kills
    LCD.WriteAt("Zombies Killed:", 40,160);
    LCD.WriteAt(kills, 220, 160);

    returnTomainmenu(); // Call function to display back button and wait for user input

    do
    {
        while(!LCD.Touch(&x_position, &y_position))
            {}
        while(LCD.Touch(&x_trash, &y_trash))
            {}
        if (x_position >= 10 && x_position <= 60 && y_position >= 210 && y_position <= 230) // Check if touch coordinates are within back button bounds
            {
                buttonPressed = true; // Set buttonPressed to true to exit the loop and return to the main menu
            }
    } while(buttonPressed == false);
}