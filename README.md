# Math Tutor V6

<b>Table of Content</b>
- [Summary](#summary)
- [Maintainers](#maintainers)
- [New Concepts Used](#new-concepts-used)
- [Functions](#functions)
    - [DisplayProgramIntro](#displayprogramintro)
    - [GetUserName](#getusername)
    - [YesNoQuestion](#yesnoquestion)
    - [GetNumericValue](#getnumericvalue)
    - [AskToPlayCustom](#ask-to-play-custom-mode)
    - [LoadPreviousSave](#loadprevioussave)
    - [GenerateRandomCustomQuestion](#generaterandomcustomquestion)
    - [GiveThreeCustomAttempts](#givethreecustomattempts)
    - [GenerateRandomQuestion](#generaterandomquestion)
    - [GiveThreeAttempts](#givethreeattempts)
    - [CheckForLevelChange]
    - [DisplaySummaryReport](#displaysummaryreport)
    - [SaveCurrentGame](#savecurrentgame)
- [Console Output Examples](#console-output-examples)
    - [Starting Title and Greeting](#starting-title-and-greeting)
    - [Ask to Load Save](#ask-to-load-save)
    - [Ask to Play Custom Mode](#ask-to-play-custom-mode)
    - [Leveling Up](#leveling-up)
    - [Leveling Down](#leveling-down)
    - [Invalid Numeric Input](#invalid-numeric-input)
    - [Invalid Yes or No Input](#invalid-yes-or-no-input)
    - [End Summary](#end-summary)
    - [Ask to save game](#ask-to-save-game)

## Summary
### This is a Silly Simple Math Tutor for young children.
- Display the program header
- Tells a few jokes
- Welcome the user with their name from input
- Asks the user if they want to load a game
- Asks the user if they want to play with custom mode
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
- loading and saving a game
- catching and throwing errors

## Functions

### DisplayProgramIntro
- Displays the program title, ASCII art, and jokes
- No parameters 
- Return: void

### GetUserName
- Asks and gets username, welcomes users, and returns the user's name 
- No parameters
- Return: the user's name

### YesNoQuestion
- Loops until user enters y, yes, n, no 
- Params: question 
- Return: The user's input

### GetNumericValue
- Keep looping until the user enters a numeric value
- No parameters
- Return: the user's input

### AskToPlayCustom
- Runs all through the custom mode questions 
- Params: userName 
- Return: mathLevel, minNumber, mathSymbol, maxNumber, totalCorrect, totalIncorrect

### LoadPreviousSave
- Checks if the user has a previous save and asks if they want to load it 
- Params: userName, allQuestions, totalCorrect, totalIncorrect 
- Return: mathLevel, minNumber, mathSymbol, maxNumber, totalCorrect, totalIncorrect

### GenerateRandomCustomQuestion
- Generates each random question for custom mode 
- Params: mathSymbol, maxNumber, minNumber 
- Return: mathLevel, leftNum, mathSymbol, rightNum, correctAnswer

### GiveThreeCustomAttempts
- Gives the user 3 attempts to answer the custom question correctly 
- Params: userName to address the user, and current question data as a vector 
- Return: true if they answered correctly otherwise false

### GenerateRandomQuestion
- Generates each random question 
- Params: mathLevel 
- Return: mathLevel, leftNum, mathSymbol, rightNum, correctAnswer

### GiveThreeAttempts
- Gives the user 3 attempts to answer the question correctly 
- Params: userName to address the user, and current question data as a vector 
- Return: true if they answered correctly otherwise false

### CheckForLevelChange
- Checks if the user leveled up or down, displays a message if so
- Params: mathLevel, totalCorrect, totalIncorrect
- Return: void

### DisplaySummaryReport
- Displays the summary report and grand totals 
- Params: vector with all questions the user answered 
- Return: void

### SaveCurrentGame
- Asks the user if they want to save the game 
- Params: vector with all questions, username 
- Return: void

## Console Output Examples
### Starting Title and Greeting
![Screenshot of intro](assets/StartingTitleAndGreeting.png)

### Ask to load save
![Screenshot of ask to load save](assets/AskToLoadSave.png)

### Ask to Play Custom Mode
![Screenshot of ask to play custom mode](assets/AskToPlayCustomMode.png)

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

### Ask to save game
![Screenshot of ask to save game](assets/AskToSaveGame.png)

[Back to Top](#math-tutor-v6)
