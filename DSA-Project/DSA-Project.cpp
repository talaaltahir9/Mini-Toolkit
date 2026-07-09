using namespace std;
#include <Windows.h>
#include <mmsystem.h>
#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>
#include <ctype.h>
#include <conio.h>
#include <limits>
#include <vector>
#include <cmath>
#include <iterator>
#include <map>
#include <sstream>
#include <iomanip>
#include "task_manager.h"
#include "Plagiarism.h"
#include "Calculator.h"

#undef min

#undef max
#pragma comment(lib, "winmm.lib")

// Lowercase alphabets.
char lower_alpha[] = { 'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z' };

// Function to show the correct spelling if the arrangement of the word is incorrect.
int incorrectArrangement(string input) {
    string line;
    int found = 0;
    ifstream words("words.txt");
    if (words) {
        while (getline(words, line)) {
            string Xinput = input, Ninput, permutations, Tinput, Tline, Nline, Xline = line;
            int len = Xinput.size(), flen = line.size();
            if (len == flen) {
                for (int i = 1; i < Xinput.length(); i++)
                    Ninput.push_back(input[i]);
                for (int i = 1; i < flen; i++)
                    Nline.push_back(Xline[i]);
                Xinput.resize(1);
                Xline.resize(1);
                sort(Nline.begin(), Nline.end());
                sort(Ninput.begin(), Ninput.end());
                Tinput = Xinput + Ninput;
                Tline = Xline + Nline;
                if (Tinput == Tline) {
                    found = 1;
                    cout << line << endl;
                    break;
                }
            }
        }
        words.close();
    }
    else {
        cout << endl << "Unexpected error occurred......." << endl;
    }
    return found;
}

// Function to show correct spelling if an extra character is present in the given word.
int exchangedCharacters(string input) {
    string line, Xinput;
    int found = 0;
    ifstream words("words.txt");
    if (words) {
        while (getline(words, line)) {
            int len = input.size(), flen = line.size();
            if (len == flen) {
                for (int i = len - 1; i >= 0; i--) {
                    Xinput = input;
                    Xinput[i] = lower_alpha[0];
                    for (int j = 0; j < 26; j++) {
                        if (Xinput == line) {
                            found = 1;
                            cout << line << endl;
                            break;
                        }
                        Xinput[i] = lower_alpha[j + 1];
                    }
                    if (found == 1) break;
                }
            }
        }
        words.close();
    }
    else
        cout << "\nUnexpected error occurred" << endl;
    return found;
}

// Function to show correct spelling when there is a missing character in the given word.
int missingCharacter(string input) {
    string Xinput, line, Tinput, Tline, Xline;
    int found = 0;
    ifstream words("words.txt");
    if (words) {
        while (getline(words, line)) {
            int len = input.size(), flen = line.size();
            for (int i = 0; i < 26; i++) {
                Xinput = input;
                Xline = line;
                Xinput.resize(len + 1, 'a');
                Xinput[len] = lower_alpha[i];
                len = Xinput.size();
                string Ninput, Nline;
                if (len == flen) {
                    for (int j = 1; j <= len; j++)
                        Ninput.push_back(Xinput[j]);
                    for (int j = 1; j <= flen; j++)
                        Nline.push_back(Xline[j]);
                    Xinput.resize(1);
                    Xline.resize(1);
                    sort(Nline.begin(), Nline.end());
                    sort(Ninput.begin(), Ninput.end());
                    Tinput = Xinput + Ninput;
                    Tline = Xline + Nline;
                    if (Tinput == Tline) {
                        found = 1;
                        cout << line << endl;
                        break;
                    }
                }
                if (found == 1) break;
            }
            if (found == 1) break;
        }
        words.close();
    }
    else {
        cout << "\nUnexpected error occurred\n";
    }
    return found;
}


//function to show correct spelling of there is an extra character in given word.
int extraCharacter(string input)
{
    string Xinput, line, Ninput, Tinput;
    int found = 0;
    ifstream words("words.txt");
    if (words)
    {
        while (getline(words, line))
        {
            int len = input.size(), flen = line.size();
            if ((len - 1) == flen)
            {
                for (int i = 1; i < len; i++)
                {
                    Xinput = input;
                    Xinput.erase(Xinput.begin() + i);
                    if (Xinput == line)
                    {
                        found = 1;
                        cout << line << endl;
                        break;
                    }

                }
            }
        }
        words.close();
    }
    else
    {
        cout << "\nUnexpected error occurred\n";
    }
    return found;
}

