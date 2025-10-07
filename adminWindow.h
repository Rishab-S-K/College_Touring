/**
 * @file adminWindow.h
 * @brief Header file for the Administrator Window interface in the College Touring application
 * 
 * @details This file defines the adminwindow class which provides the administrative
 * interface for managing colleges and souvenirs in the College Touring application.
 * The admin window allows privileged users to add, update, and remove colleges and
 * souvenirs after successful authentication.
 * 
 * The adminWindow serves as an interface between the user interface and the data management
 * classes (CollegeManager, College, and Souvenir). It delegates the actual data operations
 * to the CollegeManager class while providing a graphical interface for administrators.
 * 
 * @see CollegeManager
 * @see College
 * @see Souvenir
 * @see addCol
 * @see addSvn
 * 
 * @author Rishab Senthil Kumar (code), Doug Kaplan (documentation)
 * @date 2025-03-08
 * 
 * @copyright Copyright (c) 2025 Team Grand Tour
 */
#ifndef ADMINWINDOW_H
#define ADMINWINDOW_H

#include <QMainWindow>
#include "ui_adminWindow.h"
#include "login.h"
#include "addSouvenir.h"
#include "addCollege.h"


namespace Ui { class adminwindow; }

/**
 * @class adminwindow
 * @brief Administrator interface window for the College Touring application
 * 
 * @details This class provides an administrative interface with features to:
 * - Add new colleges to the system
 * - Add new souvenirs to colleges
 * - Update and display college distance information
 * - Remove existing colleges from the system
 * 
 * The class requires administrator authentication via the login dialog
 * before accessing any administrative functionality.
 * 
 * The adminwindow class serves as a controller that connects the UI elements with
 * the underlying data management system represented by the CollegeManager class.
 * It doesn't directly modify college or souvenir data but delegates these operations
 * to the appropriate manager classes.
 * 
 * @see CollegeManager - Manages the collection of colleges and operations on them
 * @see College - Represents individual college entities with associated souvenirs
 * @see Souvenir - Represents items that can be purchased at each college
 */
class adminwindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief Constructor for the admin window
     * 
     * @param[in,out] in_colleges Reference to the CollegeManager containing all college data
     * @param[in] parent Optional parent widget
     * 
     * @details The constructor initializes the UI and establishes connections with the
     * login system. It receives a reference to the CollegeManager, which is stored for
     * later use in college management operations. The login dialog is displayed immediately
     * upon construction to verify administrator credentials.
     * 
     * @pre in_colleges must be a valid CollegeManager with initialized data
     * @post Admin login dialog is displayed
     * @post UI is initialized and ready for interaction if login is successful
     * 
     * @see login - Class that handles authentication
     * @see CollegeManager - Database of colleges that will be modified
     * 
     * @code{.cpp}
     * // Example: Creating the admin window
     * CollegeManager collegeData;
     * // Initialize college data...
     * 
     * adminwindow adminInterface(collegeData);
     * if(adminInterface.checkLogin()) {
     *     adminInterface.show();
     * }
     * @endcode
     */
    adminwindow(CollegeManager &in_colleges, QWidget *parent = nullptr);

    /**
     * @brief Destructor for the admin window
     * 
     * @details Frees resources used by the UI components, including the UI element pointer.
     * Any dialogs still open when destruction occurs are handled by Qt's parent-child
     * relationship management.
     * 
     * @post All UI resources are properly released
     */
    ~adminwindow();

    /**
     * @brief Checks if the user successfully logged in
     * 
     * @details Returns the authentication status stored in isLoggedIn, which is set by
     * the loginSuccess slot when authentication is successful. This method allows the
     * main application to verify that the user has admin privileges before showing the
     * administration window.
     * 
     * @return true if login was successful, false otherwise
     * 
     * @pre Login dialog must have been presented to the user
     * @post Returns the login status without modifying it
     * 
     * @see loginSuccess - Sets the isLoggedIn flag when authentication succeeds
     */
    bool checkLogin();

    /**
     * @brief Clears all widgets from the layout
     * 
     * @details Removes and properly deletes all widgets from the main layout
     * to prevent memory leaks when refreshing the UI. This is particularly
     * important when updating the college distance tables, as multiple widgets
     * need to be removed and replaced with updated data.
     * 
     * @pre UI must be initialized
     * @post All widgets are removed from the specified layout
     * 
     * @see on_updateButton_clicked - Uses clearLayout before refreshing the UI
     */
    void clearLayout();

    void clearLayout(QLayout* layout);

