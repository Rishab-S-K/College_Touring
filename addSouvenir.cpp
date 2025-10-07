/**
 * @file addSouvenir.cpp
 * @brief Implementation of the addSvn dialog class for adding new souvenirs
 *
 * @details This file implements the functionality for the addSvn dialog,
 * which provides a user interface for adding new souvenirs to colleges
 * in the system. The implementation handles creating and configuring
 * a dynamic table for souvenir data entry.
 *
 * @author Rishab Senthil Kumar (code), Doug Kaplan (documentation)
 * @date 2025-03-08
 * 
 * @copyright Copyright (c) 2025 Team Grand Tour
 */
#include "addSouvenir.h"
#include <QDebug>

/**
 * @brief Constructor for the addSvn dialog
 * 
 * @details Initializes the dialog UI and sets up connections between UI elements
 * and their corresponding event handlers. Specifically connects the spinBox
 * value change signal to the spinBoxChange slot.
 * 
 * @param[in] parent Optional parent widget
 * 
 * @pre Qt application must be initialized
 * @post Dialog is created with UI components ready for user input
 */
addSvn::addSvn(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::addSvn)
{
    ui->setupUi(this);

    connect(
        ui->spinBox, &QSpinBox::valueChanged,
        this, &addSvn::spinBoxChange);
}

/**
 * @brief Destructor for the addSvn dialog
 * 
 * @details Properly releases UI resources to prevent memory leaks
 * 
 * @post All UI resources are released
 */
addSvn::~addSvn()
{
    delete ui;
}

/**
 * @brief Handles changes to the spin box value
 * 
 * @details This function dynamically creates and configures a table widget
 * based on the current spin box value:
 * 1. If spin box > 0:
 *    a. If table doesn't exist, creates a new table with 2 columns
 *    b. Configures column headers as "Souvenir Name" and "Price"
 *    c. Sets the row count to match the spin box value
 *    d. Shows the table
 * 2. If spin box = 0:
 *    a. Hides the table
 * 
 * @pre Dialog must be properly initialized
 * @post Table is shown with the correct number of rows if spin box > 0
 * @post Table is hidden if spin box = 0
 * 
 * @code{.cpp}
 * // This function is triggered automatically when the user
 * // changes the spin box value in the UI
 * // e.g., when changing from 0 to 3 souvenirs:
 * // - A table with 3 rows will be created and displayed
 * // - Each row will have cells for entering a name and price
 * @endcode
 */
void addSvn::spinBoxChange()
{
    if(ui->spinBox->value() > 0)
    {
        if(!Table)
        {
            Table = new QTableWidget;
            Table->setColumnCount(2);

            QStringList Labels;
            Labels << "Souvenir Name" << "Price";
            Table->setHorizontalHeaderLabels(Labels);
            Table->horizontalHeader()->setStretchLastSection(true);
        }
        ui->tableLayout->addWidget(Table);
        Table->setRowCount(ui->spinBox->value());
        //qDebug() << Table->rowCount();
        Table->show();
    }
    else
    {
        Table->hide();
    }

}

