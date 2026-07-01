#if 0
#ifndef DRINKINTERFACE_H
#define DRINKINTERFACE_H

#include "GameState.h"  // For DrinkType and DialogueTone enums

class DrinkInterface {
public:
    // Callback function type for when a drink is served
    typedef void (*DrinkServedCallback)(DrinkType drink, DialogueTone tone);
    
private:
    DrinkServedCallback callback;

public:
    DrinkInterface(DrinkServedCallback callbackFunc);
    
    // Allow player to select a drink type
    void SelectDrink(DrinkType drink);
    
    // Allow player to select a tone
    void SelectTone(DialogueTone tone);
    
    // Serve the drink with the selected tone - calls the callback
    void ServeDrink(DrinkType drink, DialogueTone tone);
    
    // Convenience method to serve a drink with a tone in one call
    void OnDrinkServed(DrinkType drink, DialogueTone tone);
};

#endif // DRINKINTERFACE_H
#endif