Password Strength Analyzer & OTP Verifier
About the Project
Password Strength Analyzer & OTP Verifier is a C++-based application developed to explore password security, user authentication, and basic account protection.

The project started as a console-based program and was later extended into a desktop application using Qt Widgets.

Our main objective was to develop a system that could evaluate password strength, identify common weaknesses, provide improvement suggestions, and demonstrate how registration, login, and OTP verification work together.

During development, we also explored password hashing, file handling, input validation, modular programming, and graphical interface development.

This project is intended for educational purposes and demonstrates authentication concepts rather than providing a production-ready security system.

Project Objectives
The main objectives of this project were:

To analyze passwords using different strength criteria.
To identify commonly used and predictable passwords.
To provide suggestions for improving password strength.
To implement user registration and login functionality.
To understand secure password storage using hashing.
To demonstrate OTP-based verification.
To practice file handling and modular programming in C++.
To develop a graphical interface for better usability.
Features
1. Password Strength Analysis
The application evaluates passwords using five basic conditions:

Minimum length of 8 characters
At least one uppercase letter
At least one lowercase letter
At least one digit
At least one special character
Each satisfied condition contributes one point to the initial password score.

The score ranges from 0 to 5.

Password strength is classified as:

0–2: Weak
3–4: Medium
5: Strong
These classifications are based on the project's educational scoring system.

2. Weak Password Pattern Detection
In addition to the basic requirements, the program checks for predictable password patterns.

These include:

Commonly used passwords
Three consecutive repeated characters
Sequential characters such as 123 or abc
Reverse sequences such as 321 or cba
The application applies score penalties when these patterns are detected.

This helps demonstrate why a password that satisfies basic character requirements may still be predictable.

3. Password Improvement Suggestions
The console password analyzer provides suggestions based on the weaknesses detected.

Examples include:

Increase password length.
Add uppercase or lowercase letters.
Include numbers.
Add special characters.
Avoid common passwords.
Avoid repeated characters.
Avoid predictable sequences.
4. Email Validation
The application performs basic email format validation during registration.

It checks for:

Empty email addresses
Missing @ symbols
Multiple @ symbols
Missing domain separators
Incorrect symbol positions
Spaces in email addresses
This is basic format validation and does not confirm whether an email address actually exists.

5. User Registration
The registration process allows users to create accounts using an email address and password.

The application:

Validates the email format.
Checks the password requirements.
Confirms the entered password.
Checks for an existing account.
Generates a verification code.
Registers the user after successful verification.
6. Secure Password Hashing
Passwords are stored using Argon2id through the libsodium library.

Instead of saving the original password directly, the application generates a salted password hash.

This allows the program to verify passwords without storing their original values in the user records.

Password hashing improves stored credential protection, but it does not make the complete authentication system production-ready.

7. Login Authentication
Registered users can log in using their email address and password.

The entered password is verified against the stored Argon2id hash.

The application displays a success or failure message based on the verification result.

8. OTP Verification
The project includes a simulated six-digit OTP system.

Features include:

Cryptographically secure OTP generation
Six-digit verification codes
Five-minute expiration period
Maximum three verification attempts per session
Incorrect OTP handling
Verification cancellation after repeated failures
For demonstration purposes, OTP codes are displayed locally rather than delivered through email.

9. Forgot Password
The application includes a demonstration password recovery process.

The user enters a registered email address and completes simulated OTP verification before choosing a new password.

The new password is checked against the password requirements and stored as an Argon2id hash.

Because the OTP is displayed locally, this process does not provide real account ownership verification.

10. File Handling
The application uses local text files to store registered account information.

File handling is used for:

Saving new accounts
Reading registered users
Checking duplicate accounts
Verifying login information
Updating password hashes
The project also explores temporary files and safer file replacement during password updates.

11. Graphical User Interface
A desktop GUI was developed using Qt Widgets.

The interface includes:

Password Analyzer
Login
Sign Up
Forgot Password
The GUI provides password input fields, buttons, verification dialogs, and password strength results.

The original console application has also been preserved as part of the project.

