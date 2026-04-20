#include<iostream>
#include<algorithm>
#include<random>  
#include <string>
#include <fstream>
#include <cstdlib>
#include <vector>
#include <iomanip>
#include <ctime>  
using namespace std;

// Function Prototypes

/// Main Menu choice function
void menuChoice();
// Starts the quiz game
void startGame(int difChoice, bool resume);
// Gets a random question from file and stores it in an array
int getQuestion(string filename, string questionArray[], int catIndex);
// Displays the question given a question array 
void displayQuestion(string question[], bool special);
// calculates score
void calculateScore(bool correct);
// Manages the use of lifelines
int lifeLinesManager();
// logs the session to quiz_log.txt
void logSession();
// outputs question report for current session
void outQuestionReport();
// Display high score
void highScore();
// Store progress to resume later
void storeProgress();
// Loads the saved progress when user wants to resume
void loadSave();
// Suggest a new question
void suggestQuestion();
// Prints the banner based on type
void printBanner(int type);

// Global variables

// ANSI/style codes
const string RESET = "\033[0m";
const string BOLD = "\033[1m";
const string UNDERLINE = "\033[4m";
const string STRIKETHROUGH = "\033[9m";
const string ITALIC = "\033[3m";
const string GRAY = "\033[90m";
const string RED = "\033[91m";
const string GREEN = "\033[92m";
const string YELLOW = "\033[93m";
const string BLUE = "\033[94m";
const string MAGENTA = "\033[95m";
const string CYAN = "\033[96m"; 
const string WHITE = "\033[97m";
const string DYELLOW = "\033[33m";
const string DCYAN = "\033[36m";

// Quiz variables
const int CATEGORY_NUMBER = 5;   // Number of Subjects added
const string DIFFICULTIES[3] = { "easy", "medium","hard" };
const string CATEGORIES[CATEGORY_NUMBER] = { "IQ","HISTORY","COMPUTER","SCIENCE","SPORTS" };
const int NUMBER_OF_QUESTIONS = 25; // number of questions in each file
const int QUESTIONS_PER_ROUND = 10; // number of questions per round
bool USED_QUESTIONS[CATEGORY_NUMBER][NUMBER_OF_QUESTIONS] = { 0 }; // Tracks which questions have already been used per category
string currentQuestion[6];// Stores current question text and its options
string QUESTION_REPORT[QUESTIONS_PER_ROUND][4]; //Stores question - wise report data 

// Player & game state
string Name;  
string difficulty;
int score = 0; 
int streak = 0;
int current = 1;

// Life Lines Array
const int N_LIFES = 4; // number of life lines
const string LIFELINES[N_LIFES] = { "50/50", "Skip Question", "Replace Question", "Extra Time" };
bool lifeLines[N_LIFES] = { 1,1,1,1 }; // Available Life Lines

// Time variables
const int TIME_PER_QUESTION = 10; // time per question in seconds
int timeWasted = 0; // time spent outside of the question menu

// Add the random number generator initialization
random_device rd;
mt19937 g(rd());
int main()
{
    srand(time(0));
    // Start the main menu
    menuChoice();
}

