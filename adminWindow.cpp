/**
 * @file adminWindow.cpp
 * @brief Implementation of the Administrator Window interface
 *
 * @details This file contains the implementation of the adminwindow class,
 * providing functionality for administrative operations such as adding,
 * updating, and removing colleges and souvenirs in the College Touring
 * application. The implementation handles user authentication and provides
 * interfaces for data management.
 * 
 * The adminWindow acts as an intermediary between the user interface and the
 * underlying data management classes (CollegeManager, College, and Souvenir).
 * It processes UI events, delegates data operations to the appropriate manager
 * classes, and updates the display to reflect changes in the data model.
 *
 * @see CollegeManager - Manages college data and operations
 * @see College - Represents individual colleges with their properties
 * @see Souvenir - Represents items available at colleges
 * @see addCol - Dialog for adding new colleges
 * @see addSvn - Dialog for adding new souvenirs
 *
 * @author Rishab Senthil Kumar (code), Doug Kaplan (documentation)
 * @date 2025-03-08
 * 
 * @copyright Copyright (c) 2025 Team Grand Tour
 */
#include "adminWindow.h"
#include <QStringList>
#include <QTreeWidget>
#include "mainWindow.h"

/**
 * @brief Constructor for the admin window
 * 
 * @details Initializes the UI, creates a login dialog, and connects signals
 * to handle successful authentication. The login dialog is displayed
 * immediately, requiring authentication before proceeding.
 * 
 * The constructor establishes a connection to the login dialog's correctLogin
 * signal, which triggers the loginSuccess slot when authentication succeeds.
 * The CollegeManager reference is stored as a member variable for later use
 * in college management operations.
 * 
 * @param[in,out] in_colleges Reference to the CollegeManager containing all college data
 * @param[in] parent Optional parent widget
 * 
 * @pre in_colleges must be a valid CollegeManager with initialized data
 * @post Admin login dialog is displayed
 * @post UI is initialized and ready for interaction if login is successful
 * 
 * @see login - Handles authentication
 * @see loginSuccess - Slot called when authentication succeeds
 */
adminwindow::adminwindow(CollegeManager &in_colleges, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::adminwindow)
    , colleges(in_colleges)
{
    ui->setupUi(this);

    login L;

    connect(&L, &login::correctLogin, this, &adminwindow::loginSuccess);
    connect(ui->exitToMainButton, &QPushButton::clicked, this, &adminwindow::on_goBackToMainButton_clicked);

    L.exec();

    on_updateButton_clicked();
}

/**
 * @brief Destructor for the admin window
 * 
 * @details Properly releases UI resources to prevent memory leaks.
 * Deletes the UI pointer, which releases all UI elements created
 * through the UI designer. Any dynamically created dialogs with
 * the Qt::WA_DeleteOnClose attribute will clean themselves up when closed.
 * 
 * @post All UI resources are released
 */
adminwindow::~adminwindow()
{
    delete ui;
}

/**
 * @brief Slot called when login is successful
 * 
 * @details Sets the isLoggedIn flag to true when the login dialog
 * signals successful authentication. This method is connected to
 * the login dialog's correctLogin signal in the constructor.
 * 
 * The isLoggedIn flag is used by the checkLogin method to determine
 * if the user has successfully authenticated and can access the
 * administrative features.
 * 
 * @pre Login dialog must have emitted the correctLogin signal
 * @post isLoggedIn is set to true
 * 
 * @see login - Class that emits the correctLogin signal
 * @see checkLogin - Method that uses the isLoggedIn flag
 */
void adminwindow::loginSuccess()
{
    isLoggedIn = true;
}

/**
 * @brief Checks if the user successfully logged in
 * 
 * @details Returns the current value of the isLoggedIn flag, which
 * indicates whether the user has successfully authenticated through
 * the login dialog. This method is typically called by the main
 * application after creating the admin window to determine whether
 * to display it.
 * 
 * @return true if login was successful, false otherwise
 * 
 * @pre Login dialog must have been presented to the user
 * @post Returns the login status without modifying it
 * 
 * @see loginSuccess - Sets the isLoggedIn flag
 */
