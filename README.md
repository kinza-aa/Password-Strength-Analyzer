# 🔐 Password Strength Analyzer & OTP Verifier

A C++ desktop application developed to explore **password security, user authentication, and basic account protection** using Qt Widgets and libsodium.

## 📌 About the Project

Password Strength Analyzer & OTP Verifier started as a console-based C++ program and was later extended into a desktop application using **Qt Widgets**.

The main goal was to build a system that could evaluate password strength, identify common weaknesses, provide improvement suggestions, and demonstrate how registration, login, and OTP verification work together.

During development, we explored password hashing, file handling, input validation, modular programming, and GUI development.

> **Note:** This project is intended for educational purposes and is not a production-ready authentication system.

---

## 🎯 Project Objectives

- Analyze passwords using different strength criteria.
- Identify common and predictable password patterns.
- Provide suggestions for improving password strength.
- Implement user registration and login functionality.
- Understand secure password storage using hashing.
- Demonstrate OTP-based verification.
- Practice file handling and modular programming in C++.
- Develop a graphical interface for better usability.

---

## ✨ Features

### 1. Password Strength Analysis

The application evaluates passwords using five basic conditions:

- Minimum length of **8 characters**
- At least one **uppercase letter**
- At least one **lowercase letter**
- At least one **digit**
- At least one **special character**

Each satisfied condition adds one point to the initial password score.

**Password Strength Classification:**

| Score | Strength |
|-------|----------|
| 0–2 | Weak |
| 3–4 | Medium |
| 5 | Strong |

These classifications are based on the project's educational scoring system. Weak-pattern penalties may reduce the initial score.

### 2. Weak Password Pattern Detection

The program checks for predictable password patterns, including:

- Commonly used passwords
- Three consecutive repeated characters
- Sequential characters such as `123` or `abc`
- Reverse sequences such as `321` or `cba`

**How it works:** The application applies score penalties when these patterns are detected.

This demonstrates why a password that meets basic character requirements may still be predictable.

### 3. Password Improvement Suggestions

The console password analyzer provides suggestions based on detected weaknesses.

Examples include:

- Increase password length.
- Add uppercase or lowercase letters.
- Include numbers.
- Add special characters.
- Avoid common passwords.
- Avoid repeated characters.
- Avoid predictable sequences.

### 4. Email Validation

The application performs basic email format validation during registration.

It checks for:

- Empty email addresses
- Missing `@` symbols
- Multiple `@` symbols
- Missing domain separators
- Incorrect symbol positions
- Spaces in email addresses

**Limitation:** Email validation checks the format but does not confirm whether an email address exists.

### 5. User Registration

Users can create accounts using an email address and password.

**Registration Process:**

1. Validate the email format.
2. Check password requirements.
3. Confirm the entered password.
4. Check whether the account already exists.
5. Generate a verification code.
6. Register the user after successful OTP verification.

### 6. Secure Password Hashing

Passwords are stored using **Argon2id** through the **libsodium** library.

Instead of storing the original password, the application generates a salted password hash.

**Benefits:**

- Original passwords are not stored directly in new account records.
- Passwords can be verified against stored hashes.
- Unique salts help protect against precomputed password attacks.

Password hashing improves stored credential protection but does not make the complete authentication system production-ready.

### 7. Login Authentication

Registered users can log in using their email address and password.

The application:

- Searches for the registered email.
- Retrieves the stored Argon2id hash.
- Verifies the entered password against the hash.
- Displays a success or failure message.

### 8. OTP Verification

The project includes a **simulated six-digit OTP verification system**.

**Features:**

- Cryptographically secure OTP generation
- Six-digit verification codes
- **5-minute expiration**
- Maximum **3 verification attempts per session**
- Incorrect OTP handling
- Verification cancellation after repeated failures

**Important:** OTP codes are displayed locally for demonstration instead of being delivered through email or SMS.

### 9. Forgot Password

The application includes a demonstration password recovery process.

**Password Reset Process:**

1. Enter a registered email address.
2. Generate a simulated OTP.
3. Verify the entered OTP.
4. Enter a new password.
5. Check password requirements.
6. Confirm the new password.
7. Store the new Argon2id password hash.

**Limitation:** Because OTP codes are displayed locally, this feature does not verify real account ownership.

### 10. File Handling

The application uses local text files to store registered account information.

File handling is used for:

- Saving new accounts
- Reading registered users
- Checking duplicate accounts
- Verifying login information
- Updating password hashes

The console implementation also explores temporary files and safer file replacement during password updates.

### 11. Graphical User Interface

A desktop GUI was developed using **Qt Widgets**.

The application includes:

- **Password Analyzer**
- **Login**
- **Sign Up**
- **Forgot Password**

The interface provides password input fields, buttons, verification dialogs, and password strength results.

The original console application has also been preserved.

---

## 🛠️ Technologies Used

