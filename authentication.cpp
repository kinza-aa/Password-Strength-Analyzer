#include "authentication.h"
#include "password_analyzer.h"
#include "otp.h"
#include "console_ui.h"

#include <iostream>
#include <fstream>
#include <cstdio>
#include <sodium.h>

using namespace std;

// FUNCTION#01
bool isValidEmail(const string &email)
{
    // CHECK IF EMAIL IS EMPTY
    if (email.empty())
    {
        return false;
    }

    // CHECK FOR SPACES.
    if (email.find(' ') != string::npos)
    {
        return false;
    }

    // FIND @ SYMBOL.
    size_t atPosition = email.find('@');

    // CHECK @ POSITION.
    if (atPosition == string::npos || atPosition == 0)
    {
        return false;
    }

    // CHECK FOR MULTIPLE @ SYMBOLS.
    if (email.find('@', atPosition + 1) != string::npos)
    {
        return false;
    }

    // FIND DOT AFTER @.
    size_t dotPosition = email.find('.', atPosition + 1);

    // CHECK DOT POSITION.
    if (dotPosition == string::npos ||
        dotPosition <= atPosition + 1 ||
        dotPosition == email.length() - 1)
    {
        return false;
    }

    return true;
}

// FUNCTION#02
//  GENERATE A SECURE PASSWORD HASH.
bool hashPassword(const string &password, string &hashedPassword)
{
    char hash[crypto_pwhash_STRBYTES];

    if (crypto_pwhash_str(
            hash,
            password.c_str(),
            password.length(),
            crypto_pwhash_OPSLIMIT_INTERACTIVE,
            crypto_pwhash_MEMLIMIT_INTERACTIVE) != 0)
    {
        return false;
    }

    hashedPassword = hash;

    return true;
}

// FUNCTION#03
bool registerUser(string email, string password)
{
    string savedEmail, savedPassword;

    // CHECK EXISTING USER INFORMATION.
    ifstream readFile("users_test.txt");

    if (readFile.is_open())
    {
        while (readFile >> savedEmail >> savedPassword)
        {
            if (savedEmail == email)
            {
                readFile.close();

                cout << "\nError! This email is already registered.\n";

                return false;
            }
        }

        readFile.close();
    }

    // GENERATE SECURE PASSWORD HASH.
    string hashedPassword;

    if (!hashPassword(password, hashedPassword))
    {
        cout << "\nError! Password hashing failed.\n";
        return false;
    }

    // CREATE OR OPEN THE FILE IN APPEND MODE.
    ofstream writeFile("users_test.txt", ios::app);

    if (!writeFile.is_open())
    {
        cout << "\nUnable to create or open users_test.txt.";
        return false;
    }

    // SAVE USER INFORMATION.
    writeFile << email << " " << hashedPassword << endl;

    if (!writeFile.good())
    {
        cout << "\nError while saving user information.";
        return false;
    }

    writeFile.close();

    cout << "\nUser information saved successfully!";

    return true;
}

// FUNCTION#04 LOGIN AND VERIFY USER INFORMATION.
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
    ifstream readFile("users_test.txt");

    if (!readFile.is_open())
    {
        cout << "\nNo registered accounts found.";
        cout << "\nPlease sign up first.\n";

        return false;
    }

    // CHECK ENTERED DETAILS AGAINST SAVED DETAILS.
    while (readFile >> savedEmail >> savedPassword)
    {
        if (email == savedEmail)
        {
            // VERIFY THE ENTERED PASSWORD AGAINST THE STORED HASH.
            if (crypto_pwhash_str_verify(
                    savedPassword.c_str(),
                    password.c_str(),
                    password.length()) == 0)
            {
                readFile.close();

                cout << "\nLogin successful!";
                cout << "\nWelcome to the Password Strength Analyzer!\n";

                return true;
            }

            break;
        }
    }
    readFile.close();

    cout << "\nIncorrect email or password.";
    cout << "\nLogin failed. Please try again.\n";

    return false;
}

// FUNCTION#05 FORGOT PASSWORD.

