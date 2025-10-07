/**
 * @file databaseManager.cpp
 * @brief Implementation of the DatabaseManager singleton class
 *
 * @details This file implements the DatabaseManager class methods for managing
 * college tour data persistence using SQLite. Key features include:
 * - Database connection management
 * - CRUD operations for colleges and souvenirs
 * - Distance matrix storage and retrieval
 * - Transaction handling for data integrity
 * 
 * The implementation uses Qt's SQL modules (QSqlDatabase, QSqlQuery) for
 * database operations. All operations are protected against SQL injection
 * through the use of prepared statements.
 * 
 * @details Database schema and implementation details:
 * ```sql
 * -- Colleges table stores basic institution information
 * Colleges(id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT UNIQUE NOT NULL)
 * 
 * -- Souvenirs table stores items available at each college with prices
 * Souvenirs(
 *   id INTEGER PRIMARY KEY AUTOINCREMENT, 
 *   college_id INTEGER NOT NULL, 
 *   name TEXT NOT NULL, 
 *   cost REAL NOT NULL,
 *   quantity INTEGER NOT NULL DEFAULT 0,
 *   FOREIGN KEY (college_id) REFERENCES Colleges(id),
 *   UNIQUE(college_id, name)
 * )
 * 
 * -- Distances table stores the distance matrix between colleges
 * Distances(
 *   from_college_id INTEGER NOT NULL,
 *   to_college_id INTEGER NOT NULL,
 *   distance REAL NOT NULL,
 *   PRIMARY KEY (from_college_id, to_college_id),
 *   FOREIGN KEY (from_college_id) REFERENCES Colleges(id),
 *   FOREIGN KEY (to_college_id) REFERENCES Colleges(id)
 * )
 * ```
 *
 * @see databaseManager.h
 * @author Doug Kaplan / Publically available code
 * @date 2025-03-01
 */

#include "databaseManager.h"

DatabaseManager::DatabaseManager()
{
}

DatabaseManager& DatabaseManager::instance()
{
    static DatabaseManager instance;
    return instance;
}

/**
 * @brief Implementation of database initialization
 * 
 * @details Connection workflow:
 * 1. Register QSQLITE driver
 * 2. Configure connection with database path
 * 3. Open database connection
 * 4. Create schema if not exists
 * 
 * @code
 * // Initialize database
 * if (!DatabaseManager::instance().initialize("custom_path.db")) {
 *     qDebug() << "Database initialization failed";
 *     return false;
 * }
 * @endcode
 */
bool DatabaseManager::initialize(const QString& dbPath)
{
    // Set up the database connection
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(dbPath);

    // Open the database
    if (!db.open()) {
        qDebug() << "Error opening database:" << db.lastError().text();
        return false;
    }

    // Create tables if they don't exist
    if (!createTables()) {
        qDebug() << "Error creating tables";
        return false;
    }

    return true;
}

void DatabaseManager::close()
{
    if (db.isOpen()) {
        db.close();
    }
}

bool DatabaseManager::isValid() const
{
    return db.isOpen();
}

bool DatabaseManager::createTables()
{
    // Create all tables
    return createCollegesTable() &&
           createSouvenirsTable() &&
           createDistancesTable();
}

bool DatabaseManager::createCollegesTable()
{
    QSqlQuery query;
    return query.exec(
        "CREATE TABLE IF NOT EXISTS Colleges ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "name TEXT UNIQUE NOT NULL"
        ")"
        );
}

bool DatabaseManager::createSouvenirsTable()
{
    QSqlQuery query;
    return query.exec(
        "CREATE TABLE IF NOT EXISTS Souvenirs ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "college_id INTEGER NOT NULL, "
        "name TEXT NOT NULL, "
        "cost REAL NOT NULL, "
        "quantity INTEGER NOT NULL DEFAULT 0, "
        "FOREIGN KEY (college_id) REFERENCES Colleges(id), "
        "UNIQUE(college_id, name)"
        ")"
        );
}

bool DatabaseManager::createDistancesTable()
{
    QSqlQuery query;
    return query.exec(
        "CREATE TABLE IF NOT EXISTS Distances ("
        "from_college_id INTEGER NOT NULL, "
        "to_college_id INTEGER NOT NULL, "
        "distance REAL NOT NULL, "
        "PRIMARY KEY (from_college_id, to_college_id), "
        "FOREIGN KEY (from_college_id) REFERENCES Colleges(id), "
        "FOREIGN KEY (to_college_id) REFERENCES Colleges(id)"
        ")"
        );
}