| Technology | Purpose |
|------------|---------|
| **C++17** | Main programming language |
| **Qt Widgets** | Graphical user interface |
| **libsodium** | Argon2id hashing and secure random generation |
| **GCC** | C++ compilation |
| **MSYS2 UCRT64** | Windows development environment |
| **CMake** | Build configuration |
| **Ninja** | Build system |
| **Visual Studio Code** | Code development |
| **Git** | Version control |
| **GitHub** | Source code collaboration |

---

## 📂 Project Structure

```text
Password-Strength-Analyzer/
│
├── main.cpp
├── gui_main.cpp
│
├── password_analyzer.cpp
├── password_analyzer.h
│
├── authentication.cpp
├── authentication.h
│
├── otp.cpp
├── otp.h
│
├── console_ui.cpp
├── console_ui.h
│
├── password_tests.cpp
│
├── CMakeLists.txt
├── README.md
└── .gitignore
```

### File Responsibilities

| File | Responsibility |
|------|----------------|
| `main.cpp` | Console application entry point and menu |
| `gui_main.cpp` | Qt graphical interface and event handling |
| `password_analyzer.cpp/.h` | Password evaluation and scoring |
| `authentication.cpp/.h` | Console authentication and password storage |
| `otp.cpp/.h` | Console OTP generation and verification |
| `console_ui.cpp/.h` | Console password input and confirmation |
| `password_tests.cpp` | Automated password analysis tests |
| `CMakeLists.txt` | Qt application build configuration |

---

## 🚀 How to Build and Run

### Requirements

The project was developed on Windows using **MSYS2 UCRT64**.

Required components:

- GCC with C++17 support
- Qt 6 Widgets
- libsodium
- CMake
- Ninja

### Build the GUI

Open the **MSYS2 UCRT64 terminal** and navigate to the project directory.

Run:

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

### Run the GUI

```bash
./build/PasswordStrengthAnalyzer.exe
```

### Build the Console Application

```bash
g++ -std=c++17 main.cpp password_analyzer.cpp authentication.cpp otp.cpp console_ui.cpp -o console_app.exe -lsodium
```

### Run the Console Application

```bash
./console_app.exe
```

---

## 🧪 Testing

Automated tests were added to verify important password analysis functions.

### Automated Test Coverage

- Lowercase detection
- Uppercase detection
- Digit detection
- Special character detection
- Common password detection
- Repeated character detection
- Sequential pattern detection
- Password scoring

### Compile Automated Tests

```bash
g++ -std=c++17 password_tests.cpp password_analyzer.cpp -o password_tests.exe
```

### Run Tests

```bash
./password_tests.exe
```

### Manual Testing

The application also requires manual testing of:

- User registration
- Login authentication
- Incorrect credentials
- Duplicate accounts
- OTP verification
- OTP expiration
- Password recovery
- Login after password reset

---

## ⚠️ Known Limitations

### 1. Simulated OTP Verification

OTP codes are displayed locally rather than sent through email or SMS.

Therefore, OTP verification does not establish real account ownership.

### 2. Local File Storage

Account information is stored in local text files instead of a database.

This approach is suitable for learning file handling but has limitations in scalability, concurrent access, and data management.

### 3. Basic Email Validation

The application checks common formatting mistakes but does not verify email ownership or delivery.

### 4. Simplified Password Scoring

Password strength is evaluated using predefined rules.

The score is an educational estimate and does not guarantee resistance to password attacks.

### 5. Limited Authentication Protection

The application does not implement all protections required by a production authentication system, including:

- Comprehensive rate limiting
- Secure remote account recovery
- Advanced account monitoring

### 6. Platform Dependency

The project was developed and tested on **Windows using MSYS2 UCRT64**.

Additional configuration and testing may be required for other platforms.

### 7. Password Input Privacy

The Qt GUI masks password input fields.

The console version may display typed passwords depending on the input function used.

---

## 🔮 Future Improvements

- Real email-based OTP verification
- SQLite database integration
- More advanced password strength estimation
- Additional automated authentication tests
- Improved account recovery security
- Better error handling
- Enhanced GUI design
- Cross-platform testing

---

## 📚 What We Learned

This project provided practical experience with:

- Functions and modular programming
- String manipulation
- Conditional statements and loops
- File input and output
- Password hashing
- Input validation
- Authentication workflows
- Qt Widgets
- CMake build configuration
- Automated testing
- Git and GitHub collaboration

One of the most important learning experiences was understanding the difference between **checking password strength** and **securely storing passwords**.

We also learned how a console-based C++ application can be extended into a graphical desktop application.

---

## 👩‍💻 Project Team

This project was developed collaboratively by:

- **Kinza Laiq**
- **Hania Javed**
- **Jawerya Farooque**
- **Areesha Raza**

The main programming and implementation work was carried out by Kinza Laiq, with discussions, feedback, and suggestions from the team.

---

## 📌 Project Status

The main application features have been implemented.

The project is currently undergoing **final testing, documentation review, and team feedback** before public presentation.

---

## 📝 Note

This project was developed as a learning exercise to understand password security and authentication concepts using C++.

**It should not be used as a production authentication system without further security improvements.**