/*********************************************************************************************************************************************
 Program....: MathTutorV6
 Programmers: Blake Dixon
 Date.......: 2026.11.26
 Section....: 10am
 GitHub Repo: https://github.com/DixonBlake2008/MathTutorV6
 Description:
- Display the program header
- Tells a few jokes
- Gets the user's full name and welcomes to the user to the game
- Displays random math questions
- Checks the user's answer
- Gives the user 3 attempts if they are incorrect
- Gives the user multiple math questions
- asks the user if they want to continue
- Levels the user up if they get 3 correct
- Levels the user down if they get 3 incorrect unless they are on level 1
- Stores the questions, level, user input, and attempts used
- Displays summary report at the end of program
- Displays stats of questions
********************************************************************************************************************************************/

#include <iostream> //allows for cin cout
#include <ctime> //allows to use time() function for rand
#include <cstdlib> //allows to use rand and srand
#include <string> // for the get line
#include <vector>
#include <windows.h> // for math symbols

#include "math_tutor.h"//header file with all of the math tutor prototypes

using namespace std;

int main() { // Initiate variables for user name and answer

    string userName = "unknown"; // the user's name
    string customMode = "unknown"; // for asking if the user wants to use their own #s
    string userInput; // user input variable for yes or no question
    string question; // allows the program to set a question based on when the YesNoQuestion function is used

    char mathSymbol = '?';

    vector<vector<int>> allQuestions; //Main vector for leaderboard

    int totalCorrect = 0; // counts how many answers the users has gotten correct for level up
    int totalIncorrect = 0; // counts how many answers the users has gotten incorrect for level down
    int mathLevel = 1; // what level the Math Tutor is at
    int minNumber = 0;
    int maxNumber = 0;
    int totalCorrectness = 0;
    int totalIncorrectness = 0;

    srand(time(NULL));  // allows the program to generate random numbers
    SetConsoleOutputCP(CP_UTF8);  // allows the program to show math characters in quotes

    DisplayProgramIntro();
    userName = GetUserName();

    try {
        vector<int> loadGame = LoadPreviousSave(userName, allQuestions, totalCorrectness, totalIncorrectness);
        mathLevel = loadGame.at(0);
        totalCorrect = loadGame.at(4);
        totalIncorrect = loadGame.at(5);
        if (mathLevel == 0) {
            minNumber = loadGame.at(1);
            mathSymbol = static_cast<char>(loadGame.at(2));
            maxNumber = loadGame.at(3);
        }
    } catch (runtime_error &e) {
        cout << endl;
        cout << e.what() << endl;
        cout << endl;
    }

    do { //while (userInput == "yes" || userInput == "y");

        vector<int> currentQuestion;

        if (mathLevel == 0) {
            try {
                currentQuestion = GenerateRandomCustomQuestion(mathSymbol, maxNumber, minNumber);
            } catch (runtime_error &excpt) {
                cout << endl;
                cout << excpt.what() << endl;
                return -1;
            }

            bool isCorrect = GiveThreeCustomAttempts(userName, currentQuestion);

            allQuestions.push_back(currentQuestion);//adding row of values to main report vector
        }
        else {
            try {
                currentQuestion = GenerateRandomQuestion(mathLevel);
            } catch (runtime_error &excpt) {
                cout << endl;
                cout << excpt.what() << endl;
                return -1;
            }

            bool isCorrect = GiveThreeAttempts(userName, currentQuestion);

            if (isCorrect) {
                totalCorrect++;
                totalCorrectness = totalCorrect;
            } else {
                totalIncorrect++;
                totalIncorrectness = totalIncorrect;
            }

            allQuestions.push_back(currentQuestion);//adding row of values to main report vector

            if (totalCorrect >= 3) { // Adds 10 to current range of numbers and levels up the user.

                mathLevel++;
                //reset correct and incorrect so logic works all the time
                totalCorrect = 0;
                totalIncorrect = 0;

                cout << endl;
                cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
                cout << endl;
                cout << "\tCongrats you leveled up to level " << mathLevel << "!" << endl;
                cout << "\tYour number range has increased to 1 - " << mathLevel << "0"<< endl;
                cout << endl;
                cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
                cout << endl;

            } // End of if
            else if (totalIncorrect <= 3 && mathLevel > 1) {  // Subtracts 10 from the users current range and levels down the user.

                mathLevel--;
                //reset correct and incorrect so logic works all the time
                totalCorrect = 0;
                totalIncorrect = 0;

                cout << endl;
                cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
                cout << endl;
                cout << "\tBummer you leveled down to " << mathLevel  << endl;
                cout << "\tYour number range has increased to 1 - " << mathLevel << "0"<< endl;
                cout << endl;
                cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
                cout << endl;

            } // End of else if
        }
        getline(cin, userInput); // clearing the newline from the input buffer

        question = userName + ", do you want to continue?";
        userInput = YesNoQuestion(question);

    } while (userInput == "yes" || userInput == "y"); // End of do while loop

    DisplaySummaryReport(allQuestions);

    try {
        SaveCurrentGame(userName, allQuestions, minNumber, maxNumber, customMode, totalCorrectness, totalIncorrectness);
    } catch (runtime_error &e) {
        cout << endl;
        cout << e.what() << endl;
        cout << endl;
    }

    // End of program
    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
    cout << "End of Program" << endl;
    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
    return 0;
} // end of main