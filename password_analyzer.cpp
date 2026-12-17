#include "password_analyzer.h"
#include <iostream>
#include <cctype>

using namespace std;

// FUNCTION 01: CHECK IF THE PASSWORD HAS LOWERCASE LETTERS.
bool hasLowercase(const string &password)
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
bool hasUppercase(const string &password)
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
bool hasDigits(const string &password)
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
bool hasSpecialCharacters(const string &password)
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

// CHECK FOR COMMON PASSWORDS. (ADDED FUNCTION)
bool isCommonPassword(const string &password)
{
    string commonPasswords[] = {
        "password",
        "password123",
        "12345678",
        "qwerty123",
        "admin123",
        "welcome123"};

    string lowerPassword = password;

    // CONVERT PASSWORD TO LOWERCASE.
    for (char &ch : lowerPassword)
    {
        ch = static_cast<char>(
            std::tolower(static_cast<unsigned char>(ch)));
    }

    // COMPARE WITH COMMON PASSWORDS.
    for (const string &common : commonPasswords)
    {
        if (lowerPassword == common)
        {
            return true;
        }
    }

    return false;
}

// CHECK FOR THREE CONSECUTIVE REPEATED CHARACTERS.
bool hasRepeatedCharacters(const string &password)
{
    for (size_t i = 2; i < password.length(); i++)
    {
        if (password[i] == password[i - 1] &&
            password[i] == password[i - 2])
        {
            return true;
        }
    }

    return false;
}

// CHECK FOR THREE CONSECUTIVE SEQUENTIAL CHARACTERS.
bool hasSequentialCharacters(const string &password)
{
    for (size_t i = 2; i < password.length(); i++)
    {
        unsigned char a = static_cast<unsigned char>(password[i - 2]);
        unsigned char b = static_cast<unsigned char>(password[i - 1]);
        unsigned char c = static_cast<unsigned char>(password[i]);

        a = static_cast<unsigned char>(std::tolower(a));
        b = static_cast<unsigned char>(std::tolower(b));
        c = static_cast<unsigned char>(std::tolower(c));

        bool ascending =
            (b == a + 1 && c == b + 1);

        bool descending =
            (a == b + 1 && b == c + 1);

        if ((std::isalnum(a) && std::isalnum(b) && std::isalnum(c)) &&
            (ascending || descending))
        {
            return true;
        }
    }

    return false;
}

// FUNCTION 05: CALCULATE THE PASSWORD SCORE OUT OF FIVE.
// CALCULATE PASSWORD SCORE OUT OF FIVE.
int passwordScore(const string &password)
{
    int score = 0;

    if (password.length() >= 8)
        ++score;
    if (hasUppercase(password))
        ++score;
    if (hasLowercase(password))
        ++score;
    if (hasDigits(password))
        ++score;
    if (hasSpecialCharacters(password))
        ++score;

    // APPLY PENALTIES FOR WEAK PATTERNS.
    if (isCommonPassword(password))
    {
        score -= 2;
    }

    if (hasRepeatedCharacters(password))
    {
        score -= 1;
    }

    if (hasSequentialCharacters(password))
    {
        score -= 1;
    }

    // KEEP SCORE BETWEEN 0 AND 5.
    if (score < 0)
    {
        score = 0;
    }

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

// FUNCTION 07: GIVE PASSWORD IMPROVEMENT SUGGESTIONS.
void showPasswordSuggestions(const string &password)
{
    cout << "\nSuggestions:" << endl;

    // CHECK PASSWORD LENGTH.
    if (password.length() < 8)
    {
        cout << "Use at least 8 characters." << endl;
    }

    // CHECK UPPERCASE LETTERS.
    if (!hasUppercase(password))
    {
        cout << "Add an uppercase letter." << endl;
    }

    // CHECK LOWERCASE LETTERS.
    if (!hasLowercase(password))
    {
        cout << "Add a lowercase letter." << endl;
    }

    // CHECK DIGITS.
    if (!hasDigits(password))
    {
        cout << "Add at least one number." << endl;
    }

    // CHECK SPECIAL CHARACTERS.
    if (!hasSpecialCharacters(password))
    {
        cout << "Add a special character." << endl;
    }

    // CHECK COMMON PASSWORDS.
    if (isCommonPassword(password))
    {
        cout << "Avoid commonly used passwords." << endl;
    }

    // CHECK REPEATED CHARACTERS.
    if (hasRepeatedCharacters(password))
    {
        cout << "Avoid repeating the same character three times." << endl;
    }

    // CHECK SEQUENTIAL CHARACTERS.
    if (hasSequentialCharacters(password))
    {
        cout << "Avoid predictable sequences like 123 or abc." << endl;
    }
}

// FUNCTION 08: CHECK IF ALL FIVE PASSWORD CONDITIONS ARE MET.
bool allConditionsMet(const string &password)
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
