#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cctype>

using namespace std;

int main()
{
    // 1. Setup
    const int MAX_WRONG = 8; // Maximum allowed incorrect guesses
    vector<string> words;    // The STL Vector (dynamic array)
    words.push_back("GUESS");
    words.push_back("HANGMAN");
    words.push_back("DIFFICULT");
    words.push_back("PROGRAMMER");

    srand(static_cast<unsigned int>(time(0)));
    random_shuffle(words.begin(), words.end());

    const string THE_WORD = words[0];   // The secret word
    int wrong = 0;                      // Number of incorrect guesses
    string soFar(THE_WORD.size(), '-'); // The word revealed so far (e.g., "----")
    string used = "";                   // Letters already guessed

    cout << "Welcome to Hangman. Good luck!\n";

    // 2. Main Game Loop
    while ((wrong < MAX_WRONG) && (soFar != THE_WORD))
    {
        cout << "\n\nYou have " << (MAX_WRONG - wrong) << " incorrect guesses left.\n";
        cout << "You've used the following letters:\n"
             << used << endl;
        cout << "So far, the word is:\n"
             << soFar << endl;

        char guess;
        cout << "\nEnter your guess: ";
        cin >> guess;
        guess = toupper(guess); // Make guess uppercase to match THE_WORD

        // Check if letter was already used
        while (used.find(guess) != string::npos)
        {
            cout << "You've already guessed " << guess << endl;
            cout << "Enter your guess: ";
            cin >> guess;
            guess = toupper(guess);
        }

        used += guess;

        if (THE_WORD.find(guess) != string::npos)
        {
            cout << "That's right! " << guess << " is in the word.\n";

            // Update soFar to include the newly guessed letter
            for (int i = 0; i < THE_WORD.length(); ++i)
            {
                if (THE_WORD[i] == guess)
                {
                    soFar[i] = guess;
                }
            }
        }
        else
        {
            cout << "Sorry, " << guess << " isn't in the word.\n";
            ++wrong;
        }
    }

    // 3. Shut Down
    if (wrong == MAX_WRONG)
    {
        cout << "\nYou've been hanged!";
    }
    else
    {
        cout << "\nYou guessed it!";
    }

    cout << "\nThe word was " << THE_WORD << endl;

    return 0;
}