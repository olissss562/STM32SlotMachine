#include <gui/screen1_screen/Screen1View.hpp>
#include <texts/TextKeysAndLanguages.hpp> // Needed for text IDs
#include <images/BitmapDatabase.hpp>      // Needed for image IDs
#include <stdlib.h>                       // For rand() and srand()

Screen1View::Screen1View() :
    currentState(STATE_IDLE),
    spinTimer(0),
    stopIndex(0),
    randomSeedCounter(0) // NEW: Start the stopwatch at 0
{
    // Load your EXACT image IDs into the array
    symbolBitmaps[0] = BITMAP_VYTO_ID;
    symbolBitmaps[1] = BITMAP_STEHLIK_ID;
    symbolBitmaps[2] = BITMAP_CIGORES_ID;
}

void Screen1View::setupScreen()
{
    Screen1ViewBase::setupScreen();

    output_area.setTypedText(touchgfx::TypedText(T_T_EMPTYTEXT));
    output_area.invalidate();
}

void Screen1View::tearDownScreen()
{
    Screen1ViewBase::tearDownScreen();
}

// Triggered by your interaction in TouchGFX Designer
void Screen1View::spinButtonPressed()
{
    if (currentState == STATE_IDLE)
    {
        // Clear previous text
        output_area.setTypedText(touchgfx::TypedText(T_T_EMPTYTEXT));
        output_area.invalidate();

        // NEW: Seed the randomizer based on the EXACT frame the human tapped the screen!
        srand(randomSeedCounter);

        // --- THE CASINO LOGIC (RIGGED WIN RATE) ---
        int winChance = rand() % 100; // Roll a number from 0 to 99

        if (winChance < 35)
        {
            // 35% Chance: FORCE A WIN!
            int winningFace = rand() % NUM_SYMBOLS;
            targetReelValues[0] = winningFace;
            targetReelValues[1] = winningFace;
            targetReelValues[2] = winningFace;
        }
        else
        {
            // 65% Chance: FORCE A LOSS!
            targetReelValues[0] = rand() % NUM_SYMBOLS;
            targetReelValues[1] = rand() % NUM_SYMBOLS;

            // Keep picking the 3rd face until it guarantees they don't all match
            do {
                targetReelValues[2] = rand() % NUM_SYMBOLS;
            } while (targetReelValues[0] == targetReelValues[1] && targetReelValues[1] == targetReelValues[2]);
        }
        // ------------------------------------------

        currentState = STATE_SPINNING;
        spinTimer = 60;
        stopIndex = 0;
    }
}

// Called automatically ~60 times a second
void Screen1View::handleTickEvent()
{
    // NEW: Let the stopwatch run forever in the background
    randomSeedCounter++;

    if (currentState == STATE_SPINNING || currentState == STATE_STOPPING)
    {
        // 1. Visually blur/spin the reels with random faces
        if (stopIndex < 1) {
            vyto.setBitmap(touchgfx::Bitmap(symbolBitmaps[rand() % NUM_SYMBOLS]));
            vyto.invalidate();
        }
        if (stopIndex < 2) {
            steh.setBitmap(touchgfx::Bitmap(symbolBitmaps[rand() % NUM_SYMBOLS]));
            steh.invalidate();
        }
        if (stopIndex < 3) {
            cigo.setBitmap(touchgfx::Bitmap(symbolBitmaps[rand() % NUM_SYMBOLS]));
            cigo.invalidate();
        }

        // 2. Countdown timer
        spinTimer--;

        if (spinTimer <= 0)
        {
            // 3. LOCK the reel onto the predetermined rigged face!
            if (stopIndex == 0) {
                reelValues[0] = targetReelValues[0];
                vyto.setBitmap(touchgfx::Bitmap(symbolBitmaps[reelValues[0]]));
                vyto.invalidate();
            } else if (stopIndex == 1) {
                reelValues[1] = targetReelValues[1];
                steh.setBitmap(touchgfx::Bitmap(symbolBitmaps[reelValues[1]]));
                steh.invalidate();
            } else if (stopIndex == 2) {
                reelValues[2] = targetReelValues[2];
                cigo.setBitmap(touchgfx::Bitmap(symbolBitmaps[reelValues[2]]));
                cigo.invalidate();
            }

            currentState = STATE_STOPPING;
            stopIndex++;

            if (stopIndex >= 3)
            {
                currentState = STATE_IDLE; // All stopped!
                checkWinCondition();
            }
            else
            {
                spinTimer = 30; // Suspense timer for the next reel
            }
        }
    }
}

void Screen1View::checkWinCondition()
{
    // Did all 3 reels land on the exact same face?
    if (reelValues[0] == reelValues[1] && reelValues[1] == reelValues[2])
    {
        // WINNER!
        output_area.setTypedText(touchgfx::TypedText(T_T_WINTEXT));
    }
    else
    {
        // LOSE!
        output_area.setTypedText(touchgfx::TypedText(T_T_LOSETEXT));
    }

    // Redraw the text on the screen
    output_area.invalidate();
}
