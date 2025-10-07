/**
 * @file summary.cpp
 * @brief Implementation file for the Summary class
 * 
 * @details Contains the implementation of the Summary class methods that display
 * trip statistics after a college tour has been completed, including travel distance,
 * souvenirs purchased, and money spent.
 * 
 * @author Thong Nguyen (code), Rishab Senthil Kumar (code), Doug Kaplan (documentation)
 * @date 2025-03-05
 * 
 * @copyright Copyright (c) 2025 Team Grand Tour
 */
#include "summary.h"
#include <QMessageBox>
#include "mainWindow.h"

/**
 * @brief Constructor for the Summary dialog
 * 
 * @details Initializes the summary dialog with the college manager to display trip statistics.
 * Sets up the UI elements from summary.ui file and connects button signals to appropriate slots.
 * 
 * @param[in] inManager Reference to the CollegeManager containing tour data
 * @param[in] parent Optional parent widget pointer, defaults to nullptr
 * 
 * @pre CollegeManager must be properly initialized with tour data
 * @post Summary dialog is created with UI elements ready and signal-slot connections established
 */
Summary::Summary(CollegeManager &inManager, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Summary)  // Create UI instance
    , colleges(inManager)
{
    ui->setupUi(this);  // Load the UI from summary.ui

    // Connect buttons to their respective functions
    connect(ui->goBackButton, &QPushButton::clicked, this, &Summary::goBackToMain);
    connect(ui->exitButton, &QPushButton::clicked, this, &Summary::exitApplication);
}

/**
 * @brief Destructor for the Summary dialog
 * 
 * @details Cleans up UI resources when the dialog is closed by deleting the UI pointer
 * 
 * @pre Summary object must be properly initialized with a valid UI pointer
 * @post UI resources are freed and memory is released
 */
Summary::~Summary()
{
    delete ui;  // Cleanup UI pointer
}

/**
 * @brief Sets the total travel distance in the summary
 * 
 * @details Updates the total distance text field in the UI with the provided value,
 * displaying it with miles unit
 * 
 * @param[in] distance Total distance traveled in miles
 * 
 * @pre UI must be initialized with totalDistanceText widget available
 * @post Total distance display is updated with formatted text showing distance and units
 * 
 * @code
 * summary.setTotalTravelDistance(325.5);  // Will display "Total Distance: 325.5 miles"
 * @endcode
 */
// Function to update the travel distance
void Summary::setTotalTravelDistance(double distance)
{
    ui->totalDistanceText->setPlainText(QString("Total Distance: %1 miles").arg(distance));
}

/**
 * @brief Sets the souvenirs data in the summary
 * 
 * @details Updates the souvenirs text fields with a breakdown of items purchased at each college
 * and displays the overall total count. Formats each line as "College: X items" in the list.
 * 
 * @param[in] colleges Vector of college names where souvenirs were purchased
 * @param[in] souvenirsPerCollege Vector of souvenir counts corresponding to each college
 * @param[in] totalSouvenirs Total number of souvenirs purchased across all colleges
 * 
 * @pre UI must be initialized with souvenirsText and totalSouvenirsText widgets available
 * @pre colleges and souvenirsPerCollege vectors must have the same size
 * @post Souvenirs data display is updated with formatted text showing items per college and total
 * 
 * @code
 * std::vector<std::string> colleges = {"ASU", "Yale"};
 * std::vector<int> items = {2, 3};
 * summary.setSouvenirsData(colleges, items, 5);
 * @endcode
 */
// Function to update the souvenirs data
void Summary::setSouvenirsData(const std::vector<std::string>& colleges, const std::vector<int>& souvenirsPerCollege, int totalSouvenirs)
{
    QString souvenirsText;
    for (size_t i = 0; i < colleges.size(); ++i)
    {
        souvenirsText += QString::fromStdString(colleges[i]) + ": " + QString::number(souvenirsPerCollege[i]) + " items\n";
    }

    //Display in ui
    ui->souvenirsText->setPlainText(souvenirsText);
    ui->totalSouvenirsText->setPlainText(QString("Total Souvenirs Bought: %1").arg(totalSouvenirs));
}

/**
 * @brief Sets the amount spent data in the summary
 * 
 * @details Updates the spending text fields with a breakdown of money spent at each college
 * and displays the overall total amount. Formats each line as "College: $X.XX" in the list.
 * 
 * @param[in] colleges Vector of college names where money was spent
 * @param[in] amountSpentPerCollege Vector of dollar amounts corresponding to each college
 * @param[in] totalAmountSpent Total amount spent across all colleges
 * 
 * @pre UI must be initialized with amountSpentText and totalAmountText widgets available
 * @pre colleges and amountSpentPerCollege vectors must have the same size
 * @post Spending data display is updated with formatted text showing amounts per college and total
 * 
 * @code
 * std::vector<std::string> colleges = {"ASU", "Yale"};
 * std::vector<double> amounts = {25.50, 37.25};
 * summary.setAmountSpentData(colleges, amounts, 62.75);
 * @endcode
 */
// Function to update the amount spent data
void Summary::setAmountSpentData(const std::vector<std::string>& colleges, const std::vector<double>& amountSpentPerCollege, double totalAmountSpent)
{
    QString amountSpentText;
    for (size_t i = 0; i < colleges.size(); ++i)
    {
        amountSpentText += QString::fromStdString(colleges[i]) + ": $" + QString::number(amountSpentPerCollege[i], 'f', 2) + "\n";
    }

    //Display in ui
    ui->amountSpentText->setPlainText(amountSpentText);
    ui->totalAmountText->setPlainText(QString("Total Amount Spent: $%1").arg(totalAmountSpent, 0, 'f', 2));
}

/**
 * @brief Handles the go back button click
 * 
 * @details Closes the summary dialog and creates a new MainWindow to return to the main menu.
 * Displays a notification message before transitioning.
 * 
 * @pre UI must be initialized with connected buttons
 * @pre colleges must reference a valid CollegeManager instance
 * @post Summary dialog is closed and a new MainWindow is displayed
 * @post Memory for the new MainWindow is allocated (caller is responsible for cleanup)
 * 
 * @note This function is automatically connected to the goBackButton's clicked signal
 * @warning Creates a new MainWindow on the heap which must be managed properly to avoid memory leaks
 */
void Summary::goBackToMain()
{

    QMessageBox::information(this, "Navigation", "Going back to the main menu...");
    this->close();  // Close the summary screen

    // Create and show the main window
    MainWindow *mainWindow = new MainWindow(colleges);
    mainWindow->show();

}

/**
 * @brief Handles the exit button click
 * 
 * @details Terminates the entire application when the exit button is clicked
 * by calling QApplication::quit()
 * 
 * @pre UI must be initialized with connected buttons
 * @post Application is terminated gracefully
 * 
 * @note This function is automatically connected to the exitButton's clicked signal
 * @warning This will close all windows and exit the application immediately
 */
void Summary::exitApplication()
{
    QApplication::quit();  // Exit the application
}