Technologies Used
Technology	Purpose
C++17	Main programming language
Qt Widgets	Graphical user interface
libsodium	Argon2id password hashing and secure random generation
GCC	C++ compilation
MSYS2 UCRT64	Windows development environment
CMake	Build configuration
Ninja	Build system
Visual Studio Code	Code development
Git	Version control
GitHub	Source code collaboration
Project Structure
Password-Strength-Analyzer/
|
|-- main.cpp
|-- gui_main.cpp
|
|-- password_analyzer.cpp
|-- password_analyzer.h
|
|-- authentication.cpp
|-- authentication.h
|
|-- otp.cpp
|-- otp.h
|
|-- console_ui.cpp
|-- console_ui.h
|
|-- password_tests.cpp
|
|-- CMakeLists.txt
|-- README.md
|-- .gitignore
File Responsibilities
main.cpp

Contains the console application's entry point and main menu.

gui_main.cpp

Contains the Qt graphical interface and GUI event handling.

password_analyzer.cpp / .h

Contains password evaluation functions and password strength calculations.

authentication.cpp / .h

Contains console authentication and password storage functionality.

otp.cpp / .h

Contains OTP generation and verification functions for the console application.

console_ui.cpp / .h

Contains console-based password input and confirmation functions.

password_tests.cpp

Contains automated tests for password analysis.

CMakeLists.txt

Defines how the Qt application is built.

How to Build and Run
Requirements
The project was developed on Windows using MSYS2 UCRT64.

Required components:

GCC with C++17 support
Qt 6 Widgets
libsodium
CMake
Ninja
Build the GUI
Open the MSYS2 UCRT64 terminal.

Navigate to the project directory.

Run:

cmake -S . -B build -G Ninja
cmake --build build
Run the GUI
./build/PasswordStrengthAnalyzer.exe
Build the Console Application
g++ -std=c++17 main.cpp password_analyzer.cpp authentication.cpp otp.cpp console_ui.cpp -o console_app.exe -lsodium
Run:

./console_app.exe
Testing
Automated tests were added to verify important password analysis functions.

The tests cover:

Lowercase detection
Uppercase detection
Digit detection
Special character detection
Common password detection
Repeated character detection
Sequential pattern detection
Password scoring
Compile Automated Tests
g++ -std=c++17 password_tests.cpp password_analyzer.cpp -o password_tests.exe
Run Tests
./password_tests.exe
The application also requires manual testing of:

Registration
Login
Incorrect credentials
Duplicate accounts
OTP verification
OTP expiration
Password recovery
Known Limitations
Although the project demonstrates several password security concepts, it has some limitations.

1. Simulated OTP Verification
OTP codes are displayed locally.

The application does not send verification codes through email or SMS.

Therefore, OTP verification does not establish real account ownership.

2. Local File Storage
Account information is stored in local text files rather than a database.

This approach is suitable for learning file handling, but it has limitations in scalability, concurrent access, and data management.

3. Basic Email Validation
The application checks common formatting mistakes, but does not verify email ownership or delivery.

4. Simplified Password Scoring
Password strength is evaluated using predefined rules.

The score is an educational estimate and does not guarantee resistance to password attacks.

5. Limited Authentication Protection
The project does not implement all protections required by a production authentication system.

These include comprehensive rate limiting, secure remote account recovery, and advanced account monitoring.

6. Platform Dependency
The current development and testing environment is Windows with MSYS2 UCRT64.

Additional configuration and testing may be required for other platforms.

7. Password Input Privacy
The Qt GUI masks password input fields.

The console version may display typed passwords depending on the input function used.

Future Improvements
Possible future improvements include:

Real email-based OTP verification
SQLite database integration
More advanced password strength estimation
Additional automated authentication tests
Improved account recovery security
Better error handling
Enhanced GUI design
Cross-platform testing
What We Learned
This project helped us gain practical experience with several important C++ programming concepts.

These include:

Functions and modular programming
String manipulation
Conditional statements and loops
File input and output
Password hashing
Input validation
Authentication workflows
Qt Widgets
CMake build configuration
Automated testing
Git and GitHub collaboration
One of the most important learning experiences was understanding the difference between checking password strength and securely storing passwords.

We also learned how a console-based C++ program can be extended into a graphical desktop application.

Project Status
The main application features have been implemented.

The project is currently undergoing final testing, documentation review, and team feedback before public presentation.

Note
This project was developed as a learning exercise to understand password security and authentication concepts using C++.

It should not be used as a production authentication system without further security improvements.