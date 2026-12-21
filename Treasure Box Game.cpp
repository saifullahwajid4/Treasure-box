// Treasure Box Challenge - Programming Fundamentals (BSCS Semester 1)
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>
using namespace std;

const int NUM_BOXES = 5;
const int MAX_ATTEMPTS = 3;
const int WIN_SCORE = 100;
const int BONUS_POINTS = 20;

// Global arrays and variables shared by the functions
int boxValues[NUM_BOXES];      // hidden points in each box
bool selected[NUM_BOXES];      // true if the box has been opened
int score = 0;
int attemptsUsed = 0;

// Fills the selected[] array and randomly assigns 10,20,30,40,50 to the boxes
void initializeBoxes() {
    int values[NUM_BOXES] = {10, 20, 30, 40, 50};

    for (int i = 0; i < NUM_BOXES; i++) {
        selected[i] = false;
    }

    // Shuffle the values (Fisher-Yates) so they are in a random order
    for (int i = NUM_BOXES - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = values[i];
        values[i] = values[j];
        values[j] = temp;
    }

    for (int i = 0; i < NUM_BOXES; i++) {
        boxValues[i] = values[i];
    }
}

// Shows the boxes; opened boxes are shown as [X]
void displayBoxes() {
    cout << "\nAvailable Boxes:\n";
    for (int i = 0; i < NUM_BOXES; i++) {
        if (selected[i]) {
            cout << "[X] ";
        } else {
            cout << "[" << i + 1 << "] ";
        }
    }
    cout << endl;
}

// Runs the game until three valid selections have been made
void playGame() {
    cout << "================================\n";
    cout << "       TREASURE BOX GAME\n";
    cout << "================================\n";
    cout << "You have " << MAX_ATTEMPTS << " attempts to select boxes.\n";
    cout << "Collect at least " << WIN_SCORE << " points to win!\n";

    while (attemptsUsed < MAX_ATTEMPTS) {
        displayBoxes();
        cout << "Enter box number (1-5): ";

        int choice;
        if (!(cin >> choice)) {            // non-numeric input
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number from 1 to 5.\n";
            continue;                      // does not use an attempt
        }

        if (choice < 1 || choice > NUM_BOXES) {
            cout << "Invalid box number! Choose between 1 and 5.\n";
            continue;
        }

        int index = choice - 1;
        if (selected[index]) {
            cout << "Box " << choice << " is already opened! Choose another box.\n";
            continue;
        }

        // Valid selection
        selected[index] = true;
        attemptsUsed++;
        int points = boxValues[index];
        score += points;

        cout << "You found " << points << " points!\n";

        if (points == 50) {
            score += BONUS_POINTS;
            cout << "Amazing! You earned a bonus of " << BONUS_POINTS << " points!\n";
        }

        // Message based on points revealed
        switch (points) {
            case 10:
                cout << "Better luck next time!\n";
                break;
            case 20:
                cout << "Not bad!\n";
                break;
            case 30:
                cout << "Good selection!\n";
                break;
            case 40:
                cout << "Excellent selection!\n";
                break;
            case 50:
                cout << "Jackpot box!\n";
                break;
            default:
                break;
        }

        cout << "Current Score: " << score << endl;
        cout << "Attempts Remaining: " << MAX_ATTEMPTS - attemptsUsed << endl;
    }
}

// Shows the final score and win/lose message
void displayResult() {
    cout << "\n================================\n";
    cout << "          GAME RESULT\n";
    cout << "================================\n";
    cout << "Final Score: " << score << endl;

    if (score >= WIN_SCORE) {
        cout << "CONGRATULATIONS! YOU WON!\n";
    } else {
        cout << "SORRY! YOU LOST. Try again!\n";
    }
    cout << "================================\n";
}

int main() {
    srand(static_cast<unsigned>(time(0)));
    initializeBoxes();
    playGame();
    displayResult();
    return 0;
}
