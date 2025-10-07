/**
 * @file progress.h
 * @brief Header file defining the Progress class for the College Touring application
 * 
 * @details This file contains the declaration of the Progress class, which
 * provides a progress dialog that allows users to track their journey through
 * a college tour, purchase souvenirs at each stop, and view trip statistics.
 * The class manages the travel sequence and prepares data for the final summary.
 * 
 * @author Kelly Dempster (code), Doug Kaplan (documentation)
 * @date 2025-03-05
 * 
 * @copyright Copyright (c) 2025 Team Grand Tour
 */
#ifndef PROGRESS_H
#define PROGRESS_H

#include <QMainWindow>
#include "collegeManager.h"
#include "summary.h"

namespace Ui {
class Progress;
}

/**
 * @class Progress
 * @brief Main window class providing trip progress tracking for college tours
 * 
 * @details The Progress class displays the ongoing journey through colleges,
 * allowing users to:
 * - Track their position in the planned college tour
 * - Purchase souvenirs at each college visited
 * - View running statistics about distance traveled and expenses
 * - Complete the tour and transition to a final summary
 * 
 * The class maintains trip state including college sequence, souvenirs purchased,
 * and cumulative statistics needed for the Summary screen.
 */
class Progress : public QMainWindow
{
    Q_OBJECT

public:
    // constructor for testing
    //explicit Progress(CollegeManager &inManager, QWidget *parent = nullptr);

    /**
     * @brief Constructor for the Progress window
     * 
     * @details Initializes the progress window with the college manager and list of colleges
     * to visit. Sets up UI elements and prepares for the college tour journey.
     * 
     * @param[in] inManager Reference to the CollegeManager containing college data
     * @param[in] inList Vector of College objects representing the tour itinerary
     * @param[in] parent Optional parent widget pointer, defaults to nullptr
     * 
     * @pre CollegeManager must be properly initialized with college and distance data
     * @pre inList must contain at least one valid College object
     * @post Progress window is created with UI elements ready for the tour
     */
    explicit Progress(CollegeManager &inManager, vector<College> inList, QWidget *parent = nullptr);
    
    /**
     * @brief Destructor for the Progress window
     * 
     * @details Cleans up UI resources when the window is closed
     * 
     * @pre Progress object must be properly initialized
     * @post All UI resources are freed and memory is released
     */
    ~Progress();

    /**
     * @brief Gets the number of souvenirs purchased at each college
     * 
     * @details Retrieves the vector containing souvenir purchase counts for each visited college
     * 
     * @return Vector of integers representing souvenir counts per college
     * 
     * @pre Tour must have started and num vector must be properly maintained
     * @post The object state remains unchanged
     * 
     * @code
     * Progress progress(collegeManager, tripColleges);
     * // After tour completion:
     * vector<int> souvenirCounts = progress.getNumSouvenirPerCollege();
     * // souvenirCounts might contain {2, 0, 3, 1} for 4 colleges
     * @endcode
     */
    vector<int> getNumSouvenirPerCollege();
    
    /**
     * @brief Gets the total amount spent at each college
     * 
     * @details Retrieves the vector containing expenditure amounts for each visited college
     * 
     * @return Vector of doubles representing money spent per college in dollars
     * 
     * @pre Tour must have started and totalSpentPerCollege vector must be properly maintained
     * @post The object state remains unchanged
     * 
     * @code
     * Progress progress(collegeManager, tripColleges);
     * // After tour completion:
     * vector<double> expenses = progress.getTotalSpentPerCollege();
     * // expenses might contain {24.95, 0.00, 37.50, 12.99} for 4 colleges
     * @endcode
     */
    vector<double> getTotalSpentPerCollege();
    
    /**
     * @brief Gets the names of visited colleges
     * 
     * @details Retrieves the vector containing names of all colleges in the tour
     * 
     * @return Vector of strings representing college names in visit order
     * 
     * @pre Tour must have started and collegeNames vector must be properly maintained
     * @post The object state remains unchanged
     * 
     * @code
     * Progress progress(collegeManager, tripColleges);
     * // After tour setup:
     * vector<string> names = progress.getCollegeNames();
     * // names might contain {"ASU", "UCLA", "MIT", "Stanford"}
     * @endcode
     */
    vector<string> getCollegeNames();
    