// Function to show right spelling when given word has wrong extra character and right one is missing.
int mixedExtraMissing(string input) {
    string Xinput, line, Xline;
    int found = 0;
    ifstream words("words.txt");
    if (words) {
        while (getline(words, line)) {
            int len = input.size(), flen = line.size();
            if (len == flen) {
                for (int i = 1; i < len; i++) {
                    for (int j = 0; j < 26; j++) {
                        Xinput = input;
                        Xline = line;
                        Xinput.erase(Xinput.begin() + i);
                        Xinput.resize(len, 'a');
                        Xinput[len - 1] = lower_alpha[j];
                        sort(Xinput.begin() + 1, Xinput.end());
                        sort(Xline.begin() + 1, Xline.end());
                        if (Xinput == Xline) {
                            found = 1;
                            cout << line << endl;
                            break;
                        }
                    }
                    if (found == 1) break;
                }
                if (found == 1) break;
            }
        }
        words.close();
    }
    return found;
}

void spellChecker() {
    cout << "Entering Spell-Checker...." << endl;
    system("pause");
    system("cls");
    cout << "<----- Spell Checker ----->\n";

    // Clear any leftover input buffer only once
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    while (true) {
        string input, line;
        int len, flen, correct = 0;

        cout << "Enter the word (or type 'exit' to return to the main menu): ";

        // Read user input
        getline(cin, input);

        // Check if the user wants to exit
        if (input == "exit" || input == "Exit") {
            return; // Exit the function and return to the main menu
        }

        len = input.length();
        for (int i = 0; i < len; i++)
            input[i] = tolower(input[i]);

        ifstream words("words.txt");
        if (words) {
            while (getline(words, line)) {
                flen = line.length();
                if (len == flen && line == input) {
                    correct = 1;
                    break;
                }
            }
            words.close();

            if (correct == 1) {
                cout << "\nSpelling is correct\n";
            }
            else {
                int missing = 0, extra = 0, mixed = 0, incorrect = 0, exchanged = 0;
                cout << endl << "Spelling is wrong. Possible right spellings are given below:- " << endl << endl;
                missing = missingCharacter(input);
                extra = extraCharacter(input);
                mixed = mixedExtraMissing(input);
                incorrect = incorrectArrangement(input);
                exchanged = exchangedCharacters(input);
                if (missing == 0 && extra == 0 && mixed == 0 && incorrect == 0 && exchanged == 0)
                {
                    cout << endl << "No such word exist" << endl;
                }
            }
        }
        else {
            cout << "Could not open words.txt\n";
        }

        cout << "\nPress any key to check another word or type 'exit' to return to the main menu.\n";
        _getch();  // Wait for a key press
    }
}




void end() {

    system("cls");
    system("color F4");
    cout << "\n\n\n";
    Sleep(50);
    cout << "\t\t\t\t      ================= Project D S A =================" << endl;
    Sleep(50);
    cout << "\n\n";
    Sleep(50);
    cout << "\t\t  [DEVELOPERS]";
    Sleep(50);
    cout << "\n\n";
    Sleep(50);
    cout << "\t\t |  NAME                           |        ROLL#              |     Email                         |\n\n";

    Sleep(50);
    cout << "\t\t |  1.Muhammad Ibrahim             |        23-NTU-CS-1177     |     RealIbrahim123@hotmail.com    | \n\n";
    Sleep(50);
    cout << "\t\t |  2.M.Talaal Bin Tahir           |        23-NTU-CS-1194     |     talaaltahir@outlook.com       | \n\n";
    Sleep(50);
    cout << "\n\n";
    Sleep(50);
    cout << "\t\t\t\t\t\t\t\t       SUBMITTED TO:   Mam Kanwal\n";
    Sleep(50);
    cout << "\n\n";
}

void calculator()
{
    system("cls");
    cout << "Entering Calculator...." << endl;
    system("pause");
    system("cls");
    runCalculator();
}

