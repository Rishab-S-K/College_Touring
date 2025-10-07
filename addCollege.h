/**
 * @file addCollege.h
 * @brief Header file for the addCol dialog class used to add new colleges
 *
 * @details This file contains the declaration of the addCol dialog class,
 * which provides a user interface for adding new colleges to the system.
 * The dialog allows administrators to enter a college name and distances
 * to other colleges, then adds the new college to the CollegeManager.
 *
 * @author Rishab Senthil Kumar (code), Doug Kaplan (documentation)
 * @date 2025-03-08
 * 
 * @copyright Copyright (c) 2025 Team Grand Tour
 */

#ifndef ADDCOLLEGE_H
#define ADDCOLLEGE_H

#include "qdialog.h"
#include "ui_addCollege.h"
#include "collegeManager.h"
#include <QTableWidget>
#include <QHeaderView>

namespace Ui {
/**
 * @brief Forward declaration of the UI class for the add college dialog
 */
class addCol;
}

/**
 * @class addCol
 * @brief Dialog class for adding new colleges to the system
 * 
 * @details Provides a form for administrators to enter new college information
 * including the college name and distances to all existing colleges.
 * The dialog works with a reference to the CollegeManager to add the new
 * college data to the system.
 */
class addCol : public QDialog
{
    Q_OBJECT

public:
    /**
     * @brief Constructor for the add college dialog
     * 
     * @param[in,out] in_colleges Reference to the CollegeManager that will store the new college
     * @param[in] parent Optional parent widget
     * 
     * @pre in_colleges must be a valid CollegeManager instance with initialized data
     * @post Dialog is created and ready to accept input for a new college
     * 
     * @code{.cpp}
     * // Example: Creating an add college dialog
     * CollegeManager manager;
     * // Initialize the manager...
     * 
     * addCol* dialog = new addCol(manager);
     * dialog->show(); // Show the dialog to the user
     * @endcode
     */
    explicit addCol(CollegeManager &in_colleges,QWidget *parent = nullptr);

    /**
     * @brief Destructor
     * 
     * @post All resources owned by the dialog are properly released
     */
    ~addCol();

    /**
     * @brief Table widget to display and edit college distances
     * 
     * @details This table is populated with existing college names and allows
     * the user to enter distances from the new college to each existing college
     */
    QTableWidget *collegeTable = nullptr;

    /**
     * @brief Gets the vertical layout for adding widgets
     * 
     * @return Pointer to the vertical layout used to organize UI elements
     * 
     * @pre UI must be initialized
     * @post Returns a valid layout pointer without modifying the dialog
     */
    QVBoxLayout* getLayout() const {return ui->verticalLayout_3;}

private slots:
    /**
     * @brief Handles the add college button click event
     * 
     * @details When clicked, collects information from the UI fields,
     * creates a vector of distances, and adds the new college to the
     * CollegeManager reference. Then closes the dialog.
     * 
     * @pre Dialog must be properly initialized
     * @pre All distance fields must contain valid numeric values
     * @post New college is added to the CollegeManager if input is valid
     * @post Dialog is closed after processing
     */
    void on_addCollegeButton_clicked();

private:
    Ui::addCol *ui;    ///< Pointer to the UI elements
    /**
     * @brief Reference to the CollegeManager for adding new colleges
     * 
     * @details This reference provides access to the central college data
     * management system where new college information will be stored
     */
    CollegeManager &colleges;

};

//Copilot test

#endif // ADDCOLLEGE_H
