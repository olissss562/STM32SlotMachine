#ifndef SCREEN1VIEW_HPP
#define SCREEN1VIEW_HPP

#include <gui_generated/screen1_screen/Screen1ViewBase.hpp>
#include <gui/screen1_screen/Screen1Presenter.hpp>

// Define the states of our slot machine
typedef enum {
    STATE_IDLE,
    STATE_SPINNING,
    STATE_STOPPING
} SlotState;

class Screen1View : public Screen1ViewBase
{
public:
    Screen1View();
    virtual ~Screen1View() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

    // The game loop that runs every frame
    virtual void handleTickEvent();

    // The function triggered by your TouchGFX button
    virtual void spinButtonPressed();

protected:
    SlotState currentState;
    int spinTimer;
    int stopIndex;
    int reelValues[3];       // The final locked symbols
    int targetReelValues[3]; // The predetermined outcome (rigged!)

    int randomSeedCounter;   // NEW: Our high-speed stopwatch

    // Array to hold the Bitmap IDs of your faces
    static const int NUM_SYMBOLS = 3;
    uint16_t symbolBitmaps[NUM_SYMBOLS];

    void checkWinCondition();
};

#endif // SCREEN1VIEW_HPP
