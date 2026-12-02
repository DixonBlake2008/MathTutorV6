/***************************************************************************************************************
*Program......: MathTutorV6
*Programmers..: Blake Dixon
*Date.........: 2026.11.26
*Section......: 10:00 AM
*GitHub Repo..: https://github.com/DixonBlake2008/MathTutorV6
*Description..: All of the math tutor functions
***************************************************************************************************************/

#include <iostream> //allows for cin cout
#include <iomanip> //allows setw to work
#include <cstdlib> //allows to use rand and srand
#include <string> // for the get line
#include <cctype> //for tolower function
#include <limits> //for user entering non numeric values
#include <vector> //allows vectors to work
#include <windows.h> // for math symbols

using namespace std;

// initialize constant variables
int const MAX_ATTEMPTS = 3;
int const LEVEL_RANGE_CHANGE = 10;//based on level changing random left and right num

// declare new enum to control math operator
enum MathType {MT_ADD=1, MT_SUBTRACT, MT_MULTIPLY, MT_DIVIDE};


/***************************************************************************
 *Displays the program title, ASCII art, and jokes
 *Params: n/a
 *Return: void
**************************************************************************/
void DisplayProgramIntro() {

    // ASCII art and math fun facts
    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
    cout << R"(|   _       __     __                             __           __  ___      __  __       ______      __              |
|  | |     / /__  / /________  ____ ___  ___     / /_____     /  |/  /___ _/ /_/ /_     /_  __/_  __/ /_____  _____  |
|  | | /| / / _ \/ / ___/ __ \/ __ `__ \/ _ \   / __/ __ \   / /|_/ / __ `/ __/ __ \     / / / / / / __/ __ \/ ___/  |
|  | |/ |/ /  __/ / /__/ /_/ / / / / / /  __/  / /_/ /_/ /  / /  / / /_/ / /_/ / / /    / / / /_/ / /_/ /_/ / /      |
|  |__/|__/\___/_/\___/\____/_/ /_/ /_/\___/   \__/\____/  /_/  /_/\__,_/\__/_/ /_/    /_/  \__,_/\__/\____/_/       |)" << endl;
    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
    cout << "|                                  Welcome to the Silly Simple Math Tutor version 2!                                 |" << endl;
    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
    cout << endl;
    cout << "Here are some cool math jokes:" << endl;
    cout << "    * There's no limit to what math can do." << endl;
    cout << "    * Some people have some polar opinions about math." << endl;
    cout << "    * √(-1) 2³ ∑ π and it was yummy!" << endl;
    cout << "    * Are monsters good at math? Not unless you Count Dracula." << endl;
    cout << "    * Why should you never argue with a 90-degree angle? Because it's always right." << endl;
    cout << endl;
    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
    cout << endl;

    return;

} // End of DisplayProgramIntro

/***************************************************************************
 *Asks and gets user name, welcomes users, and returns the user's name
 *Params: n/a
 *Return: the user's name
**************************************************************************/
string GetUserName() {

    string userName = "?";

    // Get user's full name and welcomes them
    cout << "What is your name: ";
    getline (cin, userName);
    cout << "Welcome " << userName << " to the Silly Simple Math Tutor! Good luck and have fun!" << endl;
    cout << endl;
    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
    cout << endl;

    return userName;

}// End of GetUserName

/***************************************************************************
 *Asks the user if they want to play custom mode
 *Params: userName
 *Return: customMode answer
**************************************************************************/
string AskToPlayCustomMode(string userName) {

    string customMode = "unknown"; // for asking if the user wants to use their own #s

    while (true){
        cout << userName << ", would you like to play with custom mode? "; // asks the user if they want to play with their own parameters
        getline(cin, customMode); // Grab's user input

        for (int i = 0; i < customMode.size(); i++){
            customMode.at(i) = tolower(customMode.at(i)); // makes characters in input lowercase
        }
        if (customMode == "y" || customMode == "yes" || customMode == "n" || customMode == "no"){
            break; // checks for yes or no inputs then leaves loop
        }
        else { // for invalid input
            cout << "Please enter a valid input!" << endl;
            cout << endl;
        }
    } // End of while loop

    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
    cout << endl;

    return customMode;

}

