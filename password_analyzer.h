#ifndef PASSWORD_ANALYZER_H
#define PASSWORD_ANALYZER_H

#include <string>

bool hasLowercase(const std::string& password);
bool hasUppercase(const std::string& password);
bool hasDigits(const std::string& password);
bool hasSpecialCharacters(const std::string& password);

bool isCommonPassword(const std::string& password);
bool hasRepeatedCharacters(const std::string& password);
bool hasSequentialCharacters(const std::string& password);

int passwordScore(const std::string& password);
std::string passwordStrength(int score);

void showPasswordSuggestions(const std::string& password);
bool allConditionsMet(const std::string& password);

#endif