// Main Menu choice function
void menuChoice()
{
    system("cls");
    // Gets user choice and calls respective functions
    int choice;
    printBanner(1);
    cout << endl;
    cout << CYAN << "Welcome players! Get ready. Your brain is about to go on an adventure!" << endl;
    cout << "----------------------------------------------------------------------" + RESET << endl;
    cout << WHITE << "\nEnter 1 to Start quiz " << endl;
	cout << GREEN << "\nEnter 2 to Resume last game " << endl;
    cout << YELLOW << "\nEnter 3 to view Highscores " << endl;
    cout << BLUE << "\nEnter 4 to Suggest a new question" << endl;
    cout << RED << "\nEnter 0 to Exit " + RESET << endl;
    cout << WHITE << ITALIC << "\nYour choice: ";
    cin >> choice;
	cout << RESET;

    while (choice < 0 || choice > 4){  // validation
        cout << "Invalid choice. Enter again: ";
        cout << WHITE << ITALIC << "Your choice: " << RESET;
        cin >> choice;
        cout << RESET;
    }

    string waste;
    ifstream progress("Saves/resume.txt");
    getline(progress, waste);
    progress.close();

    switch (choice)
    {
    case 1:

        system("cls");
        printBanner(2);
        cout << endl;
        cout << CYAN + "\nEnter 1 for Easy level" << endl;
        cout << BLUE + "\nEnter 2 for Medium level" << endl;
        cout << MAGENTA + "\nEnter 3 for Hard level" << endl;
		cout << RED + "\nEnter 0 to go Back to Main Menu" << endl;
        cout << WHITE << ITALIC << "\nYour Choice: ";
        cin >> choice;
        cout << RESET;

        while (choice < 0 || choice > 3)  //Validation
        {
            cout << RED << "Invalid choice. Enter again: " << endl;
            cout << WHITE << ITALIC << "Your Choice: " << RESET;
            cin >> choice;
            cout << RESET;
        }

        if (!choice)
            menuChoice();

        system("cls");
        printBanner(3);

        cout << WHITE << ITALIC << "\nEnter your name: ";
        cin.ignore();
        getline(cin, Name); // Read full name
        cout << RESET;

        startGame(choice,0);
        break;
	case 2: // Resume

        if (waste == "0")
        {
            cout << RED << "No saved game found!" << RESET << endl;
            system("pause");
            menuChoice();
		}
        else 
		    startGame(0, 1);

		break;
    case 3:

        highScore();
		menuChoice();
        break;
    case 4:

        suggestQuestion();
        break;
    case 0:

        cout << "\nExiting the game. Thank you for playing!" << endl;
        exit(0);
    }
}

// Starts the quiz game
void startGame(int difChoice, bool resume)
{

    for (int i = 0; i < CATEGORY_NUMBER; i++)
    {
        for (int j = 0; j < NUMBER_OF_QUESTIONS; j++)
        {
            USED_QUESTIONS[i][j] = false;   // Reset used questions tracking
        }
    }

    int correctAnswer, userAnswer;
    int special = -1; // Stores lifeline type used (-1 means none)
    bool answered = true; // Tracks whether the current question was answered
    int timeSpent = 0;

    if (resume) 
    {
        loadSave();
        answered = false;
    }
    else 
    {
        difficulty = DIFFICULTIES[difChoice - 1];
        current = 1;
    }

    // Starts the quiz game
    for ( ; current <= QUESTIONS_PER_ROUND; current++)
    {
        system("cls");

        printBanner(4);
        cout << endl;

        cout << WHITE + BOLD + "Score: " << score
            << "\tDifficulty: " << difficulty
            << "\tStreak: " << streak
            << "\tTime: " << TIME_PER_QUESTION << "s" + RESET << endl;
        cout << endl;


        if (answered || special == 3) // if question was awnsered or replaced get a new question
        {
            timeSpent = time(NULL);

            int catIndex = rand() % CATEGORY_NUMBER;
            string cat = CATEGORIES[catIndex]; // pick a random category
            string questionFile = "Questions/" + cat + difficulty + ".txt";
            int questionNum = getQuestion(questionFile, currentQuestion, catIndex);
            QUESTION_REPORT[current - 1][0] = cat;                // category
            QUESTION_REPORT[current - 1][1] = difficulty;          // difficulty
            QUESTION_REPORT[current - 1][2] = to_string(questionNum + 1); // question number
			QUESTION_REPORT[current - 1][3] = "-1"; // correctness init

            answered = false;
        }

        if (special != 1) // if not 50/50 lifeline
            displayQuestion(currentQuestion, false);
        else
        {
            displayQuestion(currentQuestion, true);
            special = -1;
        }

        correctAnswer = stoi(currentQuestion[5]);

        storeProgress();

        // get user answer and check correctness here
        cout << endl;
        cout << WHITE << ITALIC << "Choose an option (1-4): ";
        cin >> userAnswer;
        cout << RESET;

        // User chose to use a lifeline
        if (userAnswer == 0)
        {
            special = lifeLinesManager();    
            if (special != 2)
                current--;

            else
            {
                answered = true;
                special = -1;
                QUESTION_REPORT[current - 1][3] = "3";
            }
        }
        // Scoring and question report 
        else if (time(NULL) - timeSpent > TIME_PER_QUESTION + timeWasted)
        {
            cout << RED << "Time's up! You took too long to answer." << RESET << endl;
            calculateScore(false);
            answered = true;
            QUESTION_REPORT[current - 1][3] = "2";
        }
        else if (userAnswer == correctAnswer)
        {
            cout << GREEN << "Correct!" << RESET << endl;
            calculateScore(true);
            QUESTION_REPORT[current - 1][3] = "1";
            answered = true;
        } 
        else
        {
            cout << RED << "Incorrect. Option "<< correctAnswer << " was correct!" << RESET << endl;
            calculateScore(false);
            QUESTION_REPORT[current - 1][3] = "0";
            answered = true;
        }


        cout << "Press Enter to continue...";
        cin.ignore();
        cin.get();
    }

    // Log the current session
    logSession();

    // clear resume file at session end
    ofstream progress("Saves/resume.txt");
    progress << "0";
	progress.close();

    system("cls");

	printBanner(5);
    cout << endl;

    cout << BLUE << BOLD << "Quiz Over! Your score is: " << score << RESET << endl;
    cout << endl;
    cout << GREEN + "\nEnter 1 to view question report : " << endl;
    cout << GREEN + "\nEnter 2 to go back to the main menu: " << endl;
    cout << RED   + "\nEnter 0 to exit the game: " + RESET<< endl;

    int reportChoice;
    cout << WHITE << ITALIC << "Your choice: " << RESET;
    cin >> reportChoice;
    cout << RESET;

	if (reportChoice == 1)
		outQuestionReport();
	else if (reportChoice == 2)
        menuChoice();
	else
    {
        cout << RED << "Exiting the game. Thank you for playing!" << RESET << endl;
        exit(0);
	}
}