    /**
     * @brief Gets the total number of souvenirs purchased in the tour
     * 
     * @details Retrieves the cumulative count of all souvenirs purchased across all colleges
     * 
     * @return Integer representing total souvenir count
     * 
     * @pre Tour must have started and totalSouveniersBought must be properly maintained
     * @post The object state remains unchanged
     * 
     * @code
     * Progress progress(collegeManager, tripColleges);
     * // After tour completion:
     * int totalItems = progress.getTotalSouvenirsBought();
     * // totalItems might be 6 if 6 souvenirs were purchased
     * @endcode
     */
    int getTotalSouvenirsBought();
    
    /**
     * @brief Gets the total amount spent on the tour
     * 
     * @details Retrieves the cumulative total of all money spent on souvenirs
     * 
     * @return Double representing total expenditure in dollars
     * 
     * @pre Tour must have started and totalSpent must be properly maintained
     * @post The object state remains unchanged
     * 
     * @code
     * Progress progress(collegeManager, tripColleges);
     * // After tour completion:
     * double totalCost = progress.getTotalSpent();
     * // totalCost might be 75.44 if $75.44 was spent
     * @endcode
     */
    double getTotalSpent();
    
    /**
     * @brief Gets the total travel distance for the tour
     * 
     * @details Retrieves the cumulative distance traveled between all colleges
     * 
     * @return Double representing total distance in miles
     * 
     * @pre Tour must have started and totalTravelDistance must be properly maintained
     * @post The object state remains unchanged
     * 
     * @code
     * Progress progress(collegeManager, tripColleges);
     * // After tour completion:
     * double distance = progress.getTotalTravelDistance();
     * // distance might be 1287.5 miles
     * @endcode
     */
    double gettotalTravelDistance();


private slots:
    /**
     * @brief Handles the next college button click
     * 
     * @details Advances to the next college in the tour sequence, updates
     * distance calculations, and refreshes the UI display
     * 
     * @pre UI must be initialized with connected buttons
     * @pre tripIndex must be less than tripList.size() - 1
     * @post Tour advances to next college and UI is updated
     * @post tripIndex is incremented
     * @post totalTravelDistance is updated
     */
    void on_toolButton_2_clicked();

    /**
     * @brief Handles the purchase souvenir button click
     * 
     * @details Processes the purchase of the currently selected souvenir,
     * updates purchase statistics, and refreshes the UI
     * 
     * @pre UI must be initialized with connected buttons
     * @pre A valid souvenir must be selected in the combobox
     * @post Souvenir purchase is recorded
     * @post num, totalSpentPerCollege, totalSouveniersBought and totalSpent are updated
     */
    void on_pushButton_clicked();

    /**
     * @brief Updates price label when souvenir selection changes
     * 
     * @details Displays the price of the currently selected souvenir in the UI
     * 
     * @param[in] index Index of the selected souvenir in the combobox
     * 
     * @pre UI must be initialized with the price label
     * @pre index must be a valid index for available souvenirs
     * @post Price label is updated to show selected souvenir's price
     */
    void updatePriceLabel(int index);

    /**
     * @brief Advances the progress bar during the tour
     * 
     * @details Updates the progress bar to reflect current position in the tour
     * 
     * @pre UI must be initialized with progress bar
     * @pre progressValue must be properly calculated
     * @post Progress bar is updated to show current tour completion percentage
     */
    void addProgress();

private:
    Ui::Progress *ui;    /// Pointer to the UI elements
    
    /**
     * @brief Populates the combobox with available souvenirs
     * 
     * @details Loads the souvenirs available at the current college into the UI combobox
     * 
     * @pre UI must be initialized with combobox
     * @pre tripIndex must be a valid index for tripList
     * @post Combobox is populated with current college's souvenirs
     */
    void loadComboBox();

    // variables for summary page
    vector<int> num;                        //number of souvenirs bought per college
    vector<double> totalSpentPerCollege;    // total spent per colege
    vector<string> collegeNames;            // names of all colleges in list (in order)
    int totalSouveniersBought;              // total # of souveniers bought
    double totalSpent;                      // total spent on entire trip
    double totalTravelDistance;             // total distance traveled

    // trip traversal variables
    CollegeManager &manager;   // access to a manager to get distances
    vector<College> tripList;  // trip list which gets modified
    vector<College> extraList; // extra list for traversing
    int tripIndex;      // index of vector trip is currently at
    int progressValue;  // progress bar value for updating progress bar


    /**
     * @brief Debug utility to print souvenir list
     * 
     * @details Outputs the contents of a souvenir list to console for debugging
     * 
     * @param[in] list List of Souvenir objects to be printed
     * 
     * @pre list must contain valid Souvenir objects
     * @post Souvenir information is printed to the console
     * @post The object state remains unchanged
     */
    void printListSouv(std::list<Souvenir> list);
};

#endif // PROGRESS_H
