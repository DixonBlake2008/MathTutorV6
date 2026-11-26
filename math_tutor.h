 /***************************************************************************************************************
*Program......: MathTutorV6
*Programmers..: Blake Dixon
*Date.........: 2026.11.20
*Section......: 10:00 AM
*GitHub Repo..:
*Description..: Header file with all of the function prototypes
***************************************************************************************************************/

#ifndef MATHTUTORV6_MATH_TUTOR_H
#define MATHTUTORV6_MATH_TUTOR_H

#include <string>
#include <vector>

using namespace std;

void DisplayProgramIntro();
string GetUserName();
string AskToPlayCustomMode(string userName);
int GetMinNumber(string userName);
char GetMathSymbol(string userName);
int GetMaxNumber(string userName, int minNumber);
vector<int> GenerateRandomQuestion(int mathLevel);
int GetNumericValue();
bool GiveThreeAttempts (string userName, vector<int> &currentQuestion);
string AskToPlayAgain(string userName);
void DisplaySummaryReport(const vector<vector<int>> &currentQuestion);

#endif //MATHTUTORV6_MATH_TUTOR_H
