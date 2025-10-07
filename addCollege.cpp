/**
 * @file addCollege.cpp
 * @brief Implementation of the addCol dialog class for adding new colleges
 *
 * @details This file implements the functionality for the addCol dialog,
 * which provides a user interface for administrators to add new colleges
 * to the system. The implementation handles collecting college name and
 * distance information from the UI and passing it to the CollegeManager.
 *
 * @author Rishab Senthil Kumar (code), Doug Kaplan (documentation)
 * @date 2025-03-08
 * 
 * @copyright Copyright (c) 2025 Team Grand Tour
 */
#include "addCollege.h"

/**
 * @brief Constructor for the addCol dialog
 * 
 * @details Initializes the dialog UI and establishes the connection to the
 * CollegeManager that will store the new college information.
 * 
 * @param[in,out] in_colleges Reference to the CollegeManager instance
 * @param[in] parent Optional parent widget
 * 
 * @pre in_colleges must be a valid CollegeManager with initialized data
 * @post Dialog is created with UI components ready for user input
 */
addCol::addCol(CollegeManager &in_colleges,QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::addCol)
    , colleges(in_colleges)
{
    ui->setupUi(this);

}

/**
 * @brief Destructor for the addCol dialog
 * 
 * @details Properly releases UI resources to prevent memory leaks
 * 
 * @post All UI resources are released
 */
addCol::~addCol()
{
    delete ui;
}

/**
 * @brief Handles the Add College button click event
 * 
 * @details When clicked, this function:
 * 1. Retrieves the college name from the line edit field
 * 2. Collects distances from the table widget cells
 * 3. Passes the data to the CollegeManager to add the new college
 * 4. Closes the dialog window
 * 
 * @pre Dialog must be properly initialized with collegeTable populated
 * @pre All distance fields must contain valid numeric values
 * @post New college is added to the CollegeManager
 * @post Dialog is closed
 * 
 * @code{.cpp}
 * // Example: How this function is triggered
 * // (Occurs when user clicks the "Add College" button)
 * 
 * // Name entered: "Stanford University"
 * // Distances entered in table: 10.5, 25.3, 42.1, etc.
 * // The function collects this data and adds it to the CollegeManager
 * @endcode
 */
void addCol::on_addCollegeButton_clicked()
{
    QString name = ui->lineEdit->text();
    vector<double> inDistances;

    for(int i = 0; i < colleges.getNames().size(); i++)
    {
        QTableWidgetItem *item = collegeTable->item(i,1);
        QString itemText = item->text();
        double distance = itemText.toDouble();
        cout << distance << endl;
        inDistances.push_back(distance);
    }

    colleges.addCollege(name.QString::toStdString(), inDistances);
    this->close();

    /*
    //probably need to add exit line if the college wasn't added properly(IE char instead of doubles in distances)
    int row = collegeTable->rowCount();
    QTableWidgetItem* item = new QTableWidgetItem(name);
    collegeTable->insertRow(row);
    collegeTable->setItem(row, 0, item);
    //Make these columns specifically uneditable
    if(item)
    {
        item->setFlags(item->flags() & ~Qt::ItemIsEditable);
    }
    */

    for(string college : colleges.getNames())
    {
        cout << college << endl;
    }
}
