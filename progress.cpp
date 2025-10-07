/**
 * @file progress.cpp
 * @brief Implementation file for the Progress class
 * 
 * @details Contains the implementation of the Progress class methods that
 * track a college tour journey, allowing users to purchase souvenirs, view
 * statistics, and navigate through a sequence of college visits. The class
 * manages data collection for the final summary display.
 * 
 * @author Kelly Dempster (code), Doug Kaplan (documentation)
 * @date 2025-03-05
 * 
 * @copyright Copyright (c) 2025 Team Grand Tour
 */
#include "progress.h"
#include "ui_progress.h"
#include "summary.h"

namespace Ui{
class Progress;
}

// Progress::Progress(CollegeManager& inManager, QWidget *parent)
//     : QMainWindow(parent)
//     , ui(new Ui::Progress)
//     , manager(inManager)
//     , tripIndex(0)
//     , totalSouveniersBought(0)
//     , totalSpent(0)
//     , totalTravelDistance(0.0)
//     , progressValue(0)

// {
//     ui->setupUi(this);


//     connect(ui->comboBox, &QComboBox::currentIndexChanged, this, &Progress::updatePriceLabel);

//     //connect progress bar function to button
//     connect(ui->toolButton_2, &QToolButton::clicked, this, &Progress::addProgress);



//     // initialize the listWidget by loading the college names from vector to here.
//     tripList = manager.getListOfColleges();
//     extraList = manager.getListOfColleges();

//     // initialize progressbar progress
//     ui->progressBar->setMinimum(0);
//     ui->progressBar->setMaximum(tripList.size());

//     //
//     qDebug() << "trip list size:" << tripList.size();
//     num.assign(tripList.size(), 0);
//     totalSpentPerCollege.assign(tripList.size(), 0);

//     for (int i = 0; i < tripList.size(); i++)
//     {
//         // converts college name to a QString for the list widget to display
//         ui->listWidget->addItem( QString::fromStdString(tripList[i].getCollegeName()) );

//     }

//     // check for existance before accessing
//     ui->label_current->setText( QString::fromStdString(tripList[0].getCollegeName()) );
//     ui->label_next->setText( QString::fromStdString(tripList[1].getCollegeName()) );

//     ui->spinBox->setMinimum(0);
//     ui->spinBox->setMaximum(1000);

//     loadComboBox();

// }

/**
 * @brief Constructor for the Progress window
 * 
 * @details Initializes the progress window with the college manager and custom list of colleges
 * to visit. Sets up UI elements, connects signals to slots, and prepares data structures
 * for tracking the tour journey.
 * 
 * @param[in] inManager Reference to the CollegeManager containing college data
 * @param[in] inList Vector of College objects representing the custom tour itinerary
 * @param[in] parent Optional parent widget pointer, defaults to nullptr
 * 
 * @pre CollegeManager must be properly initialized with college and distance data
 * @pre inList must contain at least one valid College object
 * @post Progress window is created with UI elements ready for the tour
 * @post Data structures for tracking souvenirs and expenses are initialized
 * @post First college in tour is displayed with its available souvenirs
 */
Progress::Progress(CollegeManager &inManager, vector<College> inList, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Progress)
    , totalSouveniersBought(0)
    , totalSpent(0)
    , totalTravelDistance(0.0)
    , manager(inManager)
    , tripList(inList)
    , tripIndex(0)
    , progressValue(0)
{

    ui->setupUi(this);

    // connect price lable to combo box change
    connect(ui->comboBox, &QComboBox::currentIndexChanged, this, &Progress::updatePriceLabel);

    //connect progress bar function to button
    connect(ui->toolButton_2, &QToolButton::clicked, this, &Progress::addProgress);


    // initialize the listWidget by loading the college names from vector to here.
    extraList = inList;

    // initialize progressbar progress
    ui->progressBar->setMinimum(0);
    ui->progressBar->setMaximum(tripList.size());

    //
    qDebug() << "trip list size:" << tripList.size();
    num.assign(tripList.size(), 0);
    totalSpentPerCollege.assign(tripList.size(), 0);

    for (int i = 0; i < tripList.size(); i++)
    {
        // converts college name to a QString for the list widget to display
        ui->listWidget->addItem( QString::fromStdString(tripList[i].getCollegeName()) );

    }

    // display current and next college
    if (!tripList.empty())
    {
        ui->label_current->setText( QString::fromStdString(tripList[0].getCollegeName()) );

        if (tripList.size() > 1)    // single college trip handeling
        {
            ui->label_next->setText( QString::fromStdString(tripList[1].getCollegeName()) );
        }
        else
        {
            ui->label_next->setText( QString::fromStdString(tripList[1].getCollegeName()) );
        }
    }

    ui->spinBox->setMinimum(0);
    ui->spinBox->setMaximum(1000);

    loadComboBox();

}