/**
 * @brief Implementation of college data saving
 * 
 * @details Transaction workflow:
 * 1. Start atomic transaction
 * 2. Clear existing souvenirs (child records)
 * 3. Clear existing colleges (parent records)
 * 4. Insert each college and get its new ID
 * 5. Insert associated souvenirs with college_id reference
 * 6. Commit transaction on success, rollback on failure
 * 
 * Example SQL:
 * ```sql
 * BEGIN TRANSACTION;
 * DELETE FROM Souvenirs;
 * DELETE FROM Colleges;
 * INSERT INTO Colleges (name) VALUES ('MIT');
 * -- Get last insert ID
 * INSERT INTO Souvenirs (college_id, name, cost, quantity) VALUES (1, 'T-Shirt', 19.99, 0);
 * COMMIT;
 * ```
 * 
 * Error handling:
 * - All SQL errors are logged to qDebug
 * - On any error, entire transaction is rolled back
 */
bool DatabaseManager::saveColleges(const std::vector<College>& colleges)
{
    if (!db.isOpen()) return false;

    // Begin transaction for better performance
    db.transaction();

    QSqlQuery query;
    bool success = true;

    // Clear existing souvenirs
    if (!query.exec("DELETE FROM Souvenirs")) {
        qDebug() << "Error clearing souvenirs:" << query.lastError().text();
        db.rollback();
        return false;
    }

    // Clear existing colleges
    if (!query.exec("DELETE FROM Colleges")) {
        qDebug() << "Error clearing colleges:" << query.lastError().text();
        db.rollback();
        return false;
    }

    // Insert colleges and souvenirs
for (const College& college : colleges) {
    // Try to get existing college ID
    QSqlQuery findQuery;
    findQuery.prepare("SELECT id FROM Colleges WHERE name = :name");
    findQuery.bindValue(":name", QString::fromStdString(college.getCollegeName()));
    
    int collegeId;
    if (findQuery.exec() && findQuery.next()) {
        // College exists, get its ID
        collegeId = findQuery.value(0).toInt();
        
        // Clear existing souvenirs for this college
        QSqlQuery clearQuery;
        clearQuery.prepare("DELETE FROM Souvenirs WHERE college_id = :id");
        clearQuery.bindValue(":id", collegeId);
        
        if (!clearQuery.exec()) {
            qDebug() << "Error clearing souvenirs for existing college:" << clearQuery.lastError().text();
            success = false;
            break;
        }
    } else {
        // College doesn't exist, insert it
        QSqlQuery insertQuery;
        insertQuery.prepare("INSERT INTO Colleges (name) VALUES (:name)");
        insertQuery.bindValue(":name", QString::fromStdString(college.getCollegeName()));
        
        if (!insertQuery.exec()) {
            qDebug() << "Error inserting college:" << insertQuery.lastError().text();
            success = false;
            break;
        }
        collegeId = insertQuery.lastInsertId().toInt();
    }

    // Insert souvenirs for this college
    std::list<Souvenir> souvenirs = college.getSouvenirs();
    for (const Souvenir& souvenir : souvenirs) {
        QSqlQuery souvenirQuery;
        souvenirQuery.prepare("INSERT INTO Souvenirs (college_id, name, cost, quantity) "
                      "VALUES (:college_id, :name, :cost, :quantity)");
        souvenirQuery.bindValue(":college_id", collegeId);
        souvenirQuery.bindValue(":name", QString::fromStdString(souvenir.getName()));
        souvenirQuery.bindValue(":cost", souvenir.getCost());
        souvenirQuery.bindValue(":quantity", souvenir.getQuantity());

        if (!souvenirQuery.exec()) {
            qDebug() << "Error inserting souvenir:" << souvenirQuery.lastError().text();
            success = false;
            break;
        }
    }

    if (!success) break;
}

    // Commit or rollback transaction
    if (success) {
        db.commit();
    } else {
        db.rollback();
    }
    return success;
}