/***************************************************************************
 *Asks the user what they want their min number to be if they are playing
 custom mode
 *Params: userName
 *Return: minNumber
**************************************************************************/
int GetMinNumber(string userName) {

    int minNumber = 0;

    cout << userName << ", what would you like your minimum number to be (must be above or below zero)? ";
    //Loop until the user enters numeric data
    while (!(cin >> minNumber) or minNumber == 0) {
        cin.clear(); // clear the cin error flag
        // need to include the limits library to use numeric_limits
        cin.ignore (numeric_limits<streamsize>::max(),'\n'); // ignore the max input, up to '\n'
        cout << "\tInvalid input!" << endl;
        cout << "\tPlease enter a number: ";
    } //end of get minNumber while loop

    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
    cout << endl;

    return minNumber;

}

/***************************************************************************
 *Asks the user what they want their math symbol to be if they are playing
 custom mode
 *Params: userName
 *Return: mathSymbol
**************************************************************************/
char GetMathSymbol(string userName) {

    char mathSymbol = '?';

    while (true) {
        cout << userName << ", what math symbol would you like to use (*, /, +, -)? ";
        cin >> mathSymbol;
        if (mathSymbol == '*' || mathSymbol == '/' || mathSymbol == '+' || mathSymbol == '-') {
            break; // checks for mathSymbol inputs then leaves loop
        } else { // for invalid input
            cout << "Please enter a valid input!" << endl;
            cout << endl;
        }
    } // End of while loop

    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
    cout << endl;

    return mathSymbol;

}

/***************************************************************************
 *Asks the user what they want their max number to be if they are playing
 custom mode
 *Params: userName
 *Return: maxNumber
**************************************************************************/
int GetMaxNumber(string userName, int minNumber) {

    int maxNumber = 0;

    cout << userName << ", what would you like your maximum number to be (must be higher than minimum number and not 0)? ";
    //Loop until the user enters numeric data
    while (!(cin >> maxNumber) or maxNumber <= minNumber or maxNumber == 0) {
        cin.clear(); // clear the cin error flag
        // need to include the limits library to use numeric_limits
        cin.ignore (numeric_limits<streamsize>::max(),'\n'); // ignore the max input, up to '\n'
        cout << "\tInvalid input!" << endl;
        cout << "\tPlease enter a number: ";
    } //end of get maxNumber while loop

    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
    cout << endl;

    return maxNumber;

}

/***************************************************************************
*generates each random question for custom mode
*Params: mathSymbol, maxNumber, minNumber
*Return: mathLevel, leftNum, mathSymbol, rightNum, correctAnswer
***************************************************************************/
vector<int> GenerateRandomCustomQuestion(char mathSymbol, int maxNumber, int minNumber) {

    int leftNum = 0;
    int rightNum = 0;

    int mathLevel = 0; // allows the summary to display custom mode

    int correctAnswer = 0;

    int tempNum = 0; //insures left is larger than right for sub


    leftNum = rand() % (maxNumber - minNumber + 1) + minNumber; // Generates random numbers between 1 and 10 for the left number
    if (leftNum == 0) { // prevents the number from being 0
        leftNum++;
    }
    rightNum = rand() % (maxNumber - minNumber + 1) + minNumber; // Generates random numbers between 1 and 10 for the right number
    if (rightNum == 0) { // prevents the number from being 0
        rightNum++;
    }

    //  Generates correct answers
    switch (mathSymbol) {
    case '+': // addition
        correctAnswer = leftNum + rightNum;
        break;

    case '-': // subtraction
        if (leftNum < rightNum){ // avoiding negative numbers
            tempNum = leftNum;
            rightNum = leftNum;
            rightNum = tempNum;
        }
        correctAnswer = leftNum - rightNum;
        break;

    case '*': // multiply
        correctAnswer = leftNum * rightNum;
        break;

    case '/': //division
        leftNum *= rightNum; // avoids fractions
        correctAnswer = leftNum / rightNum;
        break;

    default: // for errors, should not happen
        cout << "Invalid Question Type: " << mathSymbol << endl;
        cout << "Program ended with an Error -1." << endl;
        cout << "Please report this to Blake!" << endl;

        exit(-1);
    } // end of switch

    //return a vector with the current question's data
    return {mathLevel, leftNum, mathSymbol, rightNum, correctAnswer};

} //end of GenerateRandomCustomQuestion;

/***************************************************************************
*Keep looping until the user enters a numeric value
*Params: n/a
*Return: the user's input
***************************************************************************/
int GetNumericValue() {

    int userAnswer = 0;

    //Loop until the user enters numeric data
    while (!(cin >> userAnswer)) {
        cin.clear(); // clear the cin error flag
        // need to include the limits library to use numeric_limits
        cin.ignore (numeric_limits<streamsize>::max(),'\n'); // ignore the max input, up to '\n'
        cout << "\tInvalid input!" << endl;
        cout << "\tPlease enter a number: ";
    } //end of get userAnswer while loop

    return userAnswer;

}// end of GetNumericValue

