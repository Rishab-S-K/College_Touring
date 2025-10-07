/**
 * @file mainwindow.h
 * @brief Header file defining the MainWindow class for the College Touring application
 * 
 * @details This file contains the declaration of the MainWindow class, which
 * provides the main graphical user interface for the College Touring application.
 * The class manages the display of college information, trip planning interfaces,
 * and handles user interactions through the UI components.
 * 
 * @author Rishab Senthil Kumar (code), Doug Kaplan (documentation)
 * @date 2025-02-07
 * 
 * @copyright Copyright (c) 2025 Team Grand Tour
 */
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "collegeManager.h"
#include <QVBoxLayout>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

/**
 * @class MainWindow
 * @brief Main GUI window class for the College Touring application
 * 
 * @details The MainWindow class provides the primary graphical interface for users
 * to interact with the College Touring application. It allows users to:
 * - View college information and their distances
 * - Select colleges for tour planning
 * - Find optimal routes between colleges
 * - View available souvenirs at each college
 * - Use preset college selections for common destinations
 * 
 * The class works closely with the CollegeManager to retrieve and manipulate
 * college data while presenting it in a user-friendly interface.
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief Constructor for the MainWindow
     * 
     * @details Initializes the UI components and populates dropdown menus with college names
     * 
     * @param inCollege Reference to the CollegeManager containing college data
     * @param parent Optional parent widget
     * 
     * @pre CollegeManager must be initialized with valid data
     * @post UI is set up and populated with college information
     * @post initialized flag is set to true when setup is complete
     * @note Connects the admin login button to the appropriate slot for handling admin access
     * @see CollegeManager - Class that manages college data and operations
     * @see Ui::MainWindow - UI class generated from the Qt Designer
     * @see adminWindow - Class for the administrative interface
     * @see progress - Class for displaying progress during operations
     */
    MainWindow(CollegeManager& inCollege, QWidget *parent = nullptr);
    
    /**
     * @brief Destructor for the MainWindow
     * 
     * @details Cleans up UI resources and allocated memory
     * 
     * @pre MainWindow object must be properly initialized
     * @post All UI resources are freed and memory is released
     */
    ~MainWindow();
    
    /**
     * @brief Clears all items from a layout
     * 
     * @details Removes and deletes all widgets and layout items from the given layout
     * to avoid memory leaks and prepare for repopulation
     * 
     * @param layout Pointer to the layout to be cleared
     * 
     * @pre layout must be a valid, non-null QLayout pointer
     * @post All widgets and sub-layouts are removed and deleted from layout
     */
    void clearLayout(QLayout* layout);
    
    /**
     * @brief Populates the table with all colleges
     * 
     * @details Fills the table with information from all colleges in the system
     * 
     * @pre UI must be initialized
     * @pre colleges data must be loaded
     * @post Table is filled with all college data
     */
    void populateTable();
    
    /**
     * @brief Populates the table with a specific set of colleges
     * 
     * @details Fills the table with information from the provided colleges
     * 
     * @param collegeInputs Vector of College objects to display in the table
     * 
     * @pre UI must be initialized
     * @pre collegeInputs must contain valid College objects
     * @post Table is filled with data from collegeInputs
     */
    void populateTable(vector<College> collegeInputs);
    
    /**
     * @brief Populates buttons for college selection
     * 
     * @details Creates clickable buttons in a layout for each college in the provided list
     * 
     * @param collegeNames Vector of college names to create buttons for
     * @param collegeList Vector of College objects corresponding to the names
     * @param area Layout where buttons will be placed
     * 
     * @pre collegeNames and collegeList must contain corresponding data
     * @pre area must be a valid, non-null QVBoxLayout pointer
     * @post area is populated with clickable buttons for each college
     * @post Button signal-slot connections are established
     */
    void populateButtons(vector<string> collegeNames, vector<College> collegeList, QVBoxLayout* area);
    
    /**
     * @brief Displays souvenirs for a specific college
     * 
     * @details Populates the specified layout with the souvenirs available at the given college
     * 
     * @param currCollege College whose souvenirs will be displayed
     * @param area Layout where souvenir information will be placed
     * 
     * @pre currCollege must be a valid College object
     * @pre area must be a valid, non-null QVBoxLayout pointer
     * @post area is populated with souvenir information widgets
     */
    void findSouvenirs(College currCollege, QVBoxLayout* area);
    
    /**
     * @brief Finds the index of a college by name
     * 
     * @details Searches for a college by name in the colleges list and returns its index
     * 
     * @param initCollege Name of the college to find
     * @return Index of the college in the list, or -1 if not found
     * 
     * @pre colleges data must be loaded
     * @pre initCollege must be a non-empty string
     * @post Returns valid index if college is found, -1 otherwise
     * @post colleges data remains unchanged
     */
    int findCollegeIndex(string initCollege);
    
    /**
     * @brief Converts a list of college names to College objects
     * 
     * @details Maps each college name to its corresponding College object
     * 
     * @param collegeStrings Vector of college names
     * @return Vector of corresponding College objects
     * 
     * @pre colleges data must be loaded
     * @pre collegeStrings must contain valid college names
     * @post Returns vector of College objects corresponding to input strings
     * @post Original data remains unchanged
     */
    vector<College> strToCol(vector<string> collegeStrings);
    
    /**
     * @brief Converts a list of College objects to college names
     * 
     * @details Extracts the name of each College object into a string vector
     * 
     * @param collegeList Vector of College objects
     * @return Vector of corresponding college names
     * 
     * @pre collegeList must contain valid College objects
     * @post Returns vector of strings with college names
     * @post Original data remains unchanged
     */
    vector<string> colToStr(vector<College> collegeList);


