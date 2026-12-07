 /***************************************************************************************************************
*Program......: MathTutorV6
*Programmers..: Blake Dixon
*Date.........: 2026.11.26
*Section......: 10:00 AM
*GitHub Repo..: https://github.com/DixonBlake2008/MathTutorV6
*Description..: Header file with all of the function prototypes
***************************************************************************************************************/

#ifndef MATHTUTORV6_MATH_TUTOR_H
#define MATHTUTORV6_MATH_TUTOR_H

#include <string>
#include <vector>

using namespace std;

void DisplayProgramIntro();
string GetUserName();
string YesNoQuestion(string question);
int GetMinNumber(string userName);
char GetMathSymbol(string userName);
int GetMaxNumber(string userName, int minNumber);
vector<int> GenerateRandomCustomQuestion(char mathSymbol, int maxNumber, int minNumber);
int GetNumericValue();
bool GiveThreeCustomAttempts(string userName, vector<int> &currentQuestion);
vector<int> AskToPlayCustom (string userName);
vector<int> LoadPreviousSave(string userName, vector<vector<int>> &allQuestions,   int totalCorrectness, int totalIncorrectness);
vector<int> GenerateRandomQuestion(int mathLevel);
bool GiveThreeAttempts (string userName, vector<int> &currentQuestion);
void DisplaySummaryReport(const vector<vector<int>> &allQuestion);
void SaveCurrentGame(string userName, const vector<vector<int>>& allQuestions, int minNumber, int maxNumber, string customMode,  int totalCorrectness, int totalIncorrectness);

#endif //MATHTUTORV6_MATH_TUTOR_H