/**
 * @brief Implementation of college data loading
 * 
 * @details Query workflow:
 * 1. Clear output vector
 * 2. Get all colleges sorted by name
 * 3. For each college:
 *    - Create College object
 *    - Query for associated souvenirs
 *    - Add each souvenir to college
 *    - Set quantity for each souvenir
 * 
 * Example SQL:
 * ```sql
 * SELECT id, name FROM Colleges ORDER BY name;
 * SELECT name, cost, quantity FROM Souvenirs WHERE college_id = ?;
 * ```
 * 
 * Optimization:
 * - Could be improved with a JOIN query instead of separate queries
 * - Current implementation favors code simplicity over performance
 */
bool DatabaseManager::loadColleges(std::vector<College>& colleges) {
    if (!db.isOpen()) return false;
    colleges.clear();
    bool success = true; // Track success

    QSqlQuery collegeQuery("SELECT id, name FROM Colleges ORDER BY name");
    if (!collegeQuery.exec()) { // Error check for college query
        qDebug() << "Error loading colleges:" << collegeQuery.lastError().text();
        return false; // Early return on error
    }

    while (collegeQuery.next()) {
        int collegeId = collegeQuery.value(0).toInt();
        std::string collegeName = collegeQuery.value(1).toString().toStdString();

        College college;
        college.setCollegeName(collegeName);

        QSqlQuery souvenirQuery;
        souvenirQuery.prepare("SELECT name, cost, quantity FROM Souvenirs WHERE college_id = :id");
        souvenirQuery.bindValue(":id", collegeId);
        if (!souvenirQuery.exec()) {
            qDebug() << "Error loading souvenirs for college ID " << collegeId << ":" << souvenirQuery.lastError().text();
            success = false;
            break;
        }

        while (souvenirQuery.next()) {
            std::string name = souvenirQuery.value(0).toString().toStdString();
            double cost = souvenirQuery.value(1).toDouble();
            int quantity = souvenirQuery.value(2).toInt();

            college.addSouvenir(name, cost); // Add souvenir (assuming it returns void)

            // Now find the souvenir we just added and set the quantity
            auto souvenirIter = college.findSouvenir(name);
            if (souvenirIter != college.getSouvenirs().end()) {
                souvenirIter->setQuantity(quantity); // Set quantity
            } else {
                qDebug() << "Error: Souvenir '" << name << "' not found after adding to college '" << collegeName << "'";
                success = false; // Indicate error if souvenir not found immediately after adding.
                break; // Stop loading souvenirs for this college.
            }
        }
        if (!success) break; // If souvenir loading failed for any college, stop loading colleges.
        colleges.emplace_back(college);
    }
    return success;
}

/**
 * @brief Implementation of distance matrix storage
 * 
 * @details Transaction workflow:
 * 1. Start transaction
 * 2. Clear existing distance records
 * 3. For each college pair with non-zero distance:
 *    - Use subquery to get college IDs by name
 *    - Insert distance between those colleges
 * 4. Commit transaction on success, rollback on failure
 * 
 * Example SQL:
 * ```sql
 * BEGIN TRANSACTION;
 * DELETE FROM Distances;
 * 
 * INSERT INTO Distances (from_college_id, to_college_id, distance)
 * SELECT c1.id, c2.id, 42.5
 * FROM Colleges c1, Colleges c2
 * WHERE c1.name = 'MIT' AND c2.name = 'Stanford';
 * 
 * COMMIT;
 * ```
 * 
 * Optimization:
 * - Uses subquery to avoid multiple SELECT queries
 * - Only stores non-zero distances to save space
 */
bool DatabaseManager::saveDistances(const std::vector<std::string> &collegeNames,
                                    const std::vector<std::vector<double>> &distances)
{
    if (!db.isOpen())
        return false;
    if (collegeNames.size() != distances.size())
        return false;

    db.transaction();
    QSqlQuery query;
    bool success = true;

    // Clear existing distances
    if (!query.exec("DELETE FROM Distances"))
    {
        qDebug() << "Error clearing distances:" << query.lastError().text();
        db.rollback();
        return false;
    }

    // Get college IDs
    for (size_t i = 0; i < collegeNames.size(); i++)
    {
        for (size_t j = 0; j < collegeNames.size(); j++)
        {
            if (i != j && distances[i][j] > 0)
            { // Only save non-zero distances
                QSqlQuery insertQuery;
                insertQuery.prepare("INSERT INTO Distances (from_college_id, to_college_id, distance) "
                                    "SELECT c1.id, c2.id, :distance "
                                    "FROM Colleges c1, Colleges c2 "
                                    "WHERE c1.name = :from_name AND c2.name = :to_name");

                insertQuery.bindValue(":distance", distances[i][j]);
                insertQuery.bindValue(":from_name", QString::fromStdString(collegeNames[i]));
                insertQuery.bindValue(":to_name", QString::fromStdString(collegeNames[j]));

                if (!insertQuery.exec())
                {
                    qDebug() << "Error inserting distance:" << insertQuery.lastError().text();
                    success = false;
                    break;
                }
            }
        }
        if (!success)
            break;
    }

    if (success)
    {
        db.commit();
    }
    else
    {
        db.rollback();
    }
    return success;
}