/***************************************************************************
*give the user 3 attempts to answer the custom question correctly
*Params: userName to address the user, and current question data as a vector
*Return: true if they answered correctly otherwise false
***************************************************************************/
bool GiveThreeCustomAttempts(string userName, vector<int> &currentQuestion) {

    int userAnswer = 0;
    bool isCorrect = false;

    //pull the question's data out of the vector
    int leftNum = currentQuestion.at(1);
    char mathSymbol = char(currentQuestion.at(2));
    int rightNum = currentQuestion.at(3);
    int correctAnswer = currentQuestion.at(4);

    // start of for loop to output questions based on MAX_ATTEMPTS
    for (int i = 1; i <= MAX_ATTEMPTS; i++) { // sets 3 attempts for the questions
        // Puts the numbers together to make a question and tells the user what level they are on
        cout << "[Custom Mode] " << userName << ", what does " << leftNum << " " << mathSymbol << " " << rightNum << " = ";

        userAnswer = GetNumericValue();

        if (userAnswer == correctAnswer) { // tells user if they were correct and adds to the total correct value
            cout << correctAnswer << " was correct, great job!" << endl;
            currentQuestion.push_back(i);
            break;
        } // End of if
        else { // tells users that they are incorrect
            if (i == MAX_ATTEMPTS) { // adds to the incorrect counter
                cout << "That is incorrect, the correct answer was " << correctAnswer << endl;
                currentQuestion.push_back(0);
                continue;
            }
            else { // tells the user to try again
                cout << "That is incorrect, you have " << (MAX_ATTEMPTS - i) << " attempts left!" << endl;
            }
        } // End of else
    } // End of for loop

        return isCorrect;

} // end of GiveThreeCustomAttempts

/***************************************************************************
*generates each random question
*Params: mathLevel
*Return: mathLevel, leftNum, mathSymbol, rightNum, correctAnswer
***************************************************************************/
vector<int> GenerateRandomQuestion(int mathLevel) {

    int leftNum = 0;
    int rightNum = 0;

    MathType mathType = MT_ADD; //random enum with num to select mathSymbol between 1-4
    char mathSymbol = '?'; //possible +,-,/,*

    int correctAnswer = 0;

    int tempNum = 0; //insures left is larger than right for sub

    int currentRange = mathLevel * LEVEL_RANGE_CHANGE;


    leftNum = rand() % currentRange + 1; // Generates random numbers between 1 and 10 for the left number
    rightNum = rand() % currentRange + 1; // Generates random numbers between 1 and 10 for the right number

    mathType = static_cast<MathType>(rand() % 4 + 1); // Generate a random number between 1 and 4 for the switch

    // mathType = 5; // only for testing default block
    //  Converts mathType numbers into symbols
    switch (mathType) {
    case MT_ADD: // addition
        mathSymbol = '+';
        correctAnswer = leftNum + rightNum;
        break;

    case MT_SUBTRACT: // subtraction
        mathSymbol = '-';
        if (leftNum < rightNum){ // avoiding negative numbers
            tempNum = leftNum;
            rightNum = leftNum;
            rightNum = tempNum;
        }
        correctAnswer = leftNum - rightNum;
        break;

    case MT_MULTIPLY: // multiply
        mathSymbol = '*';
        correctAnswer = leftNum * rightNum;
        break;

    case MT_DIVIDE: //division
        mathSymbol = '/';
        leftNum *= rightNum; // avoids fractions
        correctAnswer = leftNum / rightNum;
        break;

    default: // for errors, should not happen
        cout << "Invalid Question Type: " << mathType << endl;
        cout << "Program ended with an Error -1." << endl;
        cout << "Please report this to Blake!" << endl;

        exit(-1);
    } // end of switch

    //return a vector with the current question's data
    return {mathLevel, leftNum, mathSymbol, rightNum, correctAnswer};

} //end of GenerateRandomQuestion;