bool adminwindow::checkLogin()
{
    return isLoggedIn;
}

/**
 * @brief Handles the "Add Souvenir" button click
 * 
 * @details Creates and displays the add souvenir dialog when the button is clicked.
 * If the dialog is already open, brings it to the foreground. The dialog is
 * configured to clean up after itself when closed.
 * 
 * This implementation uses the following pattern:
 * 1. Check if a dialog instance already exists
 * 2. If not, create a new one with proper parent-child relationship
 * 3. Configure the dialog to delete itself when closed (Qt::WA_DeleteOnClose)
 * 4. Connect to the dialog's destroyed signal to reset the pointer
 * 5. Show the dialog (or bring to foreground if already visible)
 * 
 * While this function creates the dialog, the actual souvenir addition is handled
 * within the addSvn dialog itself, which would typically interact with the
 * CollegeManager to add souvenirs to specific colleges.
 * 
 * @pre UI must be initialized and user must be logged in
 * @post Add souvenir dialog is displayed
 * 
 * @see addSvn - Dialog for adding souvenirs
 * @see Souvenir - Class representing souvenir items
 * 
 * @code{.cpp}
 * // This function is triggered when the "Add Souvenir" button is clicked
 * // It creates the dialog if it doesn't exist or shows it if it does
 * @endcode
 */
void adminwindow::on_souvenirButton_clicked()
{
    if(Svn == nullptr)
    {
        Svn = new addSvn(this);
        Svn->setAttribute(Qt::WA_DeleteOnClose); //object on heap gets deleted so new windows may pop up
        //this line of code attaches a signal to Svn and when destroyed, it sets Svn to nullptr for the next load
        connect(Svn, &QWidget::destroyed, this, [=]() { Svn = nullptr; });
    }


    Svn->show();


}

/**
 * @brief Handles the "Add College" button click
 * 
 * @details Creates and displays the add college dialog when the button is clicked.
 * Configures a table with existing college names and provides editable cells
 * for entering distances. The dialog is set to clean up after itself when closed.
 * 
 * This function performs the following steps:
 * 1. Creates the dialog if it doesn't exist
 * 2. Creates a table widget for entering distance information
 * 3. Populates the table with existing college names from the CollegeManager
 * 4. Makes the college name column non-editable while allowing distance entry
 * 5. Shows the dialog to the user
 * 
 * The addCol dialog uses a reference to the CollegeManager to add the new college
 * when the user submits the form. The CollegeManager handles updating all relevant
 * data structures and database entries.
 * 
 * @pre UI must be initialized and user must be logged in
 * @pre CollegeManager must be properly initialized
 * @post Add college dialog is displayed with a table of existing colleges
 * 
 * @see addCol - Dialog for adding colleges
 * @see College - Class representing colleges
 * @see CollegeManager - Manages college data
 * @see CollegeManager::getNames - Provides list of existing colleges
 * 
 * @code{.cpp}
 * // This function is triggered when the "Add College" button is clicked
 * // It creates a table showing existing colleges and allows entry of distances
 * @endcode
 */
void adminwindow::on_collegeButton_clicked()
{
    QStringList labels;
    labels << "College" << "Distance from";
    if(Col == nullptr)
    {
        Col = new addCol(colleges, this);
        Col->setAttribute(Qt::WA_DeleteOnClose); //object on heap gets deleted so new windows may pop up
        //this line of code attaches a signal to Svn and when destroyed, it sets Svn to nullptr for the next load
        connect(Col, &QWidget::destroyed, this, [=]() { Col = nullptr; });
    }


    Col->collegeTable = new QTableWidget;

    if(!colleges.getNames().empty())
    {
        Col->getLayout()->addWidget(Col->collegeTable);
        Col->collegeTable->setColumnCount(2);
        Col->collegeTable->setHorizontalHeaderLabels(labels);
        Col->collegeTable->horizontalHeader()->setStretchLastSection(true);

        for(string college : colleges.getNames())
        {
            int row = Col->collegeTable->rowCount();
            QTableWidgetItem* item = new QTableWidgetItem(QString::fromStdString(college));
            Col->collegeTable->insertRow(row);
            Col->collegeTable->setItem(row, 0, item);
            //Make these columns specifically uneditable
            if(item)
            {
                item->setFlags(item->flags() & ~Qt::ItemIsEditable);
            }
        }

        Col->collegeTable->resizeColumnToContents(0);
    }

    Col->show();

}

