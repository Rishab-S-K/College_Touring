/**
 * @file mainWindow.cpp
 * @brief Implementation of the MainWindow class for the College Touring application
 *
 * @details This file implements the functionality of the MainWindow class, which serves as
 * the main graphical user interface for the College Touring application. It handles
 * displaying college information, planning routes between colleges, showing available
 * souvenirs, and managing user interactions through various UI elements organized in tabs.
 *
 * Key features implemented:
 * - Initialize and populate college selection dropdown menus
 * - Display distances between colleges in customizable tables
 * - Create dynamic college selection buttons with souvenir viewing capabilities
 * - Support multiple route planning algorithms (optimal path, custom trips)
 * - Provide preset college selections for common starting points
 *
 * @author Rishab Senthil Kumar (code), Doug Kaplan (documentation/bug fix)
 * @date 2025-02-07
 *
 * @note The implementation uses Qt's widget system extensively for UI components
 */
#include "mainWindow.h"
#include "qheaderview.h"
#include "ui_mainWindow.h"
#include <QTableWidget>
#include <QString>
#include <QTreeWidget>
#include <QMessageBox>
#include "progress.h"
#include "adminWindow.h"

/**
 * @brief Constructor for the MainWindow class
 *
 * @details Initializes UI components, sets up combo boxes with college names,
 * configures spin boxes with appropriate maximum values based on the number of colleges,
 * and maximizes the window for optimal viewing.
 *
 * @param inCollege Reference to the CollegeManager containing college data
 * @param parent Optional parent widget
 *
 * @note The constructor sets the initialized flag to true when setup is complete
 * @note Window is maximized for better visibility of college data
 * @note Connects the admin login button to the appropriate slot for handling admin access
 * @see CollegeManager - Class that manages college data and operations
 * @see Ui::MainWindow - UI class generated from the Qt Designer
 * @see adminWindow - Class for the administrative interface
 * @see progress - Class for displaying progress during operations
 * @see QMainWindow - Base class for the main window
 */
