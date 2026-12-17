#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QTabWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QProgressBar>
#include <QMessageBox>
#include <QInputDialog>
#include <QFile>
#include <QSaveFile>
#include <QTextStream>
#include <QElapsedTimer>
#include <QDir>

#include <sodium.h>
#include <string>

#include "password_analyzer.h"

using namespace std;

// USER DATA FILE.
// RUN THE APPLICATION FROM THE PROJECT FOLDER.
const QString USER_FILE = "users_test.txt";

// READ A USER'S STORED PASSWORD HASH.
QString findUserHash(const QString& email)
{
    QFile file(USER_FILE);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return "";

    QTextStream in(&file);

    while (!in.atEnd())
    {
        QString line = in.readLine();

        int separator = line.indexOf(' ');

        if (separator < 0)
            continue;

        QString savedEmail = line.left(separator);
        QString savedHash = line.mid(separator + 1);

        if (savedEmail == email)
            return savedHash;
    }

    return "";
}

// GENERATE PASSWORD HASH.
QString createPasswordHash(const QString& password)
{
    QByteArray bytes = password.toUtf8();

    char hash[crypto_pwhash_STRBYTES];

    if (crypto_pwhash_str(
            hash,
            bytes.constData(),
            bytes.size(),
            crypto_pwhash_OPSLIMIT_INTERACTIVE,
            crypto_pwhash_MEMLIMIT_INTERACTIVE) != 0)
    {
        return "";
    }

    return QString::fromUtf8(hash);
}

// VERIFY PASSWORD.
bool verifyPassword(
    const QString& password,
    const QString& savedHash)
{
    QByteArray passwordBytes = password.toUtf8();
    QByteArray hashBytes = savedHash.toUtf8();

    return crypto_pwhash_str_verify(
        hashBytes.constData(),
        passwordBytes.constData(),
        passwordBytes.size()
    ) == 0;
}

// SIMULATED OTP VERIFICATION.
bool verifyGUIOTP(QWidget* parent)
{
    int otp = 100000 + randombytes_uniform(900000);

    QMessageBox::information(
        parent,
        "Demo OTP",
        QString("Your verification code is: %1\n"
                "Expires in 5 minutes.\n"
                "Maximum 3 attempts.")
            .arg(otp)
    );

    QElapsedTimer timer;
    timer.start();

    for (int attempt = 0; attempt < 3; attempt++)
    {
        if (timer.elapsed() >= 300000)
        {
            QMessageBox::warning(
                parent, "OTP Expired",
                "Your OTP has expired."
            );
            return false;
        }

        bool ok = false;

        QString entered = QInputDialog::getText(
            parent,
            "OTP Verification",
            "Enter your 6-digit OTP:",
            QLineEdit::Normal,
            "",
            &ok
        );

        if (!ok)
            return false;

        if (timer.elapsed() >= 300000)
        {
            QMessageBox::warning(
                parent, "OTP Expired",
                "Your OTP has expired."
            );
            return false;
        }

        if (entered == QString::number(otp))
            return true;

        QMessageBox::warning(
            parent,
            "Incorrect OTP",
            QString("Attempts remaining: %1")
                .arg(2 - attempt)
        );
    }

    return false;
}

// REGISTER NEW USER.
bool registerGUIUser(
    const QString& email,
    const QString& password)
{
    QString hash = createPasswordHash(password);

    if (hash.isEmpty())
        return false;

    QFile file(USER_FILE);

    if (!file.open(
            QIODevice::WriteOnly |
            QIODevice::Append |
            QIODevice::Text))
        return false;

    QByteArray record =
        (email + " " + hash + "\n").toUtf8();

    bool success =
        file.write(record) == record.size();

    file.close();

    return success;
}

