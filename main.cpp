#include <cctype>
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <limits>
#include <cstdio>
using namespace std;

// FUNCTION 01: CHECK IF THE PASSWORD HAS LOWERCASE LETTERS.
bool hasLowercase(const string& password)
{
    for (unsigned char ch : password)
    {
        if (islower(ch))
        {
            return true;
        }
    }
    return false;
}


// FUNCTION 02: CHECK IF THE PASSWORD HAS UPPERCASE LETTERS.
bool hasUppercase(const string& password)
{
    for (unsigned char ch : password)
    {
        if (isupper(ch))
        {
            return true;
        }
    }
    return false;
}


// FUNCTION 03: CHECK IF THE PASSWORD HAS ANY DIGITS.
bool hasDigits(const string& password)
{
    for (unsigned char ch : password)
    {
        if (isdigit(ch))
        {
            return true;
        }
    }
    return false;
}


// FUNCTION 04: CHECK IF THE PASSWORD HAS SPECIAL CHARACTERS.
bool hasSpecialCharacters(const string& password)
{
    for (unsigned char ch : password)
    {
        if (!isalnum(ch))
        {
            return true;
        }
    }
    return false;
}


// FUNCTION 05: CALCULATE THE PASSWORD SCORE OUT OF FIVE.
int passwordScore(const string& password)
{
    int score = 0;

    if (password.length() >= 8) ++score;
    if (hasUppercase(password)) ++score;
    if (hasLowercase(password)) ++score;
    if (hasDigits(password)) ++score;
    if (hasSpecialCharacters(password)) ++score;

    return score;
}


// FUNCTION 06: DETERMINE PASSWORD STRENGTH.
string passwordStrength(int score)
{
    if (score <= 2)
    {
        return "Weak.";
    }
    else if (score <= 4)
    {
        return "Medium.";
    }
    return "Strong.";
}


// FUNCTION 07: GIVE SUGGESTIONS ABOUT THE PASSWORD.
void showPasswordSuggestions(const string& password)
{
    cout << "\nSuggestions:" << endl;

    if (password.length() < 8)
    {
        cout << "Use at least 8 characters." << endl;
    }
    if (!hasUppercase(password))
    {
        cout << "Add an uppercase letter." << endl;
    }
    if (!hasLowercase(password))
    {
        cout << "Add a lowercase letter." << endl;
    }
    if (!hasDigits(password))
    {
        cout << "Add at least one number." << endl;
    }
    if (!hasSpecialCharacters(password))
    {
        cout << "Add a special character." << endl;
    }
}


// FUNCTION 08: CHECK IF ALL FIVE PASSWORD CONDITIONS ARE MET.
bool allConditionsMet(const string& password)
{
    if (password.length() >= 8 &&
        hasUppercase(password) &&
        hasLowercase(password) &&
        hasDigits(password) &&
        hasSpecialCharacters(password))
    {
        return true;
    }

    return false;
}


// FUNCTION 09: REGISTER AND SAVE USER INFORMATION.
bool registerUser(string email, string password)
{
    string savedEmail, savedPassword;

    // CHECK EXISTING USER INFORMATION.
    ifstream readFile("users.txt");

    if (readFile.is_open())
    {
        while (readFile >> savedEmail >> savedPassword)
        {
            if (savedEmail == email)
            {
                readFile.close();

                if (savedPassword == password)
                {
                    cout << "\nAccount already exists.";
                }
                else
                {
                    cout << "\nError! Email already registered "
                         << "with a different password.";
                }

                return false;
            }
        }

        readFile.close();
    }

    // CREATE OR OPEN THE FILE IN APPEND MODE.
    ofstream writeFile("users.txt", ios::app);

    if (!writeFile.is_open())
    {
        cout << "\nUnable to create or open users.txt.";
        return false;
    }

    // SAVE USER INFORMATION.
    writeFile << email << " " << password << endl;

    if (!writeFile.good())
    {
        cout << "\nError while saving user information.";
        return false;
    }

    writeFile.close();

    cout << "\nUser information saved successfully!";

    return true;
}