/**
 * @brief Handles the "Update" button click
 * 
 * @details Refreshes the UI to display the current state of all colleges and distances.
 * For each college, creates a table showing distances to all other colleges.
 * Also updates the removal dropdown with current college names.
 * 
 * This function performs the following operations:
 * 1. Clears existing widgets using clearLayout()
 * 2. Retrieves current college names and distance matrix from the CollegeManager
 * 3. For each college, creates a table showing distances to all other colleges
 * 4. Configures tables with appropriate headers and formatting
 * 5. Sets tables to be non-editable (read-only)
 * 6. Updates the comboBox_3 dropdown with current college names for removal
 * 7. Outputs distance information to the console for debugging
 * 
 * This method provides a visual representation of the distance matrix stored in
 * the CollegeManager, allowing administrators to see the current state of the system.
 * 
 * @pre UI must be initialized and user must be logged in
 * @pre CollegeManager must be properly initialized
 * @post UI is updated with current college and distance information
 * 
 * @see CollegeManager::getNames - Provides list of college names
 * @see CollegeManager::getDist - Provides distance matrix
 * @see clearLayout - Removes existing widgets before updating
 * 
 * @code{.cpp}
 * // This function is triggered when the "Update" button is clicked
 * // It refreshes all distance tables with current data
 * @endcode
 */
void adminwindow::on_updateButton_clicked()
{
    clearLayout();
    vector<string> names = colleges.getNames();
    vector<vector<double>> distances = colleges.getDist();

    vector<vector<double>> dist = colleges.getDist();

    for(int i = 0; i<colleges.getNames().size(); i++)
    {

        QStringList labels;
        string in = "Distance from " + names[i];
        labels << "College" << QString::fromStdString(in);
        QTableWidget* Table = new QTableWidget;
        ui->verticalLayout_2->addWidget(Table);

        Table->setColumnCount(2);
        Table->setHorizontalHeaderLabels(labels);
        //Table->horizontalHeader()->setStretchLastSection(true);

        //sets entire table to be non-editable
        Table->setEditTriggers(QAbstractItemView::NoEditTriggers);
        for(int j = 0; j < colleges.getNames().size(); j++)
        {

            int row = Table->rowCount();
            QTableWidgetItem* itemName = new QTableWidgetItem(QString::fromStdString(names[j]));
            Table->insertRow(row);
            Table->setItem(row, 0, itemName);

            QTableWidgetItem* itemDist = new QTableWidgetItem(QString::number(distances[i][j]));
            cout << distances[i][j];
            Table->setItem(row, 1, itemDist);

        }
        Table->horizontalHeader()->setMinimumSectionSize(350);
        Table->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

        ui->comboBox->blockSignals(true);
        ui->collegeNameCb->blockSignals(true);
        ui->colNameCb->blockSignals(true);
        QStringList namesList;
        ui->comboBox_3->clear();
        ui->comboBox->clear();
        ui->collegeNameCb->clear();
        ui->colNameCb->clear();
        for (string name: colleges.getNames())
        {
            cout << name << endl;
            namesList << QString::fromStdString(name);
        }
        ui->comboBox_3->addItems(namesList);
        ui->comboBox->addItems(namesList);
        ui->collegeNameCb->addItems(namesList);
        ui->colNameCb->addItems(namesList);


    }


    for(int i = 0; i < colleges.getNames().size(); i++)
    {
        for(int j = 0; j < colleges.getNames().size(); j++)
        {
            cout << colleges.getDist()[i][j] << endl;
        }
    }


    ui->comboBox->insertItem(0, "Choose a College");
    ui->collegeNameCb->insertItem(0, "Choose a College");
    ui->colNameCb->insertItem(0, "Choose a College");
    ui->comboBox->setCurrentIndex(0);
    ui->collegeNameCb->setCurrentIndex(0);
    ui->colNameCb->setCurrentIndex(0);
    ui->comboBox->blockSignals(false);
    ui->collegeNameCb->blockSignals(false);
    ui->colNameCb->blockSignals(false);


    clearLayout(ui->treeLayout);

    QTreeWidget* souvenirDisplay = new QTreeWidget();


    souvenirDisplay->setHeaderHidden(true);

    for (const auto& college : colleges.getListOfColleges())
    {
        QString colName = QString::fromStdString(college.getCollegeName());
        QTreeWidgetItem* col = new QTreeWidgetItem(souvenirDisplay);
        col->setText(0, colName); // Set the root node as the college name

        // Get souvenirs for this college
        list<Souvenir> svnList = college.getSouvenirs();

        for (const auto& svn : svnList)
        {
            QString svnName = QString::fromStdString(svn.getName());
            QString svnPrice = QString::number(svn.getCost(), 'f', 2); // Format price to 2 decimal places

            // Create child node for souvenir
            QTreeWidgetItem* name = new QTreeWidgetItem(col);
            name->setText(0, svnName);

            // Create child node for price under souvenir
            QTreeWidgetItem* price = new QTreeWidgetItem(name);
            price->setText(0, "$" + svnPrice);
        }
    }

    souvenirDisplay->expandAll();

    ui->treeLayout->addWidget(souvenirDisplay);
}

