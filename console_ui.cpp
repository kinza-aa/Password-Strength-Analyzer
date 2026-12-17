#include "console_ui.h"
#include "password_analyzer.h"

#include <iostream>
#include <string>

using namespace std;

//FUNCTION 01:
// RUN PASSWORD STRENGTH ANALYZER.
string runPasswordAnalyzer()
{
    string password;

    cout << "\nEnter your password to analyze: ";
    getline(cin, password);

    cout << "\nAnalysing password...\n";

    int score = passwordScore(password);

    cout << "\nPassword Score: "
         << score << "/5";

    cout << "\nPassword Strength: "
         << passwordStrength(score) << endl;

    showPasswordSuggestions(password);

    return password;
}



// FUNCTION 11: CONFIRM PASSWORD.
bool confirmPassword(const string &password)
{
    string enteredPassword;

    cout << "\nRe-enter your password: ";
    getline(cin, enteredPassword);

    if (password == enteredPassword)
    {
        cout << "\nPasswords match!\n";
        return true;
    }
    else
    {
        cout << "\nPasswords do not match!\n";
        return false;
    }
}
