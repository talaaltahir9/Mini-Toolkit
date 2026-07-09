#include "Calculator.h"

using namespace std;

void ShowCal() {
    system("cls");
    system("color FD");
    Sleep(50);
    cout << "\n\n\n";
    Sleep(50);
    cout << "\t\t\t\t ---------------------------------------------------" << endl;
    Sleep(50);
    cout << "\t\t\t\t -----                                         -----" << endl;
    Sleep(50);
    cout << "\t\t\t\t ---                                             ---" << endl;
    Sleep(50);
    cout << "\t\t\t\t --                   SCIENTIFIC                  --" << endl;
    Sleep(50);
    cout << "\t\t\t\t --                   CALCULATOR                  --" << endl;
    Sleep(50);
    cout << "\t\t\t\t ---                                             ---" << endl;
    Sleep(50);
    cout << "\t\t\t\t -----                                         -----" << endl;
    Sleep(50);
    cout << "\t\t\t\t ---------------------------------------------------" << endl;
    Sleep(50);
    cout << "\t\t\t\t -       +        |        -        |       *      -" << endl;
    Sleep(50);
    cout << "\t\t\t\t -      ADD       |     SUBTRACT    |    MULTIPLY  -" << endl;
    Sleep(50);
    cout << "\t\t\t\t ---------------------------------------------------" << endl;
    Sleep(50);
    cout << "\t\t\t\t -       /        |        m        |       l      -" << endl;
    Sleep(50);
    cout << "\t\t\t\t -     DIVIDE     |     MODULUS     |      LOG     -" << endl;
    Sleep(50);
    cout << "\t\t\t\t ---------------------------------------------------" << endl;
    Sleep(50);
    cout << "\t\t\t\t -       S        |        C        |       P      -" << endl;
    Sleep(50);
    cout << "\t\t\t\t -     SQUARE     |       CUBE      |     POWER    -" << endl;
    Sleep(50);
    cout << "\t\t\t\t ---------------------------------------------------" << endl;
    Sleep(50);
    cout << "\t\t\t\t -       s        |        c        |       t      -" << endl;
    Sleep(50);
    cout << "\t\t\t\t -      SIN       |       COS       |      TAN     -" << endl;
    Sleep(50);
    cout << "\t\t\t\t ---------------------------------------------------" << endl;
    Sleep(50);
    cout << "\t\t\t\t -       r        |        k        |       h      -" << endl;
    Sleep(50);
    cout << "\t\t\t\t -     SQ.ROOT    |      CLEAR      |     HISTORY  -" << endl;
    Sleep(50);
    cout << "\t\t\t\t ---------------------------------------------------" << endl;
    Sleep(50);
    cout << "\t\t\t\t -                |        .        |              -" << endl;
    Sleep(50);
    cout << "\t\t\t\t -                |      RETURN     |              -" << endl;
    Sleep(50);
    cout << "\t\t\t\t ---------------------------------------------------" << endl;
    Sleep(50);
}

void ShowOutput(double answer) {
    system("cls");
    system("color FD");
    Sleep(50);
    cout << "\n\n\n";
    Sleep(50);
    cout << "\t\t\t\t ---------------------------------------------------" << endl;
    Sleep(50);
    cout << "\t\t\t\t -----                                         -----" << endl;
    Sleep(50);
    cout << "\t\t\t\t ---                             -------------------" << endl;
    Sleep(50);
    cout << "\t\t\t\t --      CURRENT                |                   |" << endl;
    Sleep(50);
    cout << "\t\t\t\t --     OUTPUT IS:              |\t  " << answer << "\t   | " << endl;
    Sleep(50);
    cout << "\t\t\t\t ---                             -------------------" << endl;
    Sleep(50);
    cout << "\t\t\t\t -----                                         -----" << endl;
    Sleep(50);
    cout << "\t\t\t\t ---------------------------------------------------" << endl;
    Sleep(50);
    cout << "\t\t\t\t -       +        |        -        |       *      -" << endl;
    Sleep(50);
    cout << "\t\t\t\t -      ADD       |     SUBTRACT    |    MULTIPLY  -" << endl;
    Sleep(50);
    cout << "\t\t\t\t ---------------------------------------------------" << endl;
    Sleep(50);
    cout << "\t\t\t\t -       /        |        m        |       l      -" << endl;
    Sleep(50);
    cout << "\t\t\t\t -     DIVIDE     |     MODULUS     |      LOG     -" << endl;
    Sleep(50);
    cout << "\t\t\t\t ---------------------------------------------------" << endl;
    Sleep(50);
    cout << "\t\t\t\t -       S        |        C        |       P      -" << endl;
    Sleep(50);
    cout << "\t\t\t\t -     SQUARE     |       CUBE      |     POWER    -" << endl;
    Sleep(50);
    cout << "\t\t\t\t ---------------------------------------------------" << endl;
    Sleep(50);
    cout << "\t\t\t\t -       s        |        c        |       t      -" << endl;
    Sleep(50);
    cout << "\t\t\t\t -      SIN       |       COS       |      TAN     -" << endl;
    Sleep(50);
    cout << "\t\t\t\t ---------------------------------------------------" << endl;
    Sleep(50);
    cout << "\t\t\t\t -       r        |        k        |       .      -" << endl;
    Sleep(50);
    cout << "\t\t\t\t -     SQ.ROOT    |     CLEAR       |     RETURN   -" << endl;
    Sleep(50);
    cout << "\t\t\t\t -       h        |                   -           -" << endl;
    Sleep(50);
    cout << "\t\t\t\t -     HISTORY    |                                 -" << endl;
    Sleep(50);
    cout << "\t\t\t\t ---------------------------------------------------" << endl;
    Sleep(50);
}