/**
 * @brief Handles the "Remove College" button click
 * 
 * @details Removes the college currently selected in the dropdown menu
 * and refreshes the UI to reflect the change.
 * 
 * This function performs the following steps:
 * 1. Gets the index of the selected college from comboBox_3
 * 2. Calls the CollegeManager::removeCollege method to remove the college
 * 3. Calls on_updateButton_clicked to refresh the UI with updated data
 * 
 * When a college is removed, the CollegeManager handles updating all associated
 * data structures, including:
 * - Removing the college from the list of colleges
 * - Updating the distance matrix by removing the corresponding row and column
 * - Removing all souvenirs associated with the college
 * - Updating the database to reflect the changes
 * 
 * @pre UI must be initialized and user must be logged in
 * @pre A college must be selected in the dropdown
 * @post Selected college is removed from the system
 * @post UI is updated to reflect the change
 * 
 * @see CollegeManager::removeCollege - Removes the college from the system
 * @see on_updateButton_clicked - Updates the UI after removal
 * 
 * @code{.cpp}
 * // This function is triggered when the "Remove" button is clicked
 * // It removes the selected college and updates the display
 * @endcode
 */
void adminwindow::on_removeButton_clicked()
{
    // Get the location of the college from the removal box
    int index = ui->comboBox_3->currentIndex();

    // call the removal function from collegeManager class
    colleges.removeCollege(index);

    // call the update() function
    on_updateButton_clicked();

    colleges.saveToDatabase();

}

/**
 * @brief Clears all widgets from the layout
 * 
 * @details Removes and properly deletes all widgets from the main layout
 * to prevent memory leaks when refreshing the UI.
 * 
 * This function handles proper cleanup of the layout items and widgets:
 * 1. Retrieves the vertical layout where college tables are displayed
 * 2. Iteratively removes all layout items
 * 3. For items with associated widgets, schedules them for deletion
 * 4. Deletes the layout items themselves
 * 
 * This method is particularly important before rebuilding the UI with
 * updated college data, as it prevents memory leaks and ensures that
 * old widgets are properly removed before new ones are added.
 * 
 * @pre UI must be initialized
 * @post All widgets are removed from the specified layout
 * 
 * @see on_updateButton_clicked - Uses clearLayout before rebuilding UI
 * 
 * @code{.cpp}
 * // Example: Clearing the layout before adding new widgets
 * clearLayout();
 * // Now add new widgets...
 * @endcode
 */
