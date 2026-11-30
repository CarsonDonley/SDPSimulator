#include "FEHLCD.h"

int main()
{
    LCD.WriteRC("Main Menu", 1.5, 8.5);
    
    while (1) {
        LCD.Update();
        // Never end
    }
    return 0;
}