/**
 * @file login.cpp
 * @brief Implementation of the login dialog class
 *
 * @details This file contains the implementation of the login dialog class,
 * which provides authentication functionality for the College Touring application.
 * It handles the verification of username and password credentials against
 * predefined administrator values.
 *
 * @author Rishab Senthil Kumar (code), Doug Kaplan (documentation)
 * @date 2025-02-21
 * 
 * @copyright Copyright (c) 2025 Team Grand Tour
 */
#include "login.h"
#include "ui_login.h"
#include <QMessageBox>

/**
 * @brief Constructor for the login dialog
 * 
 * @details Initializes the dialog UI with username and password fields
 * and login/exit buttons.
 * 
 * @param[in] parent Optional parent widget
 * 
 * @pre Qt application must be initialized
 * @post Dialog is created with UI components ready for user input
 */
login::login(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::login)
{
    ui->setupUi(this);
}

/**
 * @brief Destructor for the login dialog
 * 
 * @details Properly releases UI resources to prevent memory leaks
 * 
 * @post All UI resources are released
 */
login::~login()
{
    delete ui;
}

/**
 * @brief Handles the login button click event
 * 
 * @details Retrieves the entered username and password from the UI fields,
 * compares them with hardcoded administrator credentials ("Admin"/"Admin"),
 * and takes appropriate action:
 * - If credentials match: Emits correctLogin signal, shows success message, accepts dialog
 * - If credentials don't match: Shows warning message
 * 
 * @pre Dialog must be properly initialized with UI elements
 * @post If credentials are valid: correctLogin signal is emitted and dialog is accepted
 * @post If credentials are invalid: Warning message is displayed
 * 
 * @code{.cpp}
 * // This function executes when the user clicks the "Login" button
 * // It checks if username="Admin" and password="Admin"
 * @endcode
 */
void login::on_loginButton_clicked()
{
    auto username = ui->usernameLineEdit->text();
    auto password = ui->passwordLineEdit->text();

    if (username == "Admin" && password == "Admin")
    {
        emit correctLogin();
        QMessageBox::information(this, "Login", "Correct");
        accept();
    }
    else
    {
        QMessageBox::warning(this, "Login", "Incorrect");
    }
}

/**
 * @brief Handles the exit button click event
 * 
 * @details Rejects the dialog when the exit button is clicked, which
 * closes the dialog window without emitting the correctLogin signal.
 * This allows users to cancel the authentication process.
 * 
 * @pre Dialog must be properly initialized
 * @post Dialog is rejected and closed
 * 
 * @code{.cpp}
 * // This function executes when the user clicks the "Exit" button
 * // It cancels the login attempt and closes the dialog
 * @endcode
 */
void login::on_exitButton_clicked()
{
    reject();
}

