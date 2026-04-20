Quiz Game (C++ Console-Based)

A console-based quiz game developed in C++ that reads questions from text files, randomizes them, and calculates scores for players based on their performance. The game provides an interactive experience with multiple categories, difficulty levels, lifelines, and score tracking.

## Features
 Reads questions dynamically from files
 Multiple categories: IQ, History, Computer, Science, Sports
 Difficulty levels: Easy, Medium, Hard
 Countdown timer for each question
 Lifelines system:
50/50
Skip Question
Replace Question
Extra Time
 Resume saved game progress
 High score tracking system
 Detailed question report after each quiz
 Option to suggest new questions
 Technologies Used
C++
Standard Libraries: iostream, fstream, vector, algorithm, random, ctime

## Project Structure
Quiz-Game/
│
├── Questions/          # Contains question files by category & difficulty
├── Saves/              # Stores logs, high scores, and progress
│   ├── quiz_log.txt
│   ├── high_scores.txt
│   ├── resume.txt
│   └── suggested.txt
│
└── main.cpp            # Main source code

## How to Run
Compile the program:
g++ main.cpp -o quiz
Run the executable:
./quiz

## Gameplay
Choose a difficulty level
Answer 10 randomized questions
Use lifelines strategically
Final score is calculated based on performance and streaks

## Scoring System
Correct Answer: +3 points
Streak Bonus:
3 correct → +5
5 correct → +15
Wrong Answer Penalty:
Easy: -2
Medium: -3
Hard: -5

##Learning Outcomes
File handling in C++
Modular programming
Randomization techniques
Game logic implementation
Use of arrays, vectors, and functions