// calculates score
// Updates score and streak based on answer correctness
void calculateScore(bool correct)
{
    // Base points
    const int BASE_POINTS = 3;
    const int BONUS_3_STREAK = 5;
    const int BONUS_5_STREAK = 15;

    if (correct)
    {
        streak++;
        score += BASE_POINTS;

        if (streak == 3)
        {
            cout << YELLOW << "Congratulations! You got +" << BONUS_3_STREAK << " bonus" << RESET << endl;
            score += BONUS_3_STREAK;
        }
        else if (streak == 5)
        {
            cout << YELLOW << "Congratulations! You got +" << BONUS_5_STREAK << " bonus" << RESET << endl;
            score += BONUS_5_STREAK;
        }
    }
    else
    {
        if (difficulty == "easy")
        {
            score -= 2;
        }
        else if (difficulty == "medium")
        {
            score -= 3;
        }
        else
        {
            score -= 5;
        }
        streak = 0; // Reset streak on wrong answer
    }
    
}

// Displays the question given a question array
// If useFiftyFifty is true, hides two incorrect options
void displayQuestion(string question[], bool special)
{
    // question array format:
   // [0] = Question text
   // [1-4] = Options
   // [5] = Correct option index (1-4)


    cout << RED << BOLD << "Question: " << question[0] << RESET << endl << endl;
    int correctOption = stoi(question[5]);

    if (!special) // handle 50/50 lifeline
    {
        for (int i = 1; i < 5; i++)
            cout << i << ": " << question[i] << endl;
    }
    else
    {
        int removedCount = 0;
        for (int i = 1; i < 5; i++)
        {
            if (i != correctOption && removedCount < 2)
            {
                cout << i << ": " << STRIKETHROUGH << question[i] << RESET << endl;
                removedCount++;
            }
            else
                cout << i << ": " << question[i] << endl;
        }
    }
	cout << GREEN << "\n0: Lifelines Menu" << RESET << endl;
}

