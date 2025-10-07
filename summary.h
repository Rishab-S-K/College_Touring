/**
 * @file summary.h
 * @brief Header file defining the Summary class for the College Touring application
 * 
 * @details This file contains the declaration of the Summary class, which
 * provides a summary dialog displaying trip statistics after a college tour
 * has been completed. The class displays information about total distance traveled,
 * souvenirs purchased, and total money spent during the tour.
 * 
 * @author Thong Nguyen (code), Rishab Senthil Kumar (code), Doug Kaplan (documentation)
 * @date 2025-03-05
 * 
 * @copyright Copyright (c) 2025 Team Grand Tour
 */
#ifndef SUMMARY_H
#define SUMMARY_H

#include "qdialog.h"
#include "ui_summary.h"
#include <QTableWidget>
#include <QHeaderView>
#include <string>
#include <vector>
#include "mainWindow.h"

namespace Ui {
class Summary;
}

/**
 * @class Summary
 * @brief Dialog class providing a trip summary for the College Touring application
 * 
 * @details The Summary class displays statistics and information about a completed
 * college tour, including:
 * - Total distance traveled
 * - List of souvenirs purchased at each college
 * - Amount spent at each college
 * - Total souvenirs and money spent
 * 
 * The class offers options to return to the main window or exit the application.
 */
class Summary : public QDialog
{
    Q_OBJECT

public:

    /**
     * @brief Constructor for the Summary dialog
     * 
     * @details Initializes the summary dialog with the college manager to display
     * trip statistics. Sets up UI and connects button signals to their handlers.
     * 
     * @param[in] inManager Reference to the CollegeManager containing trip data
     * @param[in] parent Optional parent widget pointer
     * 
     * @pre CollegeManager must be properly initialized with tour data
     * @post Summary dialog is created and ready to display trip information
     */
    explicit Summary(CollegeManager &inManager,QWidget *parent = nullptr);
    
    /**
     * @brief Destructor for the Summary dialog
     * 
     * @details Cleans up UI resources when the dialog is closed
     * 
     * @pre Summary object must be properly initialized
     * @post All UI resources are freed and memory is released
     */
    ~Summary();

    /**
     * @brief Sets the total travel distance in the summary
     * 
     * @details Updates the total distance text field in the UI with the provided value
     * 
     * @param[in] distance Total distance traveled in miles
     * 
     * @pre UI must be initialized
     * @post Total distance display is updated with formatted text
     * 
     * @code
     * summary.setTotalTravelDistance(325.5);  // Will display "Total Distance: 325.5 miles"
     * @endcode
     */
    void setTotalTravelDistance(double distance);
    
    /**
     * @brief Sets the souvenirs data in the summary
     * 
     * @details Updates the souvenirs text fields with a breakdown of items purchased at each college
     * and the overall total count
     * 
     * @param[in] colleges Vector of college names where souvenirs were purchased
     * @param[in] souvenirsPerCollege Vector of souvenir counts corresponding to each college
     * @param[in] totalSouvenirs Total number of souvenirs purchased across all colleges
     * 
     * @pre UI must be initialized
     * @pre colleges and souvenirsPerCollege vectors must have the same size
     * @post Souvenirs data display is updated with formatted text
     * 
     * @code
     * std::vector<std::string> colleges = {"ASU", "Yale"};
     * std::vector<int> items = {2, 3};
     * summary.setSouvenirsData(colleges, items, 5);
     * @endcode
     */
    void setSouvenirsData(const std::vector<std::string>& colleges, const std::vector<int>& souvenirsPerCollege, int totalSouvenirs);
    
    /**
     * @brief Sets the amount spent data in the summary
     * 
     * @details Updates the spending text fields with a breakdown of money spent at each college
     * and the overall total amount
     * 
     * @param[in] colleges Vector of college names where money was spent
     * @param[in] amountSpentPerCollege Vector of dollar amounts corresponding to each college
     * @param[in] totalAmountSpent Total amount spent across all colleges
     * 
     * @pre UI must be initialized
     * @pre colleges and amountSpentPerCollege vectors must have the same size
     * @post Spending data display is updated with formatted text
     * 
     * @code
     * std::vector<std::string> colleges = {"ASU", "Yale"};
     * std::vector<double> amounts = {25.50, 37.25};
     * summary.setAmountSpentData(colleges, amounts, 62.75);
     * @endcode
     */
    void setAmountSpentData(const std::vector<std::string>& colleges, const std::vector<double>& amountSpentPerCollege, double totalAmountSpent);

private slots:
    /**
     * @brief Handles the go back button click
     * 
     * @details Closes the summary dialog and creates a new MainWindow to return to the main menu
     * 
     * @pre UI must be initialized with connected buttons
     * @post Summary dialog is closed and a new MainWindow is displayed
     * 
     * @note This function is automatically connected to the goBackButton's clicked signal
     */
    void goBackToMain();
    
    /**
     * @brief Handles the exit button click
     * 
     * @details Terminates the entire application when the exit button is clicked
     * 
     * @pre UI must be initialized with connected buttons
     * @post Application is terminated gracefully
     * 
     * @note This function is automatically connected to the exitButton's clicked signal
     * @warning This will close all windows and exit the application immediately
     */
    void exitApplication();

private:
    Ui::Summary *ui;    /// Pointer to the UI elements
    CollegeManager& colleges;  /// Reference to the college manager containing tour data

};

#endif // SUMMARY_H