// FUNCTION 10: THE PASSWORD ANALYZER DISPLAY.
string runPasswordAnalyzer()
{
    string password;

    cout << "\nEnter your password to analyze: ";
    getline(cin, password);

    cout << "\nAnalysing password...\n";

    int score = passwordScore(password);

    cout << "\nPassword Score: " << score << "/5";

    cout << "\nPassword Strength: "
         << passwordStrength(score) << endl;

    showPasswordSuggestions(password);

    return password;
}


// FUNCTION 11: CONFIRM PASSWORD.
bool confirmPassword(const string& password)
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


// FUNCTION 12: GENERATE RANDOM SIX-DIGIT OTP.
int generateOTP()
{
    int otp = 100000 + rand() % 900000;

    return otp;
}


// FUNCTION 13: OTP VERIFICATION.
bool verifyOTP(int generatedOTP)
{
    int enteredOTP;

    cout << "\n===== OTP VERIFICATION =====\n";

    cout << "Enter the 6-digit OTP: ";

    if (!(cin >> enteredOTP))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\nInvalid OTP input!\n";
        return false;
    }

    // CLEAR THE INPUT BUFFER.
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (enteredOTP == generatedOTP)
    {
        cout << "\nOTP verified successfully!\n";
        return true;
    }
    else
    {
        cout << "\nIncorrect OTP!\n";
        return false;
    }
}


// FUNCTION 14: LOGIN AND VERIFY USER INFORMATION.
bool loginUser()
{
    string email;
    string password;
    string savedEmail;
    string savedPassword;

    cout << "\n========== LOGIN ==========\n";

    cout << "\nEnter your email address: ";
    getline(cin, email);

    cout << "Enter your password: ";
    getline(cin, password);

    // OPEN THE FILE TO READ REGISTERED USERS.
    ifstream readFile("users.txt");

    if (!readFile.is_open())
    {
        cout << "\nNo registered accounts found.";
        cout << "\nPlease sign up first.\n";

        return false;
    }

    // CHECK ENTERED DETAILS AGAINST SAVED DETAILS.
    while (readFile >> savedEmail >> savedPassword)
    {
        if (email == savedEmail && password == savedPassword)
        {
            readFile.close();

            cout << "\nLogin successful!";
            cout << "\nWelcome to the Password Strength Analyzer!\n";

            return true;
        }
    }

    readFile.close();

    cout << "\nIncorrect email or password.";
    cout << "\nLogin failed. Please try again.\n";

    return false;
}


// FUNCTION 15: FORGOT PASSWORD.
void forgotPassword()
{
    string email;
    string savedEmail;
    string savedPassword;
    string newPassword;

    bool found = false;

    cout << "\n========== FORGOT PASSWORD ==========\n";

    cout << "\nEnter your registered email: ";
    getline(cin, email);

    // OPEN THE ORIGINAL USER FILE.
    ifstream readFile("users.txt");

    if (!readFile.is_open())
    {
        cout << "\nNo registered accounts found.\n";
        return;
    }

    // CREATE A TEMPORARY FILE.
    ofstream tempFile("users_temp.txt");

    if (!tempFile.is_open())
    {
        cout << "\nUnable to create temporary file.\n";
        readFile.close();
        return;
    }

    // SEARCH FOR THE REGISTERED EMAIL.
    while (readFile >> savedEmail >> savedPassword)
    {
        if (savedEmail == email)
        {
            found = true;

            cout << "\nAccount found!\n";

            // ENTER NEW PASSWORD.
            newPassword = runPasswordAnalyzer();

            // CHECK PASSWORD CONDITIONS.
            if (!allConditionsMet(newPassword))
            {
                cout << "\nPassword change unsuccessful.";
                cout << "\nAll five password conditions must be met.\n";

                // KEEP THE OLD PASSWORD.
                tempFile << savedEmail << " "
                         << savedPassword << endl;
            }

            // CONFIRM THE NEW PASSWORD.
            else if (confirmPassword(newPassword))
            {
                // SAVE THE NEW PASSWORD.
                tempFile << savedEmail << " "
                         << newPassword << endl;

                cout << "\nPassword changed successfully!\n";
            }
            else
            {
                // KEEP THE OLD PASSWORD IF CONFIRMATION FAILS.
                tempFile << savedEmail << " "
                         << savedPassword << endl;

                cout << "\nPassword change cancelled.\n";
            }
        }
        else
        {
            // COPY OTHER USERS' INFORMATION UNCHANGED.
            tempFile << savedEmail << " "
                     << savedPassword << endl;
        }
    }

    readFile.close();
    tempFile.close();

    // CHECK WHETHER THE EMAIL WAS FOUND.
    if (!found)
    {
        cout << "\nNo account found with this email.\n";
        remove("users_temp.txt");
        return;
    }

    // REPLACE THE ORIGINAL FILE WITH THE UPDATED FILE.
    if (remove("users.txt") != 0)
    {
        cout << "\nUnable to update the original user file.\n";
        remove("users_temp.txt");
        return;
    }

    if (rename("users_temp.txt", "users.txt") != 0)
    {
        cout << "\nUnable to rename the temporary file.\n";
        return;
    }
}