/**
 * @brief Implementation of distance matrix loading
 * 
 * @details Query workflow:
 * 1. Load all colleges with IDs and names
 * 2. Initialize distance matrix with zeros
 * 3. Load all distance records
 * 4. Map college IDs to indices in the vectors
 * 5. Populate distance matrix
 * 
 * Example SQL:
 * ```sql
 * SELECT id, name FROM Colleges ORDER BY id;
 * SELECT from_college_id, to_college_id, distance FROM Distances;
 * ```
 * 
 * Debug output:
 * - Number of colleges loaded
 * - Number of distance records processed
 * 
 * Optimization:
 * - Uses std::find for ID mapping - could be improved with a HashMap
 */
bool DatabaseManager::loadDistances(std::vector<std::string>& collegeNames,
                                    std::vector<std::vector<double>>& distances)
{
    if (!db.isOpen()) return false;

    // Get all colleges first
    QSqlQuery collegeQuery("SELECT id, name FROM Colleges ORDER BY id");
    
    qDebug() << "Loading distances from database...";

    collegeNames.clear();
    std::vector<int> collegeIds;

    while (collegeQuery.next()) {
        collegeIds.push_back(collegeQuery.value(0).toInt());
        collegeNames.push_back(collegeQuery.value(1).toString().toStdString());
    }

    int numColleges = collegeNames.size();
    qDebug() << "Number of colleges:" << numColleges;

    // Initialize distances matrix
    distances.clear();
    distances.resize(numColleges, std::vector<double>(numColleges, 0));

    // Load all distances
    QSqlQuery distanceQuery("SELECT from_college_id, to_college_id, distance FROM Distances");
    
    int distanceCount = 0;
    while (distanceQuery.next()) {
        int fromId = distanceQuery.value(0).toInt();
        int toId = distanceQuery.value(1).toInt();
        double distance = distanceQuery.value(2).toDouble();
        distanceCount++;

        // Find the indices in our vectors
        auto fromIt = std::find(collegeIds.begin(), collegeIds.end(), fromId);
        auto toIt = std::find(collegeIds.begin(), collegeIds.end(), toId);

        if (fromIt != collegeIds.end() && toIt != collegeIds.end()) {
            int fromIndex = std::distance(collegeIds.begin(), fromIt);
            int toIndex = std::distance(collegeIds.begin(), toIt);

            // Set the distance
            distances[fromIndex][toIndex] = distance;
        }
    }
    
    qDebug() << "Loaded" << distanceCount << "distances";

    return true;
}

bool DatabaseManager::addCollege(const College& college)
{
    if (!db.isOpen()) return false;

    QSqlQuery query;
    query.prepare("INSERT INTO Colleges (name) VALUES (:name)");
    query.bindValue(":name", QString::fromStdString(college.getCollegeName()));

    if (!query.exec()) {
        qDebug() << "Error adding college:" << query.lastError().text();
        return false;
    }

    int collegeId = query.lastInsertId().toInt();

    // Add souvenirs
    std::list<Souvenir> souvenirs = college.getSouvenirs();
    for (const Souvenir& souvenir : souvenirs) {
        query.prepare("INSERT INTO Souvenirs (college_id, name, cost, quantity) "
                      "VALUES (:college_id, :name, :cost, :quantity)");
        query.bindValue(":college_id", collegeId);
        query.bindValue(":name", QString::fromStdString(souvenir.getName()));
        query.bindValue(":cost", souvenir.getCost());
        query.bindValue(":quantity", souvenir.getQuantity());

        if (!query.exec()) {
            qDebug() << "Error adding souvenir:" << query.lastError().text();
            return false;
        }
    }

    return true;
}