/**
 * @brief Destructor for the Progress window
 * 
 * @details Cleans up UI resources when the window is closed by deleting the UI pointer
 * 
 * @pre Progress object must be properly initialized with a valid UI pointer
 * @post UI resources are freed and memory is released
 */
Progress::~Progress()
{
    delete ui;
}


/**
 * @brief Handles the next college button click (Go Next button)
 * 
 * @details Advances to the next college in the tour sequence, updates distance calculations,
 * collects statistics from the current college visit, and refreshes the UI display.
 * If this is the last college, triggers the Summary dialog to display trip results.
 * 
 * @pre UI must be initialized with connected buttons
 * @pre tripIndex must be within valid range (0 to extraList.size())
 * @post Tour advances to next college and UI is updated
 * @post Statistics are collected for the college being left
 * @post tripIndex is incremented
 * @post totalTravelDistance is updated with distance to next college
 * @post If tour is complete, Summary dialog is created and displayed
 * 
 * @note Connected to the toolButton_2's clicked signal
 */
// the GO NEXT button
void Progress::on_toolButton_2_clicked()
{
    // if not an empty vector, go to next.
    if ((tripIndex < extraList.size()) && !tripList.empty())
    {

        //printListSouv(tripList[0].getSouvenirs());

        std::list<Souvenir> current = tripList[0].getSouvenirs();
        // add college name to list
        collegeNames.push_back(tripList[0].getCollegeName());
        qDebug() << "Added to college List: " << tripList[0].getCollegeName();

        // add distance
        if (tripIndex + 1 < extraList.size())
        {
            totalTravelDistance += manager.getDistance(extraList[tripIndex].getCollegeName(), extraList[tripIndex + 1].getCollegeName());
        }
        qDebug() << "Distance Traveled is now:  " << totalTravelDistance;

        tripList.erase(tripList.begin());
        ui->label_current->setText( QString::fromStdString(tripList[0].getCollegeName()) );

        // if there is more than one college, show the next college in the trip
        if (tripList.size() > 1)
        {
            ui->label_next->setText( QString::fromStdString(tripList[1].getCollegeName()) );
        }
        else    // if there is just one college, set the next college to empty " "
        {
            ui->label_next->setText(" ");
        }


        printListSouv(current);

        // go thru college list, add up all the # of souveneirs and the totals, and colleges
        for (std::list<Souvenir>::iterator it = current.begin(); it != current.end(); it++)
        {
            qDebug() << "Putting quantity" << it->getQuantity() <<  "into index # " << tripIndex;
            num[tripIndex] += it->getQuantity();


            totalSpentPerCollege[tripIndex] += (it->getCost() * it->getQuantity());
        }
        qDebug() << "Total Spent Here:" << totalSpentPerCollege[tripIndex];

        totalSouveniersBought += num[tripIndex];
        qDebug() << "\nTotal Souveniers Bought so far:" << totalSouveniersBought;


        totalSpent += totalSpentPerCollege[tripIndex];
        qDebug() << "Total spent so far: $" << totalSpent;

        // update the comboBox
        loadComboBox();


        tripIndex ++;
        qDebug() << "Trip index is now: " <<  tripIndex;

    }
    else
    {
        ui->label_current->setText(" ");
        ui->label_next->setText(" ");
        ui->comboBox->clear();
    }

    if (tripIndex == (int)extraList.size()) // Triggered once at the end of a trip
    {
        ui->label_current->setText("TRIP ENDED");
        tripIndex ++;

        // open summary
        Summary *summary = new Summary(manager);

        summary->setTotalTravelDistance(this->gettotalTravelDistance());
        summary->setSouvenirsData(this->getCollegeNames(), this->getNumSouvenirPerCollege(), this->getTotalSouvenirsBought());

        summary->setAmountSpentData(this->getCollegeNames(), this->getTotalSpentPerCollege(), this->getTotalSpent());

        summary->show();

        this->close();
    }

}

/**
 * @brief Handles the purchase souvenir button click (Buy button)
 * 
 * @details Processes the purchase of the currently selected souvenir by setting
 * its quantity from the spinbox value. Updates the souvenir object directly
 * in the college's souvenir list.
 * 
 * @pre UI must be initialized with connected buttons
 * @pre tripList must not be empty
 * @pre A valid souvenir must be selected in the combobox
 * @post The selected souvenir's quantity is updated based on spinbox value
 * 
 * @note Connected to the pushButton's clicked signal
 * @note Actual expenditure calculations occur in the on_toolButton_2_clicked method
 * when advancing to the next college
 */
