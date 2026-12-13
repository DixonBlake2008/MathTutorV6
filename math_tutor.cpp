/***************************************************************************************************************
*Program......: MathTutorV6
*Programmers..: Blake Dixon
*Date.........: 2026.12.7
*Section......: 10:00 AM
*GitHub Repo..: https://github.com/DixonBlake2008/MathTutorV6
*Description..: All of the math tutor functions
***************************************************************************************************************/

#include <iostream> //allows for cin cout
#include <iomanip> //allows setw to work
#include <cstdlib> //allows to use rand and srand
#include <string> // for the get line
#include <cctype> //for tolower function
#include <fstream>
#include <limits> //for user entering non numeric values
#include <vector> //allows vectors to work
#include <windows.h> // for math symbols

using namespace std;

// initialize constant variables
int const MAX_ATTEMPTS = 3;
int const LEVEL_RANGE_CHANGE = 10;//based on level changing random left and right num
const string MATH_TUTOR_DATA = "mathtutor.txt";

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
    cout << "|                                  Welcome to the Silly Simple Math Tutor version 6!                                 |" << endl;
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
 *Asks and gets username, welcomes users, and returns the user's name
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
*Loops until user enters y, yes, n, no
*Params: question
*Return: The user's input
***************************************************************************/
string YesNoQuestion(string question) {

    string userInput = "?";

    while (true){
        cout << question << " (Yes or No): "; // asks the user a question depending on when the function is used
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

}// End of YesNoQuestion

/***************************************************************************
 *Runs all through the custom mode questions
 *Params: userName
 *Return: mathLevel, minNumber, mathSymbol, maxNumber, totalCorrect,
 totalIncorrect
**************************************************************************/
vector<int> AskToPlayCustom (string userName) {

    string customMode = "unknown";
    string question = "unknowkn";

    int minNumber = 0;
    int maxNumber = 0;
    char mathSymbol = '?';
    int mathLevel = 1;
    int totalCorrect = 0;
    int totalIncorrect = 0;

    question = userName + ", would you like to play custom mode?";
    customMode = YesNoQuestion(question);

    if (customMode == "y"|| customMode == "yes") {

        mathLevel = 0;

        cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
        cout << endl;
        cout << userName << ", what would you like your minimum number to be? (must be above or below zero): ";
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

        while (true) {
            cout << userName << ", what math symbol would you like to use? (*, /, +, -): ";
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


        cout << userName << ", what would you like your maximum number to be? (must be higher than minimum number and not 0): ";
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

    } // end of if (customMode == "y"|| customMode == "yes")

    return{mathLevel, minNumber, mathSymbol, maxNumber, totalCorrect, totalIncorrect};

} // end of AskToPlayCustom

/***************************************************************************
 *Checks if the user has a previous save and asks if they want to load it
 *Params: userName, allQuestions, totalCorrect, totalIncorrect
 *Return: mathLevel, minNumber, mathSymbol, maxNumber, totalCorrect,
 totalIncorrect
**************************************************************************/
vector<int> LoadPreviousSave(string userName, vector<vector<int>> &allQuestions, int totalCorrect, int totalIncorrect) {

    ifstream inFS; // Input file stream

    string userInput = "unknown"; // user input variable for yes or no question
    string question = "unknown"; // allows the program to set a question based on when the YesNoQuestion function is used

    int mathLevel = 0;
    int leftNum = 0;
    int mathSymbol = 0;
    int rightNum = 0;
    int correctAnswer = 0;
    int numAttempts = 0;
    int minNumber = 0;
    int maxNumber = 0;
    int questionsLoaded = 0; // for tracking how many questions are loaded

    vector<int> customQuestionRange;

    inFS.open(MATH_TUTOR_DATA);

    if (!inFS.is_open()) {

        cout << endl;
        cout << "Previous file could not be found!" << endl;
        cout << "Good Luck, " << userName << "!" << endl;
        cout << endl;
        cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
        cout << endl;

        customQuestionRange = AskToPlayCustom (userName);

        return customQuestionRange;

    } // end of if

    cout << "Previous save was found" << endl;
    cout << endl;
    question = userName + ", do you want to load your game?";
    userInput = YesNoQuestion(question);
    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;

    if (userInput == "no" || userInput == "n") {

        cout << endl;
        cout << "Load was canceled" << endl;
        cout << endl;
        cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
        cout << endl;

        customQuestionRange = AskToPlayCustom (userName);

        return customQuestionRange;

    } // end of if

    cout << endl;
    cout << "Loading game please wait" << endl;
    cout << endl;
    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;

    while (inFS >> mathLevel >> leftNum >> mathSymbol >> rightNum >> correctAnswer >> numAttempts >> minNumber >> maxNumber >> totalCorrect >> totalIncorrect) {
        allQuestions.push_back({mathLevel, leftNum, mathSymbol, rightNum, correctAnswer, numAttempts});
        questionsLoaded++;
    }  // end of while loop

    if (inFS.eof()) {

        inFS.close(); // making sure the file closes
        cout << endl;

        if (questionsLoaded == 1) {
            cout << questionsLoaded << " question was loaded" << endl;
        } else {
            cout << questionsLoaded << " questions were loaded" << endl;
        } // end of if else statement

        cout << endl;
        cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
        cout << endl;

        // used to put the user back to where they leveled up if they quit the program after leveling up
        if (totalCorrect == 3) {
            mathLevel++;
            totalCorrect = 0;
        } else if (totalIncorrect == 3) {
            mathLevel--;
            totalIncorrect = 0;
        } // end of if else statement

        return {mathLevel, minNumber, mathSymbol, maxNumber, totalCorrect, totalIncorrect};

    } // end of if (inFS.eof())

    if (inFS.fail()) {
        inFS.close();
        throw runtime_error("Something went wrong with reading the " + MATH_TUTOR_DATA + " file.");
    } // end of if

} // end of LoadPreviousSave

/***************************************************************************
*Generates each random question for custom mode
*Params: mathSymbol, maxNumber, minNumber
*Return: mathLevel, leftNum, mathSymbol, rightNum, correctAnswer
***************************************************************************/
vector<int> GenerateRandomCustomQuestion(char mathSymbol, int maxNumber, int minNumber) {

    int leftNum = 0;
    int rightNum = 0;
    int correctAnswer = 0;
    int tempNum = 0; //insures left is larger than right for subtraction
    int mathLevel = 0; // allows summary report to display custom mode


    leftNum = rand() % (maxNumber - minNumber + 1) + minNumber; // Generates random numbers in the custom mode number range for the left number
    if (leftNum == 0) { // prevents the number from being 0
        leftNum++;
    }
    rightNum = rand() % (maxNumber - minNumber + 1) + minNumber; // Generates random numbers in the custom mode number range for the right number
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
        cout << "Invalid Math Symbol: " << mathSymbol << endl;
        cout << "Please report this to Blake!" << endl;
        throw runtime_error("Invalid Math Symbol: " + mathSymbol);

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
*Gives the user 3 attempts to answer the custom question correctly
*Params: userName to address the user, and current question data as a vector
*Return: true if they answered correctly otherwise false
***************************************************************************/
void GiveThreeCustomAttempts(string userName, vector<int> &currentQuestion) {

    int userAnswer = 0;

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
            cout << endl;
            currentQuestion.push_back(i);
            break;
        } // End of if
        else { // tells users that they are incorrect
            if (i == MAX_ATTEMPTS) { // adds to the incorrect counter
                cout << "That is incorrect, the correct answer was " << correctAnswer << endl;
                cout << endl;
                currentQuestion.push_back(0);
                continue;
            }
            else { // tells the user to try again
                cout << "That is incorrect, you have " << (MAX_ATTEMPTS - i) << " attempts left!" << endl;
            }
        } // End of else
    } // End of for loop

        return;

} // end of GiveThreeCustomAttempts

/***************************************************************************
*Generates each random question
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
        cout << "Please report this to Blake!" << endl;
        throw runtime_error("Invalid Question Type: " + mathType);
    } // end of switch

    //return a vector with the current question's data
    return {mathLevel, leftNum, mathSymbol, rightNum, correctAnswer};

} //end of GenerateRandomQuestion;

/***************************************************************************
*Gives the user 3 attempts to answer the question correctly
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
            cout << endl;
            currentQuestion.push_back(i);
            return true;
        } // End of if
        else { // tells users that they are incorrect
            if (i == MAX_ATTEMPTS) { // adds to the incorrect counter
                cout << "That is incorrect, the correct answer was " << correctAnswer << endl;
                cout << endl;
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
*Displays a message if the user leveled up or down
*Params: mathLevel, totalCorrect, and totalIncorrect
*Return: void
***************************************************************************/
void CheckForLevelChange (int mathLevel, int totalCorrect, int totalIncorrect) {

    if (totalCorrect >= 3) { // Adds 10 to current range of numbers and levels up the user.

        mathLevel++;
        //reset correct and incorrect so logic works all the time
        totalCorrect = 0;
        totalIncorrect = 0;

        cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
        cout << endl;
        cout << "\tCongrats you leveled up to level " << mathLevel << "!" << endl;
        cout << "\tYour number range has increased to 1 - " << mathLevel << "0"<< endl;
        cout << endl;
        cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
        cout << endl;

    } // End of if
    else if (totalIncorrect >= 3 && mathLevel > 1) {  // Subtracts 10 from the users current range and levels down the user.

        mathLevel--;
        //reset correct and incorrect so logic works all the time
        totalCorrect = 0;
        totalIncorrect = 0;

        cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
        cout << endl;
        cout << "\tBummer you leveled down to " << mathLevel  << endl;
        cout << "\tYour number range has increased to 1 - " << mathLevel << "0"<< endl;
        cout << endl;
        cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
        cout << endl;

    } // End of else if

    return;

} // Enf of CheckForLevelChange

/***************************************************************************
*Displays the summary report and grand totals
*Params: vector with all questions the user answered
*Return: void
***************************************************************************/
void DisplaySummaryReport(const vector<vector<int>> &allQuestions) {

    int totalIncorrect = 0;
    int totalCorrect = 0;
    int mathLevel = 0;
    int leftNum = 0;
    char mathSymbol = 0;
    int rightNum = 0;
    int correctAnswer = 0;
    int numAttempts = 0;

    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
    cout << "             Summary Report" << endl;
    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
    cout << "Level        Question          Attempts" << endl;
    cout << "======= ==================== ===========" << endl;

    //resetting for leveling up and down
    totalIncorrect = 0;
    totalCorrect = 0;

    //loop through 2d vector to display questions
    for (int i = 0; i < allQuestions.size(); i++) {
        //easier access for data in questions vector
        mathLevel = allQuestions.at(i).at(0);
        leftNum = allQuestions.at(i).at(1);
        mathSymbol = static_cast<char>(allQuestions.at(i).at(2));
        rightNum = allQuestions.at(i).at(3);
        correctAnswer = allQuestions.at(i).at(4);
        numAttempts = allQuestions.at(i).at(5);

        //displays mathLevel or "custom" if they are playing custom mode
        if (mathLevel != 0) {
            cout << " " << setw(2) << right << mathLevel << "   ";
        } else {
            cout << "Custom";
        }//end of if else

        cout << setw(5) << right << leftNum << " " << mathSymbol << " " << setw(3);
        cout << right << rightNum << "   =" << setw(5) << right << correctAnswer;

        //displays number of attempts used or if they ran out
        if (numAttempts != 0) {
            cout << setw(9) << right << numAttempts;
            totalCorrect++;
        } else {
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

/***************************************************************************
*Asks the user if they want to save the game
*Params: vector with all questions, username
*Return: void
***************************************************************************/
void SaveCurrentGame(string userName, const vector<vector<int>>& allQuestions, int minNumber, int maxNumber, string customMode, int totalCorrectness, int totalIncorrectness) {

    ofstream outFS; // Output file stream

    string userInput; // user input variable for yes or no question
    string question; // allows the program to set a question based on when the YesNoQuestion function is used

    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;
    cout << endl;
    question = userName + ", do you want to save your game?";
    userInput = YesNoQuestion(question);
    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;

    if (userInput == "no" || userInput == "n") {
        cout << endl;
        cout << "Save game cancelled" << endl;
        cout << endl;
        return; // cancels save
    } // end of if

    cout << endl;
    cout << "Saving game, please wait" << endl;
    cout << endl;
    cout << "+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-" << endl;

    outFS.open(MATH_TUTOR_DATA); // opens mathtutor.txt

    if (!outFS.is_open()) { // throws an error if the file is unable to be opened
        throw runtime_error("Could not open file " + MATH_TUTOR_DATA + " for writing");
    } // end of if

    if (customMode == "y" || customMode == "yes") {
        for (int i = 0; i < allQuestions.size(); i++) {
            outFS << allQuestions.at(i).at(0) << " " <<
                     allQuestions.at(i).at(1) << " " <<
                     allQuestions.at(i).at(2) << " " <<
                     allQuestions.at(i).at(3) << " " <<
                     allQuestions.at(i).at(4) << " " <<
                     allQuestions.at(i).at(5) << " " <<
                     minNumber << " " << maxNumber << " " <<
                     0 << " " << 0 << endl; // adds additional numbers to replace incorrect and correct
        } // end of for loop


    } // end of if statement
    else{
        for (int i = 0; i < allQuestions.size(); i++) {
            outFS << allQuestions.at(i).at(0) << " " <<
                     allQuestions.at(i).at(1) << " " <<
                     allQuestions.at(i).at(2) << " " <<
                     allQuestions.at(i).at(3) << " " <<
                     allQuestions.at(i).at(4) << " " <<
                     allQuestions.at(i).at(5) << " " <<
                     0 << " " << 0 << " " << totalCorrectness << // adds additional numbers to replace min and max num
                     " " << totalIncorrectness << endl;
        } // end of for loop
    } // end of else statement

    outFS.close();

    if (allQuestions.size() == 1) {
        cout << endl;
        cout << allQuestions.size() << " question was saved" << endl;
        cout << endl;
    } else {
        cout << endl;
        cout << allQuestions.size() << " questions were saved" << endl;
        cout << endl;
    } // end of if else

    return;

} // end of SaveCurrentGame