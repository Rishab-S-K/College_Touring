/**
 * @file addSouvenir.h
 * @brief Header file for the addSvn dialog class used to add new souvenirs
 *
 * @details This file contains the declaration of the addSvn dialog class,
 * which provides a user interface for adding new souvenirs to colleges
 * in the College Touring application. The dialog allows administrators 
 * to specify the number of souvenirs they want to add and enter details
 * for each souvenir.
 *
 * @author Rishab Senthil Kumar (code), Doug Kaplan (documentation)
 * @date 2025-03-08
 * 
 * @copyright Copyright (c) 2025 Team Grand Tour
 */
#ifndef ADDSOUVENIR_H
#define ADDSOUVENIR_H

#include "qdialog.h"
#include "ui_addSouvenir.h"
#include <QTableWidget>
#include <QHeaderView>

namespace Ui {
/**
 * @brief Forward declaration of the UI class for the add souvenir dialog
 */
class addSvn;
}

/**
 * @class addSvn
 * @brief Dialog class for adding new souvenirs to colleges in the system
 * 
 * @details Provides a form for administrators to enter new souvenir information
 * including name and price. The dialog uses a spin box to determine how many
 * souvenirs to add, and dynamically creates a table with the appropriate number
 * of rows for data entry.
 */
class addSvn : public QDialog
{
    Q_OBJECT

public:
    /**
     * @brief Constructor for the add souvenir dialog
     * 
     * @param[in] parent Optional parent widget
     * 
     * @pre Qt application must be initialized
     * @post Dialog is created with UI components ready for user input
     * 
     * @code{.cpp}
     * // Example: Creating an add souvenir dialog
     * addSvn* dialog = new addSvn();
     * dialog->show(); // Show the dialog to the user
     * @endcode
     */
    explicit addSvn(QWidget *parent = nullptr);

    /**
     * @brief Destructor
     * 
     * @post All resources owned by the dialog are properly released
     */
    ~addSvn();



private:
    Ui::addSvn *ui;    ///< Pointer to the UI elements
    QTableWidget *Table = nullptr;  ///< Table widget for entering souvenir details

private slots:
    /**
     * @brief Handles spin box value changes
     * 
     * @details When the spin box value changes, this function:
     * 1. Creates the table widget if it doesn't exist
     * 2. Configures the table with appropriate columns
     * 3. Sets the number of rows based on spin box value
     * 4. Shows or hides the table based on spin box value
     * 
     * @pre Dialog must be properly initialized
     * @post Table is shown with the correct number of rows if spin box > 0
     * @post Table is hidden if spin box = 0
     */
    void spinBoxChange();
};

#endif // ADDSOUVENIR_H
