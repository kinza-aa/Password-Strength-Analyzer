#include <iostream>
#include <cassert>
#include "password_analyzer.h"

using namespace std;

int main()
{
    assert(hasLowercase("Kinza123") == true);
    assert(hasUppercase("kinza123") == false);
    assert(hasDigits("Kinza@123") == true);
    assert(hasSpecialCharacters("Kinza123") == false);

    assert(isCommonPassword("Password123") == true);
    assert(hasRepeatedCharacters("Kinza@@@") == true);
    assert(hasSequentialCharacters("Kinza123") == true);

    assert(passwordScore("Kz@7mP!2") == 5);
    assert(passwordScore("Kinza@@@123") == 3);

    cout << "All password tests passed!" << endl;

    return 0;
}