void forgotPassword()
{
    cout << "\nAccount found!\n";

    string email, savedEmail, savedPassword, newPassword;
    bool found = false;
    bool passwordChanged = false;

    cout << "\n========== FORGOT PASSWORD ==========\n";
    cout << "\nDEMO MODE: Account ownership is not verified.\n";

    cout << "\nEnter your registered email: ";
    getline(cin, email);

    ifstream readFile("users_test.txt");

    if (!readFile.is_open())
    {
        cout << "\nNo registered accounts found.\n";
        return;
    }

    ofstream tempFile("users_temp.txt", ios::trunc);

    if (!tempFile.is_open())
    {
        cout << "\nUnable to create temporary file.\n";
        return;
    }

    // READ EXISTING ACCOUNTS.
    while (readFile >> savedEmail >> savedPassword)
    {
        if (savedEmail == email)
        {
            found = true;

            // GENERATE OTP.
            int otp = generateSecureOTP();

            cout << "\n===== PASSWORD RESET VERIFICATION =====\n";
            cout << "Your OTP is: " << otp << endl;

            // VERIFY OTP.
            if (verifyOTP(otp))
            {
                newPassword = runPasswordAnalyzer();

                if (!allConditionsMet(newPassword))
                {
                    cout << "\nPassword change unsuccessful.\n";
                    cout << "All five conditions must be met.\n";
                }
                else if (confirmPassword(newPassword))
                {
                    string hashedPassword;

                    if (hashPassword(newPassword, hashedPassword))
                    {
                        savedPassword = hashedPassword;
                        passwordChanged = true;
                    }
                    else
                    {
                        cout << "\nPassword hashing failed.\n";
                    }
                }
                else
                {
                    cout << "\nPassword change cancelled.\n";
                }
            }
            else
            {
                cout << "\nOTP verification failed.\n";
                cout << "Password reset cancelled.\n";
            }
        }
        // WRITE ACCOUNT INFORMATION.
        tempFile << savedEmail << " "
                 << savedPassword << '\n';

        if (!tempFile.good())
        {
            cout << "\nError writing temporary file.\n";
            readFile.close();
            tempFile.close();
            remove("users_temp.txt");
            return;
        }
    }

    // CHECK FOR FILE READING ERRORS.
    if (readFile.bad())
    {
        cout << "\nError reading user records.\n";
        readFile.close();
        tempFile.close();
        remove("users_temp.txt");
        return;
    }

    readFile.close();

    tempFile.flush();

    if (!tempFile.good())
    {
        cout << "\nError saving temporary file.\n";
        tempFile.close();
        remove("users_temp.txt");
        return;
    }

    tempFile.close();

    if (!found)
    {
        cout << "\nAccount not found.\n";
        remove("users_temp.txt");
        return;
    }

    if (!passwordChanged)
    {
        remove("users_temp.txt");
        return;
    }

    // PRESERVE ORIGINAL FILE BEFORE REPLACEMENT.
    if (rename("users_test.txt", "users_previous.txt") != 0)
    {
        cout << "\nUnable to preserve original file.\n";
        remove("users_temp.txt");
        return;
    }

    // REPLACE ORIGINAL WITH UPDATED FILE.
    if (rename("users_temp.txt", "users_test.txt") != 0)
    {
        cout << "\nUnable to update user file.\n";

        // ATTEMPT TO RESTORE ORIGINAL FILE.
        if (rename("users_previous.txt", "users_test.txt") != 0)
        {
            cout << "Recovery failed! Original data is in "
                 << "users_previous.txt.\n";
        }

        return;
    }

    cout << "\nPassword changed successfully!\n";
    cout << "Previous user file preserved as users_previous.txt.\n";
}

// VERIFY LOGIN CREDENTIALS FOR GUI.
bool verifyUserCredentials(
    const string &email,
    const string &password)
{
    string savedEmail;
    string savedHash;

    ifstream readFile("users_test.txt");

    if (!readFile.is_open())
    {
        return false;
    }

    while (readFile >> savedEmail >> savedHash)
    {
        if (email == savedEmail)
        {
            return crypto_pwhash_str_verify(
                       savedHash.c_str(),
                       password.c_str(),
                       password.length()) == 0;
        }
    }

    return false;
}