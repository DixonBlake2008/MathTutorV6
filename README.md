# Math Tutor V6

<b>Table of Content</b>
- [Summary](#summary)
- [Maintainers](#maintainers)
- [New Concepts Used](#new-concepts-used)
- [Functions](#functions)
    - [DisplayProgramIntro](#displayprogramintro)
    - [GetUserName](#getusername)
    - [GenerateRandomQuestion](#generaterandomquestion)
    - [GetNumericValue](#getnumericvalue)
    - [GiveThreeAttempts](#givethreeattempts)
    - [AskToPlayAgain](#asktoplayagain)
    - [DisplaySummaryReport](#displaysummaryreport)
- [Console Output Examples](#console-output-examples)
    - [Starting Title and Greeting](#starting-title-and-greeting)
    - [Ask to Play Custom Mode](#ask-to-play-custom-mode)
    - [Leveling Up](#leveling-up)
    - [Leveling Down](#leveling-down)
    - [Invalid Numeric Input](#invalid-numeric-input)
    - [Invalid Yes or No Input](#invalid-yes-or-no-input)
    - [End Summary](#end-summary)

## Summary
This is a Silly Simple Math Tutor for young children.
- Display the program header
- Tells a few jokes
- Welcome the user with their name from input
- Ask a math question with random numbers and random operator
- User has 3 attempts to correctly answer or the correct answer is given
- Questions start at level one and user can level up if 3 are correct
- Questions will level down if 3 are incorrect
- Leveling up or down changes the range by a fixed amount, 10
- Asks user if they would like to continue after each correct question or after no attempts left
- Displays summary of user answers at the end of the program
- Displays stats of questions

## Maintainers
[@DixonBlake2008](https://github.com/DixonBlake2008) Blake Dixon

## New Concepts Used
- proper documentation
- declaring & initializing enum
- user-friendly interface
- did a switch construct
- generated random numbers with constant range
- nested loops
- difficulty level based on total correct/incorrect
- 2-dimensional vectors
- vectors
- set width for clean output
- split the program into main, a header file with the prototypes, and a source file with functions

## Functions
### DisplayProgramIntro
- This void function shows a few jokes and shows the start of the program
- No parameters
### GetUserName
- This string function asks the user what their full name is and stores it for the future in the program
- No parameters
### GenerateRandomQuestion
- This vector function generates random numbers and math symbols so that the user can have random questions
- Parameters: mathLevel
### GetNumericValue
- This integer function makes sure that the user inputs a Number value and not a letter
- No parameters
### GiveThreeAttempts
- This boolean function gives the user three attempts per question
- Parameters: userNamer, currentQuestion
### AskToPlayAgain
- This string function ask the player if they want to play again, if not it ends the program
- Parameters: userNamer
### DisplaySummaryReport
- This void function shows the summary report at the end of the program
- Parameters: currentQuestion

## Console Output Examples
### Starting Title and Greeting
![Screenshot of intro](assets/StartingTitleAndGreeting.png)

### Ask to Play Custom Mode
![Screenshot of ask to play custom mode](assets/askToPlayCustomMode.png)

### Leveling Up
![Screenshot of leveling up](assets/LevelingUp.png)

### Leveling Down
![Screenshot of leveling down](assets/LevelingDown.png)

### Invalid Numeric Input
![Screenshot of invalid numeric input](assets/InvalidNumberInput.png)

### Invalid Yes or No Input
![Screenshot of invalid yes or no input](assets/InvalidYesOrNoInput.png)

### End Summary
![Screenshot of end summary](assets/EndSummaryReport.png)

[Back to Top](#math-tutor-v4)