private slots:
    /**
     * @brief Slot called when login is successful
     * 
     * @details Sets the isLoggedIn flag to true when the login dialog
     * signals successful authentication. This slot is connected to the
     * correctLogin signal from the login dialog in the constructor.
     * 
     * @pre Login dialog must have emitted the correctLogin signal
     * @post isLoggedIn is set to true
     * 
     * @see login - Class that emits the correctLogin signal
     */
    void loginSuccess();

    /**
     * @brief Handles the "Add Souvenir" button click
     * 
     * @details Creates and displays the add souvenir dialog when the button is clicked.
     * If the dialog is already open, brings it to the foreground. The dialog allows
     * administrators to add new souvenirs to the colleges in the system.
     * 
     * When the souvenir dialog is closed, it automatically cleans up its resources
     * through the Qt::WA_DeleteOnClose attribute and resets the pointer to allow
     * creating a new dialog instance for future additions.
     * 
     * @pre UI must be initialized and user must be logged in
     * @post Add souvenir dialog is displayed
     * 
     * @see addSvn - Dialog class for adding souvenirs
     * @see Souvenir - Class representing souvenirs in the system
     */
    void on_souvenirButton_clicked();

    /**
     * @brief Handles the "Add College" button click
     * 
     * @details Creates and displays the add college dialog when the button is clicked.
     * Populates the table in the dialog with existing colleges and configures it
     * for distance entry. This allows administrators to add new colleges along
     * with their distances to all existing colleges in the system.
     * 
     * The dialog uses a reference to the CollegeManager to directly add the new college
     * data when the user completes the form. The table is dynamically created and populated
     * with the current list of colleges from the CollegeManager.
     * 
     * @pre UI must be initialized and user must be logged in
     * @pre CollegeManager must be properly initialized
     * @post Add college dialog is displayed with a table of existing colleges
     * 
     * @see addCol - Dialog class for adding colleges
     * @see College - Class representing colleges in the system
     * @see CollegeManager - Manages the collection of colleges
     */
    void on_collegeButton_clicked();

    /**
     * @brief Handles the "Update" button click
     * 
     * @details Refreshes the UI to display the current state of all colleges and distances.
     * Creates tables showing distances between all college pairs and populates
     * the removal dropdown with college names.
     * 
     * This function performs the following operations:
     * 1. Clears existing widgets from the layout
     * 2. Retrieves current college names and distance data from the CollegeManager
     * 3. For each college, creates a table showing its distances to all other colleges
     * 4. Populates the combobox with current college names for the removal feature
     * 
     * @pre UI must be initialized and user must be logged in
     * @pre CollegeManager must be properly initialized
     * @post UI is updated with current college and distance information
     * 
     * @see CollegeManager::getNames - Provides the list of college names
     * @see CollegeManager::getDist - Provides the distance matrix
     * @see clearLayout - Used to remove existing widgets before updating
     */
    void on_updateButton_clicked();

    /**
     * @brief Handles the "Remove College" button click
     * 
     * @details Removes the college currently selected in the dropdown menu
     * and refreshes the UI to reflect the change. Delegates the actual removal
     * operation to the CollegeManager class, which handles updating all
     * associated data structures and database entries.
     * 
     * After removal, the UI is refreshed by calling on_updateButton_clicked()
     * to display the updated set of colleges and their distances.
     * 
     * @pre UI must be initialized and user must be logged in
     * @pre A college must be selected in the dropdown
     * @post Selected college is removed from the system
     * @post UI is updated to reflect the change
     * 
     * @see CollegeManager::removeCollege - Performs the actual college removal
     * @see on_updateButton_clicked - Refreshes the UI after removal
     */
    void on_removeButton_clicked();

    void on_editSouvenirButton_clicked();

    void on_addFileColButton_clicked();

    void on_comboBox_currentTextChanged();

    void on_collegeNameCb_currentTextChanged();

    void on_addSouvenirButton_clicked();

    void on_removeSouvenirButton_clicked();

    void on_goBackToMainButton_clicked();


private:
    Ui::adminwindow *ui;     ///< Pointer to the UI elements
    bool isLoggedIn = false;  ///< Checks if the user has already logged in from the login button in the main window
    addSvn *Svn = nullptr;    ///< Pointer to the add souvenir dialog
    addCol *Col = nullptr;    ///< Pointer to the add college dialog
    CollegeManager &colleges; ///< Reference to the college manager containing all college data

};


#endif // ADMINWINDOW_H