/***************************************************************************
*give the user 3 attempts to answer the question correctly
*Params: userName to address the user, and current question data as a vector
*Return: true if they answered correctly otherwise false
***************************************************************************/
bool GiveThreeAttempts(string userName, vector<int> &currentQuestion) {

    int userAnswer = 0;
    bool isCorrect = false;

    //pull the question's data out of the vector
    int mathLevel = currentQuestion.at(0);
    int leftNum = currentQuestion.at(1);
    char mathSymbol = static_cast<char>(currentQuestion.at(2));
    int rightNum = currentQuestion.at(3);
    int correctAnswer = currentQuestion.at(4);

    // start of for loop to output questions based on MAX_ATTEMPTS
    for (int i = 1; i <= MAX_ATTEMPTS; i++) { // sets 3 attempts for the questions
        // Puts the numbers together to make a question and tells the user what level they are on
        cout << "Level [" << mathLevel << "] " << userName << ", what does " << leftNum << " " << mathSymbol << " " << rightNum << " = ";

        userAnswer = GetNumericValue();

        if (userAnswer == correctAnswer) { // tells user if they were correct and adds to the total correct value
            cout << correctAnswer << " was correct, great job!" << endl;
            currentQuestion.push_back(i);
            return true;
        } // End of if
        else { // tells users that they are incorrect
            if (i == MAX_ATTEMPTS) { // adds to the incorrect counter
                cout << "That is incorrect, the correct answer was " << correctAnswer << endl;
                currentQuestion.push_back(0);
                continue;
            }
            else { // tells the user to try again
                cout << "That is incorrect, you have " << (MAX_ATTEMPTS - i) << " attempts left!" << endl;
            }
        } // End of else
    } // End of for loop

        return isCorrect;

} // end of GiveThreeAttempts

/***************************************************************************
*Loops until user enters y, yes, n, no
*Params: userName
*Return: The user's input
***************************************************************************/
string AskToPlayAgain(string userName) {

    string userInput = "?";

    while (true){
        cout << "Do you want to continue? (Yes or No): "; // asks the user if they want another question
        getline(cin, userInput); // Grab's user input

        for (int i = 0; i < userInput.size(); i++){
            userInput.at(i) = tolower(userInput.at(i)); // makes characters in input lowercase
        }
        if (userInput == "y" || userInput == "yes" || userInput == "n" || userInput == "no"){
            break; // checks for yes or no inputs then leaves loop
        }
        else { // for invalid input
            cout << "Please enter a valid input!" << endl;
        }
    } // End of while loop

    return userInput;

}// End of AskToPlayAgain

/***************************************************************************
*Displays the summary report and grand totals
*Params: vector with all questions the user answered
*Return: void
***************************************************************************/
void DisplaySummaryReport(const vector<vector<int>> &allQuestions) {

    int totalIncorrect;
    int totalCorrect;
    int mathLevel;
    int leftNum;
    char mathSym;
    int rightNum;
    int correctAnswer;
    int numAttempts;

    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
    cout << "             Summary Report" << endl;
    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
    cout << "Level        Question          Attempts" << endl;
    cout << "======= ==================== ===========" << endl;

    //resetting for leveling up and down
    totalIncorrect = 0;
    totalCorrect = 0;

    //loop through 2d vector to display questions
    for(int i = 0; i < allQuestions.size(); i++){
        //easier access for data in questions vector
        mathLevel = allQuestions.at(i).at(0);
        leftNum = allQuestions.at(i).at(1);
        mathSym = static_cast<char>(allQuestions.at(i).at(2));
        rightNum = allQuestions.at(i).at(3);
        correctAnswer = allQuestions.at(i).at(4);
        numAttempts = allQuestions.at(i).at(5);

        //displays number of attempts used or if they ran out
        if (mathLevel != 0) {
            cout << " " << setw(2) << right << mathLevel << "   ";
        }
        else {
            cout << "Custom";
        }//end of if else
        cout << setw(5) << right << leftNum << " " << mathSym << " " << setw(3);
        cout << right << rightNum << "   =" << setw(5) << right << correctAnswer;

        //displays number of attempts used or if they ran out
        if (numAttempts != 0) {
            cout << setw(9) << right << numAttempts;
            totalCorrect++;
        }
        else {
            cout << "     Incorrect";
            totalIncorrect++;
        }//end of if else
        cout << endl;
    }//end of for loop to access 2d vector

    //output question data and average
    cout << endl;//used for white space
    cout << "Total Questions:  " << allQuestions.size() << endl;
    cout << "Total Correct  :  " << totalCorrect << endl;
    cout << "Total Incorrect:  " << totalIncorrect << endl;
    cout << "Average Correct:  " << ((100*totalCorrect)/allQuestions.size()) << "%" << endl;
    cout << endl; //white space

    return;

}// end of DisplaySummaryReport