bool DatabaseManager::updateCollege(const College& college)
{
    if (!db.isOpen()) return false;

    // Get college ID
    QSqlQuery idQuery;
    idQuery.prepare("SELECT id FROM Colleges WHERE name = :name");
    idQuery.bindValue(":name", QString::fromStdString(college.getCollegeName()));

    if (!idQuery.exec() || !idQuery.next()) {
        qDebug() << "College not found:" << college.getCollegeName();
        return false;
    }

    int collegeId = idQuery.value(0).toInt();

    // Clear existing souvenirs
    QSqlQuery clearQuery;
    clearQuery.prepare("DELETE FROM Souvenirs WHERE college_id = :id");
    clearQuery.bindValue(":id", collegeId);

    if (!clearQuery.exec()) {
        qDebug() << "Error clearing souvenirs:" << clearQuery.lastError().text();
        return false;
    }

    // Insert souvenirs
    QSqlQuery insertQuery;
    std::list<Souvenir> souvenirs = college.getSouvenirs();
    for (const Souvenir& souvenir : souvenirs) {
        insertQuery.prepare("INSERT INTO Souvenirs (college_id, name, cost, quantity) "
                            "VALUES (:college_id, :name, :cost, :quantity)");
        insertQuery.bindValue(":college_id", collegeId);
        insertQuery.bindValue(":name", QString::fromStdString(souvenir.getName()));
        insertQuery.bindValue(":cost", souvenir.getCost());
        insertQuery.bindValue(":quantity", souvenir.getQuantity());

        if (!insertQuery.exec()) {
            qDebug() << "Error updating souvenir:" << insertQuery.lastError().text();
            return false;
        }
    }

    return true;
}

/**
 * @brief Implementation of college removal
 * 
 * @details Transaction workflow:
 * 1. Get college ID by name
 * 2. Begin transaction
 * 3. Delete souvenirs (child records)
 * 4. Delete distances (both directions)
 * 5. Delete college (parent record)
 * 6. Commit transaction on success
 * 
 * Example SQL:
 * ```sql
 * SELECT id FROM Colleges WHERE name = 'MIT';
 * 
 * BEGIN TRANSACTION;
 * DELETE FROM Souvenirs WHERE college_id = 1;
 * DELETE FROM Distances WHERE from_college_id = 1 OR to_college_id = 1;
 * DELETE FROM Colleges WHERE id = 1;
 * COMMIT;
 * ```
 * 
 * Implementation note:
 * - Uses transaction to ensure all related data is removed atomically
 */
bool DatabaseManager::removeCollege(const std::string& collegeName)
{
    if (!db.isOpen()) return false;

    // Get college ID
    QSqlQuery idQuery;
    idQuery.prepare("SELECT id FROM Colleges WHERE name = :name");
    idQuery.bindValue(":name", QString::fromStdString(collegeName));

    if (!idQuery.exec() || !idQuery.next()) {
        qDebug() << "College not found:" << collegeName;
        return false;
    }

    int collegeId = idQuery.value(0).toInt();

    // Begin transaction
    db.transaction();

    bool success = true;

    // Delete souvenirs
    QSqlQuery souvenirQuery;
    souvenirQuery.prepare("DELETE FROM Souvenirs WHERE college_id = :id");
    souvenirQuery.bindValue(":id", collegeId);

    if (!souvenirQuery.exec()) {
        qDebug() << "Error deleting souvenirs:" << souvenirQuery.lastError().text();
        success = false;
    }

    // Delete distances
    QSqlQuery distanceQuery;
    distanceQuery.prepare("DELETE FROM Distances WHERE from_college_id = :id OR to_college_id = :id");
    distanceQuery.bindValue(":id", collegeId);

    if (!distanceQuery.exec()) {
        qDebug() << "Error deleting distances:" << distanceQuery.lastError().text();
        success = false;
    }

    // Delete college
    QSqlQuery collegeQuery;
    collegeQuery.prepare("DELETE FROM Colleges WHERE id = :id");
    collegeQuery.bindValue(":id", collegeId);

    if (!collegeQuery.exec()) {
        qDebug() << "Error deleting college:" << collegeQuery.lastError().text();
        success = false;
    }

    // Commit or rollback transaction
    if (success) {
        db.commit();
        return true;
    } else {
        db.rollback();
        return false;
    }
}