void ShowHistory(stack<double> history) {
    system("cls");
    system("color 09");
    Sleep(50);
    cout << "\n\n\n\n";
    Sleep(50);
    if (history.empty()) {
        cout << "\t\t\tNo history available!" << endl;
    }
    else {
        cout << "\t\t\tCalculation History:" << endl;
        stack<double> temp = history;
        while (!temp.empty()) {
            cout << "\t\t\t" << temp.top() << endl;
            temp.pop();
        }
    }
    Sleep(50);
    cout << "\t\t\tPress any key to return to the calculator..." << endl;
    cin.ignore();
    cin.get();
}

void runCalculator()
{
    double num1 = 0.0, num2 = 0.0;
    double answer = 0.0;
    char inp = '\n';
    bool converter = false;
    stack<double> history;  // Stack to store the history of results

    while (inp != '.') {
        if (converter == true) {
            ShowOutput(answer);
            cout << "\t\t\tEnter choice: ";
            cin >> inp;

            if (inp == 'h') {
                // Show calculation history
                ShowHistory(history);
                continue;  // Skip further processing in this iteration
            }

            if (inp == '+' || inp == '-' || inp == '*' || inp == '/' || inp == 'm' || inp == 'p') {
                num1 = answer;
                cout << "\t\t\tEnter num2: ";
                cin >> num2;
            }
            else if (inp == 'k' || inp == '.') {
                // Clear all history if needed
            }
            else {
                num1 = answer;
            }
        }
        else {
            ShowCal();
            cout << "\t\t\tEnter choice: ";
            cin >> inp;

            if (inp == 'h') {
                // Show calculation history
                ShowHistory(history);
                continue;  // Skip further processing in this iteration
            }

            if (inp == '+' || inp == '-' || inp == '*' || inp == '/' || inp == 'm' || inp == 'P') {
                cout << "\t\t\tEnter num1: ";
                cin >> num1;
                cout << "\t\t\tEnter num2: ";
                cin >> num2;
            }
            else if (inp == 'k' || inp == '.') {
                // No action required
            }
            else {
                cout << "\t\t\tEnter the Number: ";
                cin >> num1;
            }

            converter = true;
        }

        switch (inp) {
        case '+':
            answer = num1 + num2;
            break;

        case '-':
            answer = num1 - num2;
            break;

        case '*':
            answer = num1 * num2;
            break;

        case '/':
            if (num2 != 0) {
                answer = num1 / num2;
            }
            else {
                cout << "\t\t\tError! Division by zero!" << endl;
                continue;
            }
            break;

        case 'm':
            answer = int(num1) % int(num2);
            break;

        case 'l':
            answer = log(num1);
            break;

        case 'S':
            answer = num1 * num1;
            break;

        case 'C':
            answer = num1 * num1 * num1;
            break;

        case 'P':
            answer = pow(num1, num2);
            break;

        case 's':
            answer = sin(num1);
            break;

        case 'c':
            answer = cos(num1);
            break;

        case 't':
            answer = tan(num1);
            break;

        case 'r':
            answer = sqrt(num1);
            break;

        case '.':
            break;

        case 'k':
            converter = false;
            break;

        default:
            cout << "\t\t\tYou entered an invalid Value!!!" << endl;
        }

        // Push the result into the history stack
        if (inp != 'h' && inp != 'k' && inp != '.') {
            history.push(answer);
        }

        system("cls");
    }

}