void adminwindow::clearLayout()
{
    QLayout* layout = ui->verticalLayout_2;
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


void adminwindow::clearLayout(QLayout* layout)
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

void adminwindow::on_editSouvenirButton_clicked()
{
    if(ui->collegeNameCb->currentText() == "Choose a College")
    {
        return;
    }

    bool ok_double;
    double Price;




    string CollegeName = ui->collegeNameCb->currentText().toStdString();
    string Souvenir = ui->souvenirCb->currentText().toStdString();

    ui->changePriceTextBox->text().toDouble(&ok_double);

    if (ok_double) {
        Price = ui->changePriceTextBox->text().toDouble();
        colleges.getCollege(CollegeName)->findSouvenir(Souvenir)->setCost(Price);
    } else {
        qDebug() << "Invalid Input";
    }




    colleges.saveToDatabase();

    ui->souvenirCb->clear();

    on_updateButton_clicked();

    ui->changePriceTextBox->clear();
}

void adminwindow::on_addFileColButton_clicked()
{
    string FileName = ui->inputTxtLineEdit->text().toStdString();

    // collegeData.initializeDistances(collegeData.getFilePath("input", "inputDistancesAdditional.txt")); //pulls from /input/inputDistancesAdditional.txt


    colleges.initializeDistances(colleges.getFilePath("input" , FileName));

    // call the update() function
    on_updateButton_clicked();

}


void adminwindow::on_comboBox_currentTextChanged()
{
    ui->comboBox_2->blockSignals(true);
    ui->comboBox_2->clear();

    list<Souvenir> Souvenirs = colleges.getCollege(ui->comboBox->currentText().toStdString())->getSouvenirs();

    for(Souvenir svn : Souvenirs)
    {
        ui->comboBox_2->addItem(QString::fromStdString(svn.getName()));
    }

    ui->comboBox_2->blockSignals(false);
}

void adminwindow::on_collegeNameCb_currentTextChanged()
{
    ui->souvenirCb->blockSignals(true);
    ui->souvenirCb->clear();

    list<Souvenir> Souvenirs = colleges.getCollege(ui->collegeNameCb->currentText().toStdString())->getSouvenirs();

    for(Souvenir svn : Souvenirs)
    {
        ui->souvenirCb->addItem(QString::fromStdString(svn.getName()));
    }

    ui->souvenirCb->blockSignals(false);
}


void adminwindow::on_removeSouvenirButton_clicked()
{
    if(ui->comboBox->currentText() == "Choose a College")
    {
        return;
    }
    string CollegeName = ui->comboBox->currentText().toStdString();
    string Souvenir = ui->comboBox_2->currentText().toStdString();


    colleges.getCollege(CollegeName)->removeSouvenir(Souvenir);

    colleges.saveToDatabase();

    ui->comboBox_2->clear();

    on_updateButton_clicked();
}

void adminwindow::on_addSouvenirButton_clicked()
{
    if(ui->colNameCb->currentText() == "Choose a College")
    {
        return;
    }

    string CollegeName = ui->colNameCb->currentText().toStdString();
    string Souvenir = ui->svnNameTextBox->text().toStdString();
    double SouvenirPrice = ui->svnPriceTextBox->text().toDouble();


    colleges.getCollege(CollegeName)->addSouvenir(Souvenir, SouvenirPrice);

    colleges.saveToDatabase();

    ui->colNameCb->clear();

    ui->svnNameTextBox->clear();
    ui->svnPriceTextBox->clear();

    on_updateButton_clicked();
}

void adminwindow::on_goBackToMainButton_clicked()
{
    this->close();  // Close the summary screen

    // Create and show the main window
    MainWindow *mainWindow = new MainWindow(colleges);
    mainWindow->show();
}
