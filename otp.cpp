#include "otp.h"

#include <iostream>
#include <limits>
#include <chrono>
#include <sodium.h>

using namespace std;

//FUNCTION 01: GENERATE CRYPTOGRAPHICALLY SECURE SIX-DIGIT OTP.
int generateSecureOTP()
{
    return 100000 + randombytes_uniform(900000);
}

// FUNCTION 02: OTP VERIFICATION.
bool verifyOTP(int generatedOTP)
{
    int enteredOTP;
    int attempts = 0;

    auto startTime = std::chrono::steady_clock::now();

    cout << "\n===== OTP VERIFICATION =====\n";
    cout << "OTP expires in 5 minutes.\n";
    cout << "Maximum 3 attempts allowed.\n";

    while (attempts < 3)
    {
        auto currentTime = std::chrono::steady_clock::now();

        auto elapsed = std::chrono::duration_cast<
                           std::chrono::seconds>(
                           currentTime - startTime)
                           .count();

        if (elapsed >= 300)
        {
            cout << "\nOTP expired!\n";
            return false;
        }

        cout << "\nEnter your 6-digit OTP: ";

        if (!(cin >> enteredOTP))
        {
            cin.clear();
            cin.ignore(
                numeric_limits<streamsize>::max(), '\n');

            attempts++;

            cout << "\nInvalid OTP input!\n";
        }
        else
        {
            cin.ignore(
                numeric_limits<streamsize>::max(), '\n');

            // CHECK EXPIRATION AGAIN AFTER USER INPUT.
            currentTime = std::chrono::steady_clock::now();

            elapsed = std::chrono::duration_cast<
                          std::chrono::seconds>(
                          currentTime - startTime)
                          .count();

            if (elapsed >= 300)
            {
                cout << "\nOTP expired!\n";
                return false;
            }

            if (enteredOTP == generatedOTP)
            {
                cout << "\nOTP verified successfully!\n";
                return true;
            }

            attempts++;

            cout << "\nIncorrect OTP!\n";
        }

        cout << "Attempts remaining: "
             << 3 - attempts << endl;
    }

    cout << "\nMaximum OTP attempts reached!\n";

    return false;
}