// Gets a random question from the file and stores it in questionArray
// Returns the question number selected
int getQuestion(string filename, string questionArray[],int catIndex)
{

    string line;
    int questionNum;

    while (true)       // avoiding repetition of questions by AMNA MALIK
    {
        questionNum = rand() % NUMBER_OF_QUESTIONS;
        if (!USED_QUESTIONS[catIndex][questionNum])
        {
            USED_QUESTIONS[catIndex][questionNum] = true;
            break;
        }
    }


    ifstream handler;  // file handler for file opening
    handler.open(filename);

    if (!handler)
    {
        cout << RED << "Error. File is not opening" << RESET << endl;
        return 0;
    }
    else
    {
        for (int i = 0; i < questionNum * 6; i++)             // skips to the question number
        {
            getline(handler, line);    //Each question consists of 6 lines:
                                      // 1 question + 4 options + 1 correct answer index
        }
    }               
                                      
    // Get the question
    getline(handler, line);
    questionArray[0] = line;

    // Read options
    vector<string> options(4);
    for (int i = 0; i < 4; i++)
    {
        getline(handler, options[i]);
    }

    // Gets the correct option
    getline(handler, line);
    int correctOption = stoi(line);
    handler.close();

    // Shuffle options
    vector<int> indices = { 0, 1, 2, 3 };
    shuffle(indices.begin(), indices.end(), g);

    for (int i = 0; i < 4; i++)
    {
        questionArray[i + 1] = options[indices[i]];
        if (indices[i] == correctOption - 1)
            questionArray[5] = to_string(i + 1); // Update correct option after shuffle
    }

    return questionNum;
}

// Manages lifelines: displays available lifelines, validates input, updates timers
// Returns: 
// 1 = 50/50, 2 = Skip Question, 3 = Replace Question, 4 = Extra Time, 0 = No lifeline used
int lifeLinesManager()
{
    int timeSpent = time(NULL);
    system("cls");
	printBanner(6);

    static int available = N_LIFES;   // Tracks number of available lifelines
    int chosen;

    // Display lifelines
    for (int i = 0; i < N_LIFES; i++)
    {
        if (lifeLines[i])
        {
            // Green if availiable
            cout << endl << (i + 1) << ": " << GREEN << LIFELINES[i] << RESET << endl;
        }
        else
        {
            // Gray and strike through if already used
            cout << endl << (i + 1) << ": " << GRAY << STRIKETHROUGH << LIFELINES[i] << RESET << endl;
        }
    }

    if (available == 0)
    {
        cout << RED << BOLD << "No Lifelines Available!" << RESET << endl;
        return 0;
    }

    cout << WHITE << ITALIC << "\nPick a lifeline (1-4) : ";
    cin >> chosen;
    cout << RESET;

    timeWasted += time(NULL) - timeSpent;

    // Validation
    if (chosen < 1 || chosen > N_LIFES) 
    {
        cout << "Invalid Choice!" << endl;
        return 0;
    }

    if (lifeLines[chosen - 1])
    {
        lifeLines[chosen - 1] = 0;
        available--;
    }
    else
    {
        cout << "Lifeline Already used!" << endl;
        return 0;
    }

    switch (chosen)
    {
    case 1:
        cout << GREEN << "Lifeline used: 2 of the wrong questions removed." << RESET << endl;
        return 1;
    case 2:
        cout << GREEN << "Lifeline used: Skipping to next question." << RESET << endl;
        return 2;
    case 3:
        cout << GREEN << "Lifeline used: Current question replaced." << RESET << endl;
        return 3;
    case 4:
        timeWasted += 10;
        cout << GREEN << "Lifeline used: 10 seconds added to the timer." << RESET << endl;
        return 4;
    default:
        return 0;
    }
}

// Logs the session to quiz_log.txt
void logSession()
{
    /*
    * Last Modified by Amna (12/11/25)
    * FORMAT: 
    *   -- first line Date
    *   -- Second line Name
    *   -- Third Line Score
    *   -- next QUESTIONS_PER_ROUND lines for questions
    *   -- Category   difficulty  questionNumber  Correctness
    *   -- Then an empty line
    */

    time_t now = time(nullptr);
    char date[26];
    ctime_s(date, sizeof(date), &now);

    // File Opening For Updating Data
    ofstream file;
    file.open("Saves/quiz_log.txt", ios::app);
    if (!file)
    {
        cout << RED << "Error in Opening file " << RESET << endl;
        return;
    }

    file << date;
    file << Name << endl;
    file << score << endl;

    for (int i = 0; i < QUESTIONS_PER_ROUND; i++)
    {
        file << left << setw(15) << QUESTION_REPORT[i][0]          // Category
            << setw(12) << QUESTION_REPORT[i][1]                   // Difficulty
            << setw(10) << QUESTION_REPORT[i][2]                   // Question Number
            << setw(10) << QUESTION_REPORT[i][3]                    // Correctness
            << endl;
    }
    file << endl;      // Blank line after session
    file.close();
}