// FUNCTION 16: OPENING MENU.
void openingManu()
{
    int choice;
    string email;
    string password;
    char confirm;

    // KEEP DISPLAYING THE MENU UNTIL EXIT IS SELECTED.
    do
    {
        cout << "\n===== PASSWORD STRENGTH ANALYZER =====\n";

        cout << "1. Login\n";
        cout << "2. SignUp\n";
        cout << "3. Forgot Password\n";
        cout << "4. Exit\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice))
        {
            cout << "\nInvalid input. Please enter a number.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        // CLEAR THE INPUT BUFFER AFTER MENU CHOICE.
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
            // LOGIN OPTION.
            case 1:
            {
                loginUser();
                break;
            }

            // SIGNUP OPTION.
            case 2:
                cout << "\nSignup selected.\n";

                // EMAIL INPUT.
                cout << "\nEnter your email address: ";
                getline(cin, email);

                // PASSWORD ANALYSIS.
                password = runPasswordAnalyzer();

                // CHECK ALL FIVE CONDITIONS.
                if (!allConditionsMet(password))
                {
                    cout << "\nSignup blocked!";
                    cout << "\nAll five password conditions must be met.\n";
                    break;
                }

                cout << "\nAll five password conditions satisfied!\n";

                // CONFIRM PASSWORD.
                if (!confirmPassword(password))
                {
                    cout << "\nSignup cancelled.\n";
                    break;
                }

                // SIGNUP CONFIRMATION.
                cout << "\nContinue with signup? (Y/N): ";

                cin >> confirm;

                // CLEAR THE INPUT BUFFER.
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                switch (confirm)
                {
                    case 'Y':
                    case 'y':
                    {
                        // GENERATE OTP.
                        int otp = generateOTP();

                        cout << "\nYour OTP is: " << otp << endl;

                        // VERIFY OTP.
                        if (verifyOTP(otp))
                        {
                            // REGISTER USER AFTER OTP VERIFICATION.
                            registerUser(email, password);
                        }
                        else
                        {
                            cout << "\nSignup unsuccessful. "
                                 << "OTP verification failed.\n";
                        }

                        break;
                    }

                    case 'N':
                    case 'n':
                        cout << "\nSignup cancelled.\n";
                        break;

                    default:
                        cout << "\nInvalid choice.\n";
                        break;
                }

                break;

            // FORGOT PASSWORD OPTION.
            case 3:
            {
                forgotPassword();
                break;
            }

            // EXIT OPTION.
            case 4:
                cout << "\nThank you for using the Password Strength Analyzer!\n";
                break;

            default:
                cout << "\nInvalid choice. Please select 1, 2, 3, or 4.\n";
                break;
        }

    } while (choice != 4);
}


// MAIN FUNCTION.
int main()
{
    srand(time(0));

    openingManu();

    return 0;
}
