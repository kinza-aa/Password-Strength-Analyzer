#include <iostream>
#include <string>
#include <limits>
#include <sodium.h>
#include <cstdlib>
#include <ctime>
#include "password_analyzer.h"
#include "authentication.h"
#include "otp.h"
#include "console_ui.h"

using namespace std;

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

            // VALIDATE EMAIL ADDRESS.
            if (!isValidEmail(email))
            {
                cout << "\nInvalid email address!";
                cout << "\nPlease enter a valid email.\n";
                break;
            }

            cout << "\nEmail validated successfully!\n";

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
                int otp = generateSecureOTP();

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
    // INITIALIZE LIBSODIUM.
    if (sodium_init() < 0)
    {
        cout << "Error: Unable to initialize security library.\n";
        return 1;
    }

    openingManu();

    return 0;
}