// Displays the question report for the current quiz session
// Shows question number, category, difficulty, and result
void outQuestionReport()
{
    cout << endl << GREEN << BOLD << "Question Report:" << RESET << endl;
    cout << left << setw(10) << "Q.No" 
         << setw(15) << "Category" 
         << setw(12) << "Difficulty" 
         << setw(10) << "Result" << endl;

    for (int i = 0; i < QUESTIONS_PER_ROUND; i++)
    {
        cout << left << setw(10) << (i + 1)
            << setw(15) << QUESTION_REPORT[i][0]
            << setw(12) << QUESTION_REPORT[i][1];

        string resultCode = QUESTION_REPORT[i][3];
        if (resultCode == "1")
        {
            cout << setw(10) << GREEN << "Correct" << RESET << endl;
        }
        else if (resultCode == "0")
        {
            cout << setw(10) << RED << "Incorrect" << RESET << endl;
        }
        else if (resultCode == "2")
        {
            cout << setw(10) << MAGENTA << "Time Out" << RESET << endl;
        }
        else if (resultCode == "3")
        {
            cout << setw(10) << YELLOW << "Skipped" << RESET << endl;
        }
    }
    cout << endl;
	cout << "Press Enter to return to main menu...";
	cin.ignore();
	cin.get();
	menuChoice();
}

//Display high score
void highScore()
{
    string names[100];
    string line;
    int scores[100];
    int count = 0;

    // Read all scores from quiz_log.txt
    ifstream infile("Saves/quiz_log.txt");
    if (!infile.is_open())
    {
        cout << "No quiz log file found!\n";
        return;
    }
    while (1)
    {
        getline(infile,line);//skip date line
		if (line == "") // if no date line found break
            break;

        getline(infile, names[count]);
        getline(infile, line);
        scores[count] = stoi(line);
        for (int j = 1; j <= 11; j++)
        {
            getline(infile, line); // skip next 11 lines
        }

        count++;
    }
    infile.close();

    // Sort scores descending (simple bubble sort)
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (scores[j] < scores[j + 1])
            {
                swap(scores[j], scores[j + 1]);
                swap(names[j], names[j + 1]);
            }
        }
    }
    // Write top 5 to high_scores.txt
    ofstream outfile("Saves/high_scores.txt");
    if (!outfile)
    {
        cout << RED << "Error in Opening File " << RESET << endl;
        return;
    }

    int top = (count < 5) ? count : 5;

    for (int i = 0; i < top; i++) 
    {
        outfile << names[i] << ": " << scores[i] << endl;
    }
    outfile.close();
    system("cls");

    // Display top 5
    cout << DCYAN <<"\n=========== High Scores ===========\n\n" << RESET;
    for (int i = 0; i < top; i++)
    {
        cout << YELLOW << i + 1 << ". " << names[i] << " - " << scores[i] << " points\n" + RESET;
    }
    cout << DCYAN << "\n===================================\n" << RESET;

    cout << "Press Enter to return to main menu...";
    cin.ignore();
    cin.get();
	menuChoice();
    return;
}

// Store progress to resume later
void storeProgress()
{
    ofstream progress("Saves/resume.txt");
    
    if (!progress)
    {
        cout << RED << "Error in Opening resume file "  << RESET << endl;
        return;
    }

    // Basic player info
    progress << Name << endl;
    progress << score << endl;
	progress << streak << endl;

    // Lifelines availability (0 = used, 1 = available)
    for (int i = 0; i < N_LIFES; i++)
    progress << lifeLines[i] << " ";
    progress << endl;

    // Game state
    progress << difficulty << endl;
    progress << current << endl;

    // Question report so far
    for (int i = 0; i < current; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            progress << QUESTION_REPORT[i][j] << " ";
        }
        progress << endl;
    }

    // Current question in play
    for (int i = 0; i < 6; i++)
    {
        progress << currentQuestion[i] << endl;
    }

    progress.close();
}