// the BUY button
void Progress::on_pushButton_clicked()
{
    std::list<Souvenir>::iterator souvToEdit;
    qDebug() << "Spinbox Value: " << ui->spinBox->value();

    if (!tripList.empty())
    {
        souvToEdit = tripList[0].findSouvenir(ui->comboBox->currentText().toStdString());

        souvToEdit->setQuantity(ui->spinBox->value());

    }

    qDebug() << "Souvenir Quanitiy " << souvToEdit->getQuantity();

}


/**
 * @brief Populates the combobox with available souvenirs
 * 
 * @details Loads the souvenirs available at the current college into the UI combobox
 * by iterating through the souvenir list of the current college in the tour.
 * 
 * @pre UI must be initialized with combobox
 * @pre tripList must contain at least one college if populating is to occur
 * @post Combobox is cleared and then populated with current college's souvenirs if available
 * 
 * @note Called during initialization and when advancing to a new college
 */
void Progress::loadComboBox()
{
    // clear whatever is in the combo box
    ui->comboBox->clear();


    //qDebug() << "Current College: " << tripList[0].getCollegeName();
    // put stuff in the combo box
    if (!tripList.empty())
    {
        std::list<Souvenir> currentSouvenirs = tripList[0].getSouvenirs();

        if (currentSouvenirs.size() != 0)
        {
            for (std::list<Souvenir>::iterator it = currentSouvenirs.begin(); it != currentSouvenirs.end(); it++)
            {
                ui->comboBox->addItem( QString::fromStdString(it->getName()));
            }
        }
    }



}

/**
 * @brief Debug utility to print souvenir list
 * 
 * @details Outputs the contents of a souvenir list to console for debugging,
 * showing each souvenir's name and quantity.
 * 
 * @param[in] list List of Souvenir objects to be printed
 * 
 * @pre list should contain valid Souvenir objects
 * @post Souvenir information is printed to the debug console
 * @post The object state remains unchanged
 * 
 * @note This is a helper function used for debugging purposes
 */
void Progress::printListSouv(std::list<Souvenir> list)
{
    qDebug() << "LIST";
    for (std::list<Souvenir>::iterator it = list.begin(); it != list.end(); it++)
    {
        qDebug() << it->getName() << " " << "Quantity: " << it->getQuantity();

    }
}

/**
 * @brief Updates price label when souvenir selection changes
 * 
 * @details Displays the price of the currently selected souvenir in the UI
 * by finding the selected souvenir in the current college's list and formatting
 * its price with a dollar sign and two decimal places.
 * 
 * @param[in] index Index of the selected item in the combobox
 * 
 * @pre UI must be initialized with the price label
 * @pre tripList must not be empty if updating is to occur
 * @pre index must be a valid index for available souvenirs
 * @post Price label is updated to show selected souvenir's price in format $XX.XX
 * 
 * @note Connected to the comboBox's currentIndexChanged signal
 */
void Progress::updatePriceLabel(int index)
{
    QString str;
    if (!tripList.empty())
    {
        std::list<Souvenir>::iterator it = tripList[0].getSouvenirs().begin();

        std::advance(it, ui->comboBox->currentIndex());

        str = "$";
        str += QString::number(it->getCost(), 'f', 2);

        ui->label_price->setText(str);
    }
    else
    {
        ui->label_price->setText(" ");
    }
}

/**
 * @brief Advances the progress bar during the tour
 * 
 * @details Updates the progress bar to reflect current position in the tour
 * by incrementing the progress value and updating the UI control.
 * 
 * @pre UI must be initialized with progress bar
 * @pre progressValue must be less than 100 for increment to occur
 * @post Progress bar is updated to show current tour completion percentage
 * @post progressValue is incremented if less than 100
 * 
 * @note Connected to the toolButton_2's clicked signal
 */
void Progress::addProgress()
{
    if (progressValue < 100)
    {
        progressValue++;
        ui->progressBar->setValue(progressValue);
    }
}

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
vector<int> Progress::getNumSouvenirPerCollege()
{
    return num;
}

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
vector<double> Progress::getTotalSpentPerCollege()
{
    return totalSpentPerCollege;
}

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
 * // After tour completion:
 * vector<string> names = progress.getCollegeNames();
 * // names might contain {"ASU", "UCLA", "MIT", "Stanford"}
 * @endcode
 */
vector<string> Progress::getCollegeNames()
{
    return collegeNames;
}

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
int Progress::getTotalSouvenirsBought()
{
    return totalSouveniersBought;
}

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
double Progress::getTotalSpent()
{
    return totalSpent;
}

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
double Progress::gettotalTravelDistance()
{
    return totalTravelDistance;
}