private slots:
    /**
     * @brief Handles changes in the first college combobox
     * 
     * @details Updates the UI when the user selects a different initial college in tab 1
     */
    void on_initCollegeCb1_currentTextChanged();
    
    /**
     * @brief Handles changes in the second college combobox
     * 
     * @details Updates the UI when the user selects a different initial college in tab 2
     */
    void on_initCollegeCb2_currentTextChanged();
    
    /**
     * @brief Handles changes in the third college combobox
     * 
     * @details Updates the UI when the user selects a different initial college in tab 3
     */
    void on_initCollegeCb3_currentTextChanged();

    /**
     * @brief Handles changes in the first spinbox value
     * 
     * @details Updates the UI based on the new spinbox value in tab 1
     */
    void on_spinBox_valueChanged();
    
    /**
     * @brief Handles changes in the second spinbox value
     * 
     * @details Updates the UI based on the new spinbox value in tab 2
     */
    void on_spinBox2_valueChanged();
    
    /**
     * @brief Saves the custom trip configuration
     * 
     * @details Processes and saves the user's custom college selection
     */
    void on_saveCustomButton_clicked();

    /**
     * @brief Calculates and displays the optimal route for tab 1
     * 
     * @details Finds the shortest path through selected colleges in tab 1
     */
    void on_routeButton1_clicked();
    
    /**
     * @brief Calculates and displays the optimal route for tab 2
     * 
     * @details Finds the shortest path through selected colleges in tab 2
     */
    void on_routeButton2_clicked();
    
    /**
     * @brief Calculates and displays the optimal route for tab 3
     * 
     * @details Finds the shortest path through selected colleges in tab 3
     */
    void on_routeButton3_clicked();
    
    /**
     * @brief Handles a college button click
     * 
     * @details Displays information about the selected college when its button is clicked
     */
    void collegeClicked();

    /**
     * @brief Loads the UCI preset college selection
     * 
     * @details Pre-selects University of California, Irvine and related colleges
     */
    void on_uciPresetButton_clicked();
    
    /**
     * @brief Loads the ASU preset college selection
     * 
     * @details Pre-selects Arizona State University and related colleges
     */
    void on_asuPresetButton_clicked();
    
    /**
     * @brief Loads the Saddleback preset college selection
     * 
     * @details Pre-selects Saddleback College and related colleges
     */
    void on_saddlebackPresetButton_clicked();

    /**
     * @brief Handles admin login button click
     * 
     * @details Closes the current window and opens the admin window for college management:
     * 1. Closes the main window
     * 2. Creates a new adminWindow instance with the current collegeManager
     * 3. Shows the admin window to allow administrative functions
     * 
     * @pre UI must be initialized with connected buttons
     * @pre colleges must reference a valid CollegeManager instance
     * @post MainWindow is closed
     * @post New adminWindow is created and displayed
     * @post Memory for the new adminWindow is allocated (caller is responsible for cleanup)
     * 
     * @note This function is automatically connected to the logInAdmin button's clicked signal
     * @warning Creates a new adminWindow on the heap which must be managed properly to avoid memory leaks
     * 
     * @code
     * // Example of how this function works internally:
     * this->close();
     * adminwindow *adminWind = new adminwindow(colleges);
     * adminWind->show();
     * @endcode
     */
    void on_adminLogInButton_clicked();


private:
    /**
     * @brief Pointer to the UI components
     * 
     * @details Manages all graphical elements defined in the UI file
     */
    Ui::MainWindow *ui;
    
    /**
     * @brief Reference to the college data manager
     * 
     * @details Provides access to all college data and operations
     */
    CollegeManager &colleges;

    /**
     * @brief Initialization flag
     * 
     * @details Used to prevent certain actions before UI is fully initialized
     */
    bool initialized = false;

};
#endif // MAINWINDOW_H