void plagiarismDetector() {
    cout << "\nPlagiarism Detector selected.\n";

    // Prompt for file names
    string file1, file2;
    cout << "Enter the name or path of the first file: ";
    cin >> file1;
    cout << "Enter the name or path of the second file: ";
    cin >> file2;

    // Open the files
    ifstream f1(file1), f2(file2);
    if (!f1.is_open() || !f2.is_open()) {
        cout << "Error: One or both files could not be opened.\n";
        system("pause");
        return;
    }

    // Read the contents of the files
    string content1((istreambuf_iterator<char>(f1)), istreambuf_iterator<char>());
    string content2((istreambuf_iterator<char>(f2)), istreambuf_iterator<char>());
    f1.close();
    f2.close();

    // Normalize the text by converting to lowercase and removing punctuation
    auto normalize = [](string& text) {
        transform(text.begin(), text.end(), text.begin(), ::tolower);
        text.erase(remove_if(text.begin(), text.end(), ::ispunct), text.end());
        };
    normalize(content1);
    normalize(content2);

    // Split content into words
    istringstream iss1(content1), iss2(content2);
    vector<string> words1((istream_iterator<string>(iss1)), istream_iterator<string>());
    vector<string> words2((istream_iterator<string>(iss2)), istream_iterator<string>());

    // Count matching words
    int matches = 0;
    for (const auto& word : words1) {
        if (find(words2.begin(), words2.end(), word) != words2.end()) {
            matches++;
        }
    }

    // Calculate similarity percentage
    int totalWords = max(words1.size(), words2.size());
    double similarity = (static_cast<double>(matches) / totalWords) * 100;

    // Output results
    cout << "Plagiarism Check Results:\n";
    cout << "File 1 word count: " << words1.size() << "\n";
    cout << "File 2 word count: " << words2.size() << "\n";
    cout << "Matching words: " << matches << "\n";
    cout << "Similarity: " << similarity << "%\n";

    // Allow the user to exit and return to the main menu
    char choice;
    cout << "\nPress 'm' to return to the Main Menu or any other key to perform another plagiarism check: ";
    cin >> choice;
    if (choice == 'm' || choice == 'M') {
        return;  // Exits the function and returns to the main menu
    }

    system("pause");
}



void showMainMenu() {
    system("cls");
    system("color FD");
    cout << "\n\n\n\n";
    Sleep(50);
    cout << "\t\t\t\t  ================== Mini Toolkit ==================" << endl;
    Sleep(50);
    cout << "\n\n";
    Sleep(50);
    cout << "\t\t\t\t  [MAIN MENU]" << endl;
    Sleep(50);
    cout << "\n\n";
    Sleep(50);
    cout << "\t\t\t\t |  OPTION    |        DESCRIPTION                  |\n";
    Sleep(50);
    cout << "\t\t\t\t ----------------------------------------------------\n";
    Sleep(50);
    cout << "\t\t\t\t |    1       |        Spell Checker                |\n";
    Sleep(50);
    cout << "\t\t\t\t |    2       |        Task Organizer               |\n";
    Sleep(50);
    cout << "\t\t\t\t |    3       |        Calculator                   |\n";
    Sleep(50);
    cout << "\t\t\t\t |    4       |        Plagiarism Detector          |\n";
    Sleep(50);
    cout << "\t\t\t\t |    5       |        Exit                         |\n";
    Sleep(50);
    cout << "\n";
    cout << "\t\t\t\t Select an option (1-5): ";
}


int main() {
    cout << "Playing music. Press 'q' to stop and exit the program." << endl;

    // Start playing the sound in a loop
    PlaySound(TEXT("game.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);

    int choice;
    char userInput = 'n';

    do {
        TaskManager taskOrganizer;
        showMainMenu();
        cin >> choice;

        if (cin.fail()) {  
            cin.clear();   
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  
            MessageBoxA(NULL, "Invalid Input!", "Error", MB_OK);
            system("pause");
            continue;
        }

        switch (choice) {
        case 1:
            system("cls");
            spellChecker();
            break;
        case 2:
            system("cls");
            cout << "Launching Task Organizer..." << endl;
            system("pause");
            taskOrganizer.startTaskOrganizer(); 
            break;
        case 3:
            calculator();
            break;
        case 4:
            plagiarismDetector();
            break;
        case 5:
            cout << "\nThank you for using the Mini Toolkit. Goodbye!\n";
            break;
        default:
            cout << "\nInvalid choice. Please try again.\n";
            system("pause");
        }

        if (choice == 5) {
            end();
            cout << "Enter 'q' to quit: ";
            cin >> userInput;
        }

    } while (choice != 5 || userInput != 'q');

    // Stop the sound
    PlaySound(NULL, 0, 0);

    cout << "Music stopped. Program exiting...\n";
    return 0;
}

