/**
 * @file login.h
 * @brief Header file for the login dialog class
 *
 * @details This file contains the declaration of the login dialog class,
 * which provides authentication functionality for the College Touring application.
 * The dialog allows users to enter username and password credentials, which are
 * then verified against predefined administrator values.
 *
 * @author Rishab Senthil Kumar (code), Doug Kaplan (documentation)
 * @date 2025-02-21
 * 
 * @copyright Copyright (c) 2025 Team Grand Tour
 */
#ifndef LOGIN_H
#define LOGIN_H

#include <QDialog>

namespace Ui {
/**
 * @brief Forward declaration of the UI class for the login dialog
 */
class login;
}


/**
 * @class login
 * @brief Dialog class that handles user authentication
 * 
 * @details Provides a simple authentication interface with username and password fields,
 * validates the credentials against hardcoded administrator values, and emits a signal
 * upon successful authentication. This dialog is typically displayed when accessing
 * administrative features of the application.
 */
class login : public QDialog
{
    Q_OBJECT

public:
    /**
     * @brief Constructor for the login dialog
     * 
     * @param[in] parent Optional parent widget
     * 
     * @pre Qt application must be initialized
     * @post Dialog is created with UI components ready for user input
     * 
     * @code{.cpp}
     * // Example: Creating a login dialog
     * login loginDialog;
     * connect(&loginDialog, &login::correctLogin, this, &MainWindow::onLoginSuccess);
     * loginDialog.exec();
     * @endcode
     */
    explicit login(QWidget *parent = nullptr);

    /**
     * @brief Destructor for the login dialog
     * 
     * @post All resources owned by the dialog are properly released
     */
    ~login();

signals:
    /**
     * @brief Signal emitted when login credentials are correct
     * 
     * @details This signal is emitted when the user enters valid administrator
     * credentials and clicks the login button. It can be connected to slots
     * that need to perform actions upon successful authentication.
     * 
     * @code{.cpp}
     * // Example: Connecting to the correctLogin signal
     * connect(&loginDialog, &login::correctLogin, this, &MainWindow::enableAdminFeatures);
     * @endcode
     */
    void correctLogin();

private slots:
    /**
     * @brief Handles the login button click event
     * 
     * @details Validates the entered username and password against hard-coded
     * administrator credentials ("Admin"/"Admin"). If valid, emits the correctLogin
     * signal and accepts the dialog. If invalid, displays a warning message.
     * 
     * @pre Dialog must be properly initialized with UI elements
     * @post If credentials are valid: correctLogin signal is emitted and dialog is accepted
     * @post If credentials are invalid: Warning message is displayed
     */
    void on_loginButton_clicked();

    /**
     * @brief Handles the exit button click event
     * 
     * @details Rejects the dialog, effectively canceling the login attempt
     * and closing the dialog window.
     * 
     * @pre Dialog must be properly initialized
     * @post Dialog is rejected and closed
     */
    void on_exitButton_clicked();

private:
    Ui::login *ui;    ///< Pointer to the UI elements
};

#endif // LOGIN_H
