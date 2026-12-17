#ifndef AUTHENTICATION_H
#define AUTHENTICATION_H

#include <string>

bool isValidEmail(const std::string &email);

bool hashPassword(
    const std::string &password,
    std::string &hashedPassword);

bool registerUser(std::string email, std::string password);

bool loginUser();

void forgotPassword();

bool verifyUserCredentials(
    const std::string &email,
    const std::string &password);

#endif