// UPDATE PASSWORD SAFELY.
bool updateUserPassword(
    const QString& email,
    const QString& newPassword)
{
    QString newHash = createPasswordHash(newPassword);

    if (newHash.isEmpty())
        return false;

    QFile input(USER_FILE);

    if (!input.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QByteArray original = input.readAll();
    input.close();

    QList<QByteArray> lines = original.split('\n');
    QByteArray updated;
    bool found = false;

    for (const QByteArray& line : lines)
    {
        if (line.isEmpty())
            continue;

        int separator = line.indexOf(' ');

        if (separator < 0)
            return false;

        QString savedEmail =
            QString::fromUtf8(line.left(separator));

        if (savedEmail == email)
        {
            updated +=
                (email + " " + newHash + "\n").toUtf8();

            found = true;
        }
        else
        {
            updated += line + '\n';
        }
    }

    if (!found)
        return false;

    QSaveFile output(USER_FILE);

    if (!output.open(QIODevice::WriteOnly))
        return false;

    if (output.write(updated) != updated.size())
    {
        output.cancelWriting();
        return false;
    }

    return output.commit();
}

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    if (sodium_init() < 0)
        return 1;

    QWidget window;

    window.setWindowTitle(
        "Password Strength Analyzer & OTP Verifier"
    );

    window.resize(650, 500);

    QVBoxLayout* layout = new QVBoxLayout(&window);

    QTabWidget* tabs = new QTabWidget();

    layout->addWidget(tabs);

    // PASSWORD ANALYZER TAB.
    QWidget* analyzerPage = new QWidget();
    QVBoxLayout* analyzerLayout =
        new QVBoxLayout(analyzerPage);

    QLineEdit* passwordInput = new QLineEdit();
    passwordInput->setPlaceholderText("Enter password");
    passwordInput->setEchoMode(QLineEdit::Password);

    QPushButton* analyzeButton =
        new QPushButton("Analyze Password");

    QProgressBar* strengthBar = new QProgressBar();
    strengthBar->setRange(0, 5);

    QLabel* resultLabel = new QLabel("Enter a password.");

    analyzerLayout->addWidget(passwordInput);
    analyzerLayout->addWidget(analyzeButton);
    analyzerLayout->addWidget(strengthBar);
    analyzerLayout->addWidget(resultLabel);

    tabs->addTab(analyzerPage, "Analyzer");

    QObject::connect(
        analyzeButton,
        &QPushButton::clicked,
        [&]()
        {
            string password =
                passwordInput->text().toStdString();

            int score = passwordScore(password);

            strengthBar->setValue(score);

            resultLabel->setText(
                QString("Score: %1/5\nStrength: %2")
                    .arg(score)
                    .arg(QString::fromStdString(
                        passwordStrength(score)))
            );
        }
    );

    // LOGIN TAB.
    QWidget* loginPage = new QWidget();
    QFormLayout* loginLayout =
        new QFormLayout(loginPage);

    QLineEdit* loginEmail = new QLineEdit();
    QLineEdit* loginPassword = new QLineEdit();

    loginPassword->setEchoMode(QLineEdit::Password);

    QPushButton* loginButton =
        new QPushButton("Login");

    loginLayout->addRow("Email:", loginEmail);
    loginLayout->addRow("Password:", loginPassword);
    loginLayout->addRow(loginButton);

    tabs->addTab(loginPage, "Login");

    QObject::connect(
        loginButton,
        &QPushButton::clicked,
        [&]()
        {
            QString hash =
                findUserHash(loginEmail->text());

            if (!hash.isEmpty() &&
                verifyPassword(loginPassword->text(), hash))
            {
                QMessageBox::information(
                    &window, "Success",
                    "Login successful!"
                );
            }
            else
            {
                QMessageBox::warning(
                    &window, "Login Failed",
                    "Incorrect email or password."
                );
            }
        }
    );

    // SIGNUP TAB.
    QWidget* signupPage = new QWidget();
    QFormLayout* signupLayout =
        new QFormLayout(signupPage);

    QLineEdit* signupEmail = new QLineEdit();
    QLineEdit* signupPassword = new QLineEdit();
    QLineEdit* confirmInput = new QLineEdit();

    signupPassword->setEchoMode(QLineEdit::Password);
    confirmInput->setEchoMode(QLineEdit::Password);

    QPushButton* signupButton =
        new QPushButton("Create Account");

    signupLayout->addRow("Email:", signupEmail);
    signupLayout->addRow("Password:", signupPassword);
    signupLayout->addRow("Confirm Password:", confirmInput);
    signupLayout->addRow(signupButton);

    tabs->addTab(signupPage, "Sign Up");

    QObject::connect(
        signupButton,
        &QPushButton::clicked,
        [&]()
        {
            QString email = signupEmail->text().trimmed();
            QString password = signupPassword->text();

            int at = email.indexOf('@');
            int dot = email.indexOf('.', at + 1);

            if (email.contains(' ') ||
                at <= 0 ||
                email.indexOf('@', at + 1) != -1 ||
                dot <= at + 1 ||
                dot == email.size() - 1)
            {
                QMessageBox::warning(
                    &window, "Invalid Email",
                    "Please enter a valid email address."
                );
                return;
            }

            if (!allConditionsMet(password.toStdString()))
            {
                QMessageBox::warning(
                    &window, "Weak Password",
                    "All five password conditions are required."
                );
                return;
            }

            if (password != confirmInput->text())
            {
                QMessageBox::warning(
                    &window, "Password Mismatch",
                    "Passwords do not match."
                );
                return;
            }

            if (!findUserHash(email).isEmpty())
            {
                QMessageBox::warning(
                    &window, "Account Exists",
                    "This email is already registered."
                );
                return;
            }

            if (!verifyGUIOTP(&window))
                return;

            if (registerGUIUser(email, password))
            {
                QMessageBox::information(
                    &window, "Success",
                    "Account created successfully!"
                );
            }
            else
            {
                QMessageBox::warning(
                    &window, "Error",
                    "Unable to save account."
                );
            }
        }
    );

    // FORGOT PASSWORD TAB.
    QWidget* forgotPage = new QWidget();
    QFormLayout* forgotLayout =
        new QFormLayout(forgotPage);

    QLineEdit* forgotEmail = new QLineEdit();

    QPushButton* resetButton =
        new QPushButton("Reset Password");

    forgotLayout->addRow("Registered Email:", forgotEmail);
    forgotLayout->addRow(resetButton);

    tabs->addTab(forgotPage, "Forgot Password");

    QObject::connect(
        resetButton,
        &QPushButton::clicked,
        [&]()
        {
            QString email = forgotEmail->text().trimmed();

            if (findUserHash(email).isEmpty())
            {
                QMessageBox::warning(
                    &window, "Not Found",
                    "Account not found."
                );
                return;
            }

            if (!verifyGUIOTP(&window))
                return;

            bool ok = false;

            QString newPassword = QInputDialog::getText(
                &window,
                "New Password",
                "Enter your new password:",
                QLineEdit::Password,
                "",
                &ok
            );

            if (!ok)
                return;

            if (!allConditionsMet(newPassword.toStdString()))
            {
                QMessageBox::warning(
                    &window, "Weak Password",
                    "All five password conditions are required."
                );
                return;
            }

            QString confirmation = QInputDialog::getText(
                &window,
                "Confirm Password",
                "Re-enter your new password:",
                QLineEdit::Password,
                "",
                &ok
            );

            if (!ok || newPassword != confirmation)
            {
                QMessageBox::warning(
                    &window, "Error",
                    "Passwords do not match."
                );
                return;
            }

            if (updateUserPassword(email, newPassword))
            {
                QMessageBox::information(
                    &window, "Success",
                    "Password reset successfully!"
                );
            }
            else
            {
                QMessageBox::warning(
                    &window, "Error",
                    "Unable to update password."
                );
            }
        }
    );

    window.show();

    return app.exec();
}