MainWindow::MainWindow(CollegeManager& inCollege, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , colleges(inCollege)
{
    ui->setupUi(this);

    this->setWindowFlags(Qt::FramelessWindowHint);

    ui->initCollegeCb1->addItem("Choose Initial College");
    ui->initCollegeCb3->addItem("Choose Initial College");

    ui->spinBox->setMaximum(colleges.getNames().size() -1);
    ui->spinBox2->setMaximum(colleges.getNames().size() -1);

    for(auto& college : colleges.getNames())
    {
        QString item = QString::fromStdString(college);
        ui->initCollegeCb1->addItem(item);
        ui->initCollegeCb2->addItem(item);
        ui->initCollegeCb3->addItem(item);
    }

    initialized = true;

    this->setWindowState(Qt::WindowMaximized);

    connect(ui->logInAdmin, &QPushButton::clicked, this, &MainWindow::on_adminLogInButton_clicked);
}

/**
 * @brief Destructor for the MainWindow class
 *
 * @details Releases UI resources by deleting the UI object
 * to prevent memory leaks when the window is closed
 */
MainWindow::~MainWindow()
{
    delete ui;
}

/**
 * @brief Handles changes in the first college combobox (Tab 1)
 *
 * @details When a college is selected from the dropdown in Tab 1:
 * 1. Removes the placeholder "Choose Initial College" option if present
 * 2. Clears existing content in the layouts
 * 3. Populates the table with distances from the selected college to all others
 * 4. Populates buttons for all colleges to enable souvenir viewing
 *
 * @note This function is automatically connected to the combobox's currentTextChanged signal
 * @note The function checks the initialized flag to prevent operations during UI setup
 */
void MainWindow::on_initCollegeCb1_currentTextChanged()
{
    if (!initialized)
        return;
    if(ui->initCollegeCb1->itemText(0) == "Choose Initial College")
        ui->initCollegeCb1->removeItem(0);
    clearLayout(ui->currColleges1);

    populateTable();



    clearLayout(ui->currCollegesButtons1);
    populateButtons(colleges.getNames(), colleges.getListOfColleges(), ui->currCollegesButtons1);
}

/**
 * @brief Handles changes in the second college combobox (Tab 2)
 *
 * @details When a college is selected from the dropdown in Tab 2:
 * 1. Clears existing content in the layout
 * 2. Calls on_spinBox2_valueChanged() to recalculate and display optimal routes
 *    based on the selected college and number of colleges to visit
 *
 * @note This function is automatically connected to the combobox's currentTextChanged signal
 * @note The function checks the initialized flag to prevent operations during UI setup
 */
void MainWindow::on_initCollegeCb2_currentTextChanged()
{
    if (!initialized)
        return;

    clearLayout(ui->currColleges2);

    on_spinBox2_valueChanged();

}

/**
 * @brief Handles changes in the third college combobox (Tab 3)
 *
 * @details When a college is selected from the dropdown in Tab 3:
 * 1. Removes the placeholder "Choose Initial College" option if present
 * 2. Clears existing content in the layout to prepare for custom trip planning
 *
 * @note This function is automatically connected to the combobox's currentTextChanged signal
 * @note The function checks the initialized flag to prevent operations during UI setup
 */
void MainWindow::on_initCollegeCb3_currentTextChanged()
{
    if (!initialized)
        return;
    if(ui->initCollegeCb3->itemText(0) == "Choose Initial College")
        ui->initCollegeCb3->removeItem(0);
    clearLayout(ui->currColleges3);


}

/**
 * @brief Handles changes in the spinBox value for custom trip college selection (Tab 3)
 *
 * @details Dynamically generates college selection dropdown menus based on the spinbox value:
 * 1. Clears existing dropdown menus in the custom colleges layout
 * 2. Creates the number of dropdown menus specified by the spinbox
 * 3. Populates each dropdown with all available colleges
 * 4. Adds down arrows between dropdowns for visual clarity
 *
 * @note This function is automatically connected to the spinBox's valueChanged signal
 * @note Creates a visual representation of the travel path with arrow icons
 *
 * @example
 * // When user sets spinBox to 3:
 * // [College Dropdown 1]
 * // [Down Arrow]
 * // [College Dropdown 2]
 * // [Down Arrow]
 * // [College Dropdown 3]
 */
void MainWindow::on_spinBox_valueChanged()
{
    clearLayout(ui->customCollegesLayout);
    int currentValue = ui->spinBox->value();
    QPixmap downArrow(":/navigation/downArrow.png");
    downArrow = downArrow.scaled(25, 25, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    for(int i = 0; i < currentValue; i++)
    {

        QComboBox* collegeCb = new QComboBox();

        for(const auto& college : colleges.getNames())
        {
            collegeCb->addItem(QString::fromStdString(college));
        }

        ui->customCollegesLayout->addWidget(collegeCb);

        if(i != currentValue-1)
        {
            QLabel* img = new QLabel();
            img->setFixedSize(downArrow.size());
            img->setPixmap(downArrow);

            ui->customCollegesLayout->addWidget(img);
        }
    }
}

/**
 * @brief Handles changes in the spinBox2 value for shortest trip planning (Tab 2)
 *
 * @details Calculates and displays the shortest path from the selected college to visit
 * the number of colleges specified by spinBox2:
 * 1. Clears existing content
 * 2. Gets the initial college from the dropdown
 * 3. Creates a list of all colleges except the initial one
 * 4. Uses CollegeManager to find the best route through colleges
 * 5. Takes only the number of colleges specified by spinBox2
 * 6. Populates buttons for the colleges in the optimal route
 * 7. Displays a table with distances from the initial college
 *
 * @note This function is automatically connected to the spinBox2's valueChanged signal
 * @note Uses a greedy algorithm to find shortest path between colleges
 */
void MainWindow::on_spinBox2_valueChanged()
{

    clearLayout(ui->currColleges2);

    string initCol = ui->initCollegeCb2->currentText().toStdString();
    vector<string> collegesToVisit = colleges.getNames();

    //find and remove the initial college from the list
    collegesToVisit.erase(remove(collegesToVisit.begin(), collegesToVisit.end(), initCol), collegesToVisit.end());

    queue<College> bestRoute = colleges.getBestRoute(initCol, collegesToVisit);

    vector<College> bestRouteVector;

    for(int i = 0; i < ui->spinBox2->value()+1; i++)
    {
        bestRouteVector.push_back(bestRoute.front());
        bestRoute.pop();
    }


    vector<string> bestRouteStringVec = colToStr(bestRouteVector);

    populateButtons(bestRouteStringVec, colleges.getListOfColleges(), ui->currCollegesButtons2);

    //remove initial college from the table
    bestRouteVector.erase(bestRouteVector.begin());


    populateTable(bestRouteVector);


}

/**
 * @brief Saves custom trip configuration from the dropdown menus (Tab 3)
 *
 * @details Processes and validates the user's custom college selection:
 * 1. Clears existing content
 * 2. Extracts selected colleges from all dropdown menus
 * 3. Checks for duplicate colleges and shows warning if found
 * 4. Adds the initial college to the beginning of the trip
 * 5. Populates table with selected colleges and their distances
 * 6. Creates clickable buttons for each college in the trip
 *
 * @note This function is automatically connected to the saveCustomButton's clicked signal
 * @note Prevents duplicate colleges in the custom trip
 *
 * @example
 * // User selects:
 * // Initial College: "Saddleback College"
 * // First dropdown: "UCI"
 * // Second dropdown: "UCLA"
 * // When Save is clicked, the route displayed will be:
 * // Saddleback College → UCI → UCLA
 */
void MainWindow::on_saveCustomButton_clicked()
{
    clearLayout(ui->currColleges3);

    vector<string> customTrip;
    vector<string> customTripWithInitialCol;

    int i = 0;
    //loop through layout until it returns null aka last element
    while(ui->customCollegesLayout->itemAt(i))
    {
        //try to cast it to a combobox
        QComboBox* comboBox = qobject_cast<QComboBox*>(ui->customCollegesLayout->itemAt(i)->widget());
        //if it can be cast, then push the result of the combobox into a vector of college names selected
        if(comboBox)
        {
            customTrip.push_back(comboBox->currentText().toStdString());
        }
        i++;
    }

    QStringList dupes;

    for (int i = 0; i < customTrip.size(); ++i) {
        for (int j = i + 1; j < customTrip.size(); ++j) {
            if (customTrip[i] == customTrip[j] && !dupes.contains(customTrip[i])) {
                dupes.append(QString::fromStdString(customTrip[i]));
            }
        }
    }
    // If there are duplicates, show a warning
    if (!dupes.isEmpty()) {
        QString message = "You can't visit the same college more than once!\n";
        QMessageBox::warning(this, "Duplicate Colleges", message);

        return;
    }


    populateTable(strToCol(customTrip));

    customTripWithInitialCol = customTrip;
    customTripWithInitialCol.insert(customTripWithInitialCol.cbegin(), ui->initCollegeCb3->currentText().toStdString());


    populateButtons(customTripWithInitialCol, colleges.getListOfColleges(), ui->currCollegesButtons3);
}

/**
 * @brief Clears all items from a layout
 *
 * @details Safely removes and deletes all widgets and sub-layouts from the given layout:
 * 1. Checks if the layout exists
 * 2. Removes each item one by one
 * 3. Deletes widgets properly to prevent memory leaks
 * 4. Deletes layout items
 *
 * @param layout Pointer to the layout to be cleared
 *
 * @note This is a utility function used internally to clean up layouts before
 *       repopulating them with new content
 * @note Handles both widgets and nested layouts
 * @note Uses deleteLater() to safely delete widgets within the Qt event loop
 */
void MainWindow::clearLayout(QLayout* layout)
{

    QLayoutItem *item;

    if (layout == nullptr) return;

    while((item = layout->takeAt(0)) != nullptr)
    {
        if(item->widget())
        {
            item->widget()->deleteLater();
        }
        delete item;
    }
}

/**
 * @brief Populates a table with distances from the initial college to all other colleges
 *
 * @details Creates and populates a table showing distances from the selected initial college:
 * 1. Gets the selected initial college from the dropdown
 * 2. Creates a two-column table (College Name, Distance)
 * 3. Populates with all colleges except the initial one
 * 4. Retrieves and displays distances from the initial college
 * 5. Makes table cells non-editable
 * 6. Adds the table to the currColleges1 layout
 *
 * @note Used in Tab 1 (Visit All Colleges)
 * @note Makes all table cells read-only
 * @note Removes the initial college from the table (as distance to self is 0)
 */
void MainWindow::populateTable()
{
    //retrieve the initial college from the first combo-box
    QString initCollege = ui->initCollegeCb1->currentText();

    if(initCollege == "Choose Initial College")
        return;

    QStringList labels;
    QTableWidget* tripTable = new QTableWidget;

    labels << "College" << "Distance from Initial College";


    tripTable->setColumnCount(2);
    tripTable->setHorizontalHeaderLabels(labels);
    tripTable->horizontalHeader()->setStretchLastSection(true);

    //create empty rows while populating the names section
    for(auto college : colleges.getNames())
    {
        int row = tripTable->rowCount();
        QTableWidgetItem* item = new QTableWidgetItem(QString::fromStdString(college));
        tripTable->insertRow(row);
        tripTable->setItem(row, 0, item);
        if(item)
        {
            item->setFlags(item->flags() & ~ Qt::ItemIsEditable);
        }

    }


    //find the current college
    int currentCollege = 0;
    currentCollege = findCollegeIndex(initCollege.toStdString());


    //return the current college's distance vector
    vector<double> distances = colleges.getDist()[currentCollege];
    //populate the distances section
    for(int i = 0; i < distances.size(); i++)
    {
        QString currentDistance = QString::number(distances[i]);
        if(distances[i] == 0)
            currentDistance = QString::number(distances[i+1]);

        QTableWidgetItem* item = new QTableWidgetItem(currentDistance);
        tripTable->setItem(i, 1, item);
        if(item)
        {
            item->setFlags(item->flags() & ~ Qt::ItemIsEditable);
        }

    }

    //remove the current college since distance from itself is just 0
    tripTable->removeRow(currentCollege);

    tripTable->resizeColumnToContents(0);


    ui->currColleges1->addWidget(tripTable);
}

/**
 * @brief Populates a table with distances from the initial college to specific colleges
 *
 * @details Creates and populates a table showing distances from the selected initial college
 * to a specific set of colleges:
 * 1. Determines which tab is active and gets the appropriate initial college
 * 2. Checks for duplicates between initial college and colleges to visit
 * 3. Creates a two-column table (College Name, Distance)
 * 4. Populates with the specified colleges
 * 5. Retrieves and displays distances from the initial college to each specified college
 * 6. Makes table cells non-editable
 * 7. Adds the table to the appropriate layout based on active tab
 *
 * @param collegeInputs Vector of College objects to display in the table
 *
 * @note Used in Tab 2 (Shortest Trip) and Tab 3 (Custom Trip)
 * @note Performs validation to prevent duplicate colleges in the route
 */
void MainWindow::populateTable(vector<College> collegeInputs)
{
    QString initCollege;
    //retrieve the initial college from the first combo-box
    if(ui->tabWidget->currentIndex() == 1)
        initCollege = ui->initCollegeCb2->currentText();
    else
    {
        initCollege = ui->initCollegeCb3->currentText();
        for(const auto& col : collegeInputs)
        {
            if(col.getCollegeName() == initCollege.toStdString())
            {
                QString message = "You can't visit the same college more than once!\n";
                QMessageBox::warning(this, "Duplicate Colleges", message);

                return;
            }
        }
    }

    if(initCollege == "Choose Initial College")
        return;



    QStringList labels;
    QTableWidget* tripTable = new QTableWidget;

    labels << "College" << "Distance from Initial College";

    tripTable->setColumnCount(2);
    tripTable->setHorizontalHeaderLabels(labels);
    tripTable->horizontalHeader()->setStretchLastSection(true);

    //create empty rows while populating the names section
    for(int i = 0; i < collegeInputs.size(); i++)
    {
        int row = tripTable->rowCount();
        QTableWidgetItem* item = new QTableWidgetItem(QString::fromStdString(collegeInputs[i].getCollegeName()));
        tripTable->insertRow(row);
        tripTable->setItem(row, 0, item);

        if(item)
        {
            item->setFlags(item->flags() & ~ Qt::ItemIsEditable);
        }

    }

    //find the current college
    int currentCollege = 0;
    currentCollege = findCollegeIndex(initCollege.toStdString());


    //goal: find the distance from the initial college
    //problem: the colleges are no longer ordered

    //return the current college's distance vector
    vector<double> distances = colleges.getDist()[currentCollege];

    for(int i = 0; i< collegeInputs.size(); i++)
    {
        int currentCollege = 0;
        currentCollege = findCollegeIndex(collegeInputs[i].getCollegeName());


        QString currentDistance = QString::number(distances[currentCollege]);

        QTableWidgetItem* item = new QTableWidgetItem(currentDistance);
        tripTable->setItem(i, 1, item);
        if(item)
        {
            item->setFlags(item->flags() & ~ Qt::ItemIsEditable);
        }
    }

    //remove the current college since distance from itself is just 0
    //tripTable->removeRow(currentCollege);

    tripTable->resizeColumnToContents(0);

    if(ui->tabWidget->currentIndex() == 1)
        ui->currColleges2->addWidget(tripTable);
    else
        ui->currColleges3->addWidget(tripTable);
}

/**
 * @brief Populates clickable buttons for college selection
 *
 * @details Creates a button for each college in the provided list:
 * 1. Clears the target layout
 * 2. Creates buttons for each college based on tab and college list
 * 3. Sets button text to college name
 * 4. Connects buttons to the collegeClicked slot for showing souvenirs
 * 5. Adapts behavior based on current tab (different layouts for trip types)
 *
 * @param collegeNames Vector of college names to create buttons for
 * @param collegeList Vector of College objects corresponding to the names
 * @param area Layout where buttons will be placed
 *
 * @note Each button shows souvenirs when clicked, through the collegeClicked slot
 * @note Tab 1 and Tab 2 use different logic than Tab 3 for button creation
 */
void MainWindow::populateButtons(vector<string> collegeNames, vector<College> collegeList , QVBoxLayout* area)
{

    clearLayout(area);

    for(const auto& colStr : collegeNames)
    {
        for(int i = 0; i < collegeList.size() ; i++)
        {
            if(colStr == collegeList[i].getCollegeName())
            {

                QPushButton* button = new QPushButton(QString::fromStdString(colStr));

                area->addWidget(button);

                connect(button, &QPushButton::clicked, this, &MainWindow::collegeClicked);
            }
        }

    }
    
}

/**
 * @brief Displays souvenirs for a specific college
 *
 * @details Creates and populates a tree widget showing souvenirs for the given college:
 * 1. Clears the target layout
 * 2. Creates a tree widget for displaying souvenirs
 * 3. Retrieves the souvenir list from the college object
 * 4. For each souvenir, creates a parent tree item with name
 * 5. Adds a child item with the souvenir price
 * 6. Expands all items and hides the header
 * 7. Adds the widget to the specified layout
 *
 * @param currCollege College whose souvenirs will be displayed
 * @param area Layout where souvenir information will be placed
 *
 * @note Tree structure: College Name -> Souvenir Name -> Price
 * @note All tree items are expanded by default for better visibility
 */
void MainWindow::findSouvenirs(College currCollege, QVBoxLayout* area)
{
    clearLayout(area);

    QTreeWidget* souvenirDisplay = new QTreeWidget();
    list<Souvenir> souvenirList = currCollege.getSouvenirs();

    for(const auto& Souvenir : souvenirList)
    {
        QString souvenirName = QString::fromStdString(Souvenir.getName());
        QString souvenirPrice = QString::number(Souvenir.getCost());

        QTreeWidgetItem* name = new QTreeWidgetItem(souvenirDisplay);

        name->setText(0, souvenirName);

        QTreeWidgetItem* price = new QTreeWidgetItem(name);
        price->setText(0, "$" + souvenirPrice);
    }

    souvenirDisplay->expandAll();
    souvenirDisplay->setHeaderHidden(true);

    area->addWidget(souvenirDisplay);
}

/**
 * @brief Finds the index of a college by name
 *
 * @details Searches through the college names list to find the index of the specified college:
 * 1. Initializes counter to 0
 * 2. Gets the vector of college names
 * 3. Iterates through names until a match is found
 * 4. Returns the index of the matching college
 *
 * @param initCollege Name of the college to find
 * @return Index of the college in the list
 *
 * @note Used to locate a college's position in the distance matrix
 * @note Assumes the college name exists in the list
 */
int MainWindow::findCollegeIndex(string initCollege)
{
    //find the current college
    int currentCollege = 0;
    vector<string> college = colleges.getNames();
    while(college[currentCollege] != initCollege)
    {
        currentCollege++;
    }

    return currentCollege;
}

/**
 * @brief Slot function called when a college button is clicked
 *
 * @details Handles the event when a college button is clicked to display souvenirs:
 * 1. Gets the sender button
 * 2. Extracts college name from button text
 * 3. Gets the list of all colleges
 * 4. Finds the index of the clicked college
 * 5. Determines which tab is active
 * 6. Calls findSouvenirs to display the college's souvenirs in the appropriate layout
 *
 * @note Connected to the clicked signal of college buttons created in populateButtons
 * @note Adapts behavior based on which tab is currently active
 */
void MainWindow::collegeClicked()
{
    QPushButton *button = qobject_cast<QPushButton*>(sender());
    string chosenCollege = button->text().toStdString();
    vector<College> colList = colleges.getListOfColleges();

    //cout << "COL CLICKED \n";

    int currentCollege = findCollegeIndex(chosenCollege);

    int currentTab = ui->tabWidget->currentIndex();


    switch(currentTab)
    {
    case 0:
        findSouvenirs(colList[currentCollege], ui->currCollegeSvn1);
        break;
    case 1:
        findSouvenirs(colList[currentCollege], ui->currCollegeSvn2);
        break;
    case 2:
        findSouvenirs(colList[currentCollege], ui->currCollegeSvn3);
        break;
    }


}

/**
 * @brief Converts a list of college names to College objects
 *
 * @details Maps each college name string to its corresponding College object:
 * 1. Creates an empty vector for College objects
 * 2. For each college name string, searches through all colleges
 * 3. When a match is found, adds the College object to the result vector
 * 4. Returns the vector of College objects
 *
 * @param collegeStrings Vector of college name strings
 * @return Vector of corresponding College objects
 *
 * @note Used when converting from UI string selections to College objects for data processing
 */
vector<College> MainWindow::strToCol(vector<string> collegeStrings)
{
    vector<College> collegeVector;

    for(const auto& colStr : collegeStrings)
    {
        for(int i = 0; i< colleges.getNames().size(); i++)
        {
            //cout << "Comparing: " << (colleges.getListOfColleges()[i].getCollegeName()) << " to " << colStr << endl;
            if(colStr == colleges.getNames()[i])
            {
                //cout << "SUCCESS\n";
                collegeVector.push_back(colleges.getListOfColleges()[i]);
                break;
            }
        }
    }

    return collegeVector;
}

/**
 * @brief Converts a list of College objects to college names
 *
 * @details Extracts college names from a list of College objects:
 * 1. Creates an empty vector for college name strings
 * 2. For each College object, finds the matching college in the manager
 * 3. Adds the college name to the result vector
 * 4. Returns the vector of college name strings
 *
 * @param collegeList Vector of College objects
 * @return Vector of corresponding college name strings
 *
 * @note Used when converting from College objects to strings for UI display
 */
vector<string> MainWindow::colToStr(vector<College> collegeList)
{
    vector<string> collegeVector;

    for(auto& col : collegeList)
    {
        for(int i = 0; i< colleges.getNames().size(); i++)
        {
            //cout << "Comparing: " << (colleges.getListOfColleges()[i].getCollegeName()) << " to " << colStr << endl;
            if(col.getCollegeName() == colleges.getListOfColleges()[i].getCollegeName())
            {
                //cout << "SUCCESS\n";
                collegeVector.push_back(colleges.getListOfColleges()[i].getCollegeName());
                break;
            }
        }
    }

    return collegeVector;
}

/**
 * @brief Sets the UCI preset for initial college in Tab 1
 *
 * @details Finds and selects "University of California, Irvine (UCI)" in the first dropdown:
 * 1. Iterates through all items in the combobox
 * 2. When UCI is found, sets it as the current selection
 * 3. This triggers on_initCollegeCb1_currentTextChanged() to update the UI
 *
 * @note This function is automatically connected to the uciPresetButton's clicked signal
 * @note Provides a quick way for users to select UCI as the starting point
 */
void MainWindow::on_uciPresetButton_clicked()
{
    for(int i = 0 ; i < ui->initCollegeCb1->count(); i++)
    {
        if(ui->initCollegeCb1->itemText(i) == "University of California, Irvine (UCI)")
        {
            ui->initCollegeCb1->setCurrentIndex(i);
            break;
        }
    }
}

/**
 * @brief Sets the ASU preset for initial college in Tab 2
 *
 * @details Finds and selects "Arizona State University" in the second dropdown:
 * 1. Iterates through all items in the combobox
 * 2. When ASU is found, sets it as the current selection
 * 3. Shows a reminder if the number of colleges to visit is not set
 *
 * @note This function is automatically connected to the asuPresetButton's clicked signal
 * @note Provides a quick way for users to select ASU as the starting point
 * @note Includes helpful reminder about setting the number of colleges to visit
 */
void MainWindow::on_asuPresetButton_clicked()
{
    for(int i = 0 ; i < ui->initCollegeCb2->count(); i++)
    {
        if(ui->initCollegeCb2->itemText(i) == "Arizona State University")
        {
            ui->initCollegeCb2->setCurrentIndex(i);
            break;
        }
    }

    if(ui->spinBox2->value() == 0)
    {
        QString message = "Make sure to input the number of colleges you'd like to visit.\n";
        QMessageBox::warning(this, "Reminder", message);
    }

}

/**
 * @brief Sets the Saddleback preset for initial college in Tab 2
 *
 * @details Finds and selects "Saddleback College" in the second dropdown:
 * 1. Iterates through all items in the combobox
 * 2. When Saddleback is found, sets it as the current selection
 * 3. Sets the spinBox2 value to 11
 *
 * @note This function is automatically connected to the saddlebackPresetButton's clicked signal
 * @note Provides a quick way for users to select Saddleback College as the starting point
 */
void MainWindow::on_saddlebackPresetButton_clicked()
{
    for(int i = 0 ; i < ui->initCollegeCb2->count(); i++)
    {
        if(ui->initCollegeCb2->itemText(i) == "Saddleback College")
        {
            ui->initCollegeCb2->setCurrentIndex(i);
            break;
        }
    }

    ui->spinBox2->setValue(11);
}



//FINISH THESE

/**
 * @brief Handles route button click in Tab 1
 *
 * @details Placeholder function for handling route button click in Tab 1
 *
 * @note This function is automatically connected to the routeButton1's clicked signal
 */
void MainWindow::on_routeButton1_clicked()
{
    //retrieve the initial college from the first combo-box
    QString initCollege = ui->initCollegeCb1->currentText();
    vector<string> bestRouteInput;
    vector<College> inList;

    for(int i = 0; i < colleges.getListOfColleges().size(); i++)
    {
        if(i != findCollegeIndex(initCollege.toStdString()))
        {
            bestRouteInput.push_back(colleges.getNames()[i]);
        }
    }

    queue<College> traverse = colleges.getBestRoute(initCollege.toStdString(), bestRouteInput);

    while(!traverse.empty())
    {
        inList.push_back(traverse.front());
        cout << traverse.front().getCollegeName() << endl;
        traverse.pop();
    }

    /*)
    for(int i = 0; i < inList.size(); i++)
    {
        cout << inList[i].getCollegeName() << endl;
    }

    cout << inList.size() << endl;

    */

    this->close();

    Progress* progress = new Progress(colleges, inList);

    progress->show();


}

/**
 * @brief Handles route button click in Tab 2
 * 
 * @details Placeholder function for handling route button click in Tab 2
 * 
 * @note This function is automatically connected to the routeButton2's clicked signal
 */
void MainWindow::on_routeButton2_clicked()
{
    //retrieve the initial college from the first combo-box
    QString initCollege = ui->initCollegeCb2->currentText();
    queue<College> bestRoute = colleges.getBestRoute(initCollege.toStdString(), colleges.getNames());

    vector<College> bestRouteVector;

    for(int i = 0; i < ui->spinBox2->value()+1; i++)
    {
        bestRouteVector.push_back(bestRoute.front());
        cout << bestRoute.front().getCollegeName() << endl;

        bestRoute.pop();
    }



    this->close();


    Progress* progress = new Progress(colleges, bestRouteVector);
    progress->show();

}

/**
 * @brief Handles route button click in Tab 3
 * 
 * @details Placeholder function for handling route button click in Tab 3
 * 
 * @note This function is automatically connected to the routeButton3's clicked signal
 */
void MainWindow::on_routeButton3_clicked()
{
    //retrieve the initial college from the first combo-box
    QString initCollege = ui->initCollegeCb3->currentText();

    vector<string> customTrip;

    int i = 0;
    //loop through layout until it returns null aka last element
    while(ui->customCollegesLayout->itemAt(i))
    {
        //try to cast it to a combobox
        QComboBox* comboBox = qobject_cast<QComboBox*>(ui->customCollegesLayout->itemAt(i)->widget());

        //if it can be cast, then push the result of the combobox into a vector of college names selected
        if(comboBox)
        {
            customTrip.push_back(comboBox->currentText().toStdString());
            cout << comboBox->currentText().toStdString() << endl;
        }
        i++;
    }



    queue<College> bestRouteVector = colleges.getBestRoute(initCollege.toStdString(), customTrip);

    vector<College> inList;

    while(!bestRouteVector.empty())
    {
        inList.push_back(bestRouteVector.front());
        bestRouteVector.pop();
    }

    cout << endl;
    for(auto in : inList)
    {
        cout << in.getCollegeName() << endl;
    }

    this->close();

    Progress* progress = new Progress(colleges, inList);
    progress->show();
}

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
 * @example
 * // When the user clicks the admin login button:
 * // 1. The main window closes
 * // 2. A new admin window appears with college management options
 * // 3. The user can now perform administrative tasks like adding colleges
 */
void MainWindow::on_adminLogInButton_clicked()
{
    this->close();  // Close the summary screen

    // Create and show the main window
    adminwindow *adminWind = new adminwindow(colleges);
    if (adminWind->checkLogin())
    {
        adminWind->show();
    }

}