// Loads the saved progress when user wants to resume
void loadSave()
{
    ifstream progress("Saves/resume.txt");
    if (!progress)
    {
        cout << RED <<  "Error in Opeining Resume File " << RESET << endl;
        return;
    }
    string waste;

    // Read basic player info
    getline(progress, Name);
    progress >> score;
    progress >> streak; 

    // Read lifelines availability
    for (int i = 0; i < N_LIFES; i++)
    {
        progress >> lifeLines[i];
    }

    // Read game state
    progress >> difficulty;
    progress >> current;

    // Read question report so far
    for (int i = 0; i < current ; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            progress >> QUESTION_REPORT[i][j];
        }
    }

    // Read current question
    getline(progress, waste);
    for (int i = 0; i < 6; i++)
    {
        getline(progress, currentQuestion[i]);
    }

    progress.close();
}

// Suggest a new question
void suggestQuestion()
{
    system("cls");
    string category, difficulty;
    string question;
    string options[4];
    int correct;

    cout << BOLD <<  "Suggest a New Question (Admin Review)" << RESET <<  endl;
    cout << endl;

    // Get category
    cout << "Enter Category (IQ / HISTORY / COMPUTER / SCIENCE / SPORTS) " << endl;
    cin.ignore();
    getline(cin, category);

    //Get Difficulty<
    cout << "Enter Difficulty (easy / medium / hard) " << endl;
    getline(cin, difficulty);

    cout << WHITE << "Enter Question " << RESET <<  endl;;
    getline(cin, question);

    // Get options
    for (int i = 0; i < 4; i++)
    {
        cout << "Enter Option " << i + 1 << ": ";
        getline(cin, options[i]);
    }

    cout << ITALIC <<  "Enter Correct Option Number (1-4): " << RESET;
    cin >> correct;

    // Save to file for admin review
    ofstream file("Saves/suggested.txt", ios::app);
    if (!file)
    {
        cout  << RED << "Error saving suggestion!" << RESET << endl;
        return;
    }

    file << "Category: " << category << endl;
    file << "Difficulty: " << difficulty << endl;
    file << "Question: " << question << endl;

    for (int i = 0; i < 4; i++)
    {
        file << "Option " << i + 1 << ": " << options[i] << endl;
    }

    file << "Correct Option: " << correct << endl;
    file << "Suggested By: " << Name << endl;
    file << "----------------------------------" << endl;

    file.close();

    cout  << GREEN << "\nThank you! Your question has been sent for admin review." << RESET << endl;
    cout << "Press Enter to return to main menu...";
    cin.ignore();
    cin.get();
    menuChoice();
}

// Prints the banner based on type
void printBanner(int type)
{
	int width = 75;

    cout << DYELLOW;
    for (int i = 1; i <= width; i++)
    {
        cout << "=";
    }
    cout << RESET << endl;

    cout << "\t\t" <<  DCYAN << "Kon Baneyga Crorepatti";

    switch (type)
    {
        case 1:
            cout << " - Main Menu" + RESET << endl;
            break;
        case 2:
            cout << " - Difficulty Menu" + RESET << endl;
            break;
        case 3:
            cout << " - Credentials" + RESET << endl;
            break;
        case 4:
            cout << " - Game On!" + RESET << endl;
            cout << setw((width - 20) / 2) << CYAN << "Question " << current << " of " << QUESTIONS_PER_ROUND << RESET << endl;
            break;
        case 5:
            cout << " - Game Over!" + RESET << endl;
            break;
        case 6:
            cout << " - Lifelines Menu" + RESET << endl;
			break;
    }

    cout << DYELLOW;
    for (int i = 1; i <= width; i++)
    {
        cout << "=";
    }
    cout << RESET << endl;
}