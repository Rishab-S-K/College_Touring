/**
 * @file databaseManager.h
 * @brief Header file defining the DatabaseManager singleton class for database operations
 *
 * @details This file contains the declaration of the DatabaseManager class, which manages
 * all database operations for the College Touring application. The class implements the
 * singleton pattern to ensure a single database connection is maintained throughout the
 * application's lifecycle. It provides methods for storing and retrieving college data,
 * souvenirs, and distances between colleges using SQLite through Qt's SQL modules.
 *
 * The class manages three main tables:
 * - Colleges: Stores basic college information
 * - Souvenirs: Stores items available at each college
 * - Distances: Stores distances between colleges
 * 
 * The main idea is that you should not have to interact with this class directly.
 * The programmer should interact with the various CollegeManager database functions
 * that call these functions.
 *
 * @author Doug Kaplan / Publically available code
 * @date 2025-03-01
 *
 */
#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QtSql>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>
#include <QDebug>
#include <QVector>
#include "college.h"
#include "souvenir.h"

/**
 * @class DatabaseManager
 * @brief Singleton class managing SQLite database operations for the College Touring application
 * 
 * @details Provides centralized database access for colleges, souvenirs, and distances.
 * Implements singleton pattern to ensure single database connection throughout application.
 * Uses SQLite through Qt's SQL modules for data persistence.
 * 
 * @pre Qt SQL modules must be properly linked in the project
 * @pre Application must have write permissions in the database directory
 * 
 * @see College
 * @see Souvenir
 */

class DatabaseManager
{
public:
    /**
     * @brief Returns singleton instance of DatabaseManager
     * 
     * @return Reference to the singleton DatabaseManager instance
     * 
     * @pre None
     * @post Single instance is created on first call and returned on subsequent calls
     */
    static DatabaseManager& instance();

    /**
     * @brief Initializes database connection and creates required tables
     * 
     * @param[in] dbPath Path to SQLite database file
     * @return true if successful, false on failure
     * 
     * @pre File system must be accessible
     * @post Database file is created if not exists
     * @post All required tables are created if not exist
     */
    bool initialize(const QString& dbPath = "colleges.db");

    // Close the database
    void close();

    /**
     * @brief Saves colleges to database
     * 
     * @param[in] colleges Vector of College objects to save
     * @return true if successful, false on failure
     * 
     * @pre Database must be initialized
     * @post All existing college data is replaced with new data
     * @post Transaction is rolled back on failure
     */
    bool saveColleges(const std::vector<College>& colleges);

    /**
     * @brief Loads all colleges from database
     * 
     * @param[out] colleges Vector to be populated with College objects
     * @return true if successful, false on failure
     * 
     * @pre Database must be initialized
     * @post colleges vector is cleared and populated with database data
     */
    bool loadColleges(std::vector<College>& colleges);

    /**
     * @brief Adds new college to database
     * 
     * @param[in] college College object to add
     * @return true if successful, false on failure
     * 
     * @pre Database must be initialized
     * @pre College name must be unique
     * @post New college record is created with all souvenirs
     */
    bool addCollege(const College& college);

    /**
     * @brief Updates existing college in database
     * 
     * @param[in] college College object with updated data
     * @return true if successful, false on failure
     * 
     * @pre Database must be initialized
     * @pre College must exist in database
     * @post College data and souvenirs are updated
     */
    bool updateCollege(const College& college);

    /**
     * @brief Removes college from database
     * 
     * @param[in] collegeName Name of college to remove
     * @return true if successful, false on failure
     * 
     * @pre Database must be initialized
     * @pre College must exist in database
     * @post College and all related data are removed
     */
    bool removeCollege(const std::string& collegeName);

    /**
     * @brief Saves distance matrix to database
     * 
     * @param[in] collegeNames Vector of college names
     * @param[in] distances 2D vector of distances between colleges
     * @return true if successful, false on failure
     * 
     * @pre Database must be initialized
     * @pre collegeNames size must match distances dimensions
     * @post Distance data is updated in database
     */
    bool saveDistances(const std::vector<std::string>& collegeNames,
                      const std::vector<std::vector<double>>& distances);

    /**
     * @brief Loads distance matrix from database
     * 
     * @param[out] collegeNames Vector to store college names
     * @param[out] distances 2D vector to store distances
     * @return true if successful, false on failure
     * 
     * @pre Database must be initialized
     * @post Vectors are cleared and populated with database data
     */
    bool loadDistances(std::vector<std::string>& collegeNames,
                      std::vector<std::vector<double>>& distances);

    // Check if the database exists and is valid
    bool isValid() const;


private:
    /**
     * @brief Private constructor for singleton pattern
     * 
     * @pre None
     * @post DatabaseManager instance is created without database connection
     */
    DatabaseManager();

    // Prevent copying
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    /**
     * @brief Creates all required database tables
     * 
     * @return true if successful, false if any table creation fails
     * 
     * @pre Database connection must be open
     * @post All required tables exist in database
     */
    bool createTables();
    
    /**
     * @brief Creates the colleges table in the database
     * 
     * @details Creates a table to store basic college information including:
     * - id (PRIMARY KEY)
     * - name (UNIQUE)
     * 
     * @return true if table was created successfully, false on failure
     * 
     * @pre Database connection must be open
     * @post Colleges table exists in database if it didn't already
     */
    bool createCollegesTable();
    
    /**
     * @brief Creates the souvenirs table in the database
     * 
     * @details Creates a table to store souvenir information including:
     * - id (PRIMARY KEY)
     * - college_id (FOREIGN KEY)
     * - name
     * - cost
     * - quantity
     * 
     * @return true if table was created successfully, false on failure
     * 
     * @pre Database connection must be open
     * @pre Colleges table must exist
     * @post Souvenirs table exists in database if it didn't already
     */
    bool createSouvenirsTable();
    
    /**
     * @brief Creates the distances table in the database
     * 
     * @details Creates a table to store distances between colleges including:
     * - from_college_id (FOREIGN KEY)
     * - to_college_id (FOREIGN KEY)
     * - distance
     * 
     * @return true if table was created successfully, false on failure
     * 
     * @pre Database connection must be open
     * @pre Colleges table must exist
     * @post Distances table exists in database if it didn't already
     */
    bool createDistancesTable();

    // Database connection
    QSqlDatabase db;
};

#endif // DATABASEMANAGER_H
