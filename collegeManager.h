/**
 * @file collegeManager.h
 * @brief Defines the CollegeManager class for managing college tour data and operations
 * 
 * @details This file contains the declaration of the CollegeManager class, which serves
 * as the central component of the College Touring application's business logic.
 * CollegeManager handles:
 * - College and souvenir data management
 * - Distance calculations between colleges
 * - Route optimization algorithms
 * - Database persistence via DatabaseManager
 * - Administrative operations for managing colleges and souvenirs
 * 
 * The class uses various data structures including vectors, queues, sets and maps to
 * efficiently manage and process college data for the touring application.
 * 
 * @see College
 * @see Souvenir
 * @see DatabaseManager
 * 
 * @author Doug Kaplan, Rishab Senthil Kumar, Kelly Dempster, Thong Nguyen
 * @date 2025-02-07
 * 
 * @copyright Copyright (c) 2025 Team Grand Tour
 */
#ifndef COLLEGEMANAGER_H
#define COLLEGEMANAGER_H

#include "college.h"
#include "souvenir.h"
#include <vector>       /* vector data type */
#include <fstream>      /* file handling    */
#include <string>       /* string variable  */
#include <iostream>     /* cout, cerr       */
#include <algorithm>    /* find()           */
#include <filesystem>   /* Requires C++17. For finding the filepath   */
#include <map>          /* for nameMap      */
#include <QtGlobal>
#include <queue>
#include <set>
#include "databaseManager.h"
#include <QString>

using namespace std;

/**
 * @class CollegeManager
 * @brief Core management class for college data and operations in the College Touring application
 *
 * @details The CollegeManager class serves as the central manager for all college-related data
 * and operations. It maintains collections of colleges, their distances from each other,
 * and provides functionality for data persistence through the DatabaseManager.
 * 
 * Key responsibilities include:
 * - Managing the list of colleges and their associated souvenirs
 * - Storing and retrieving distances between colleges
 * - Loading data from and saving data to database
 * - Finding optimal routes between colleges
 * - Supporting administrative operations (adding/removing colleges and souvenirs)
 *
 * The class works closely with the College, Souvenir, and DatabaseManager classes,
 * acting as a mediator between the application's UI and the data layer.
 */
class CollegeManager{
public:
    /**
     * @brief Default constructor
     * 
     * @details Initializes an empty CollegeManager with database connection.
     * Attempts to load existing data from the database if available.
     * 
     * @pre None
     * @post A CollegeManager object is created with database connection
     *       and populated with data if database exists
     */
    CollegeManager();
    /**
     * @brief Constructor with input file path
     * 
     * @details Initializes a CollegeManager and loads college data from the specified file.
     * Also attempts to load data from database first, falling back to file input if needed.
     * 
     * @param[in] INPUT_FILE_TXT Path to the input file containing college distance data
     * 
     * @pre The file at INPUT_FILE_TXT must exist and be properly formatted
     * @post A CollegeManager object is created with data from database or input file
     */
    CollegeManager(const string INPUT_FILE_TXT);
    /**
     * @brief Destructor
     * 
     * @details Saves current data to database and closes database connection
     * 
     * @pre None
     * @post Data is saved to database and connection is closed
     */
    ~CollegeManager();

    //-------------Database operations-------------
    /**
     * @brief Saves all college data to the database
     * 
     * @details Persists all colleges, souvenirs, and distances to the database
     * 
     * @code{.cpp}
     * // Example: Save changes to database after modifications
     * CollegeManager manager;
     * // Make some changes...
     * if(manager.saveToDatabase()) {
     *     std::cout << "All changes saved successfully" << std::endl;
     * } else {
     *     std::cerr << "Error saving to database" << std::endl;
     * }
     * @endcode
     * 
     * @return true if save was successful, false otherwise
     * 
     * @pre Database connection must be established
     * @post All data is saved to the database
     */
    bool saveToDatabase();
    /**
     * @brief Loads all college data from the database
     * 
     * @details Retrieves colleges, souvenirs, and distances from the database
     * 
     * @code{.cpp}
     * // Example: Reload data from database after external changes
     * CollegeManager manager;
     * 
     * // Reload data from database
     * if(manager.loadFromDatabase()) {
     *     std::cout << "Successfully loaded " << manager.getColleges().size() 
     *               << " colleges from database" << std::endl;
     * } else {
     *     std::cerr << "Failed to load data from database" << std::endl;
     * }
     * @endcode
     * 
     * @return true if load was successful, false otherwise
     * 
     * @pre Database connection must be established
     * @post All data structures are populated with database data
     */
    bool loadFromDatabase();

    //-------------Initialize private data members-------------
    /**
     * @brief Initializes distance matrix from input file
     * 
     * @details Parses the input file to populate the distances matrix and college list
     * Also initializes souvenirs for each college by calling initializeSouvenirs()
     * 
     * @code{.cpp}
     * // Example: Initialize data from a custom file
     * CollegeManager manager;
     * manager.initializeDistances("path/to/custom_distances.txt");
     * 
     * // Check how many colleges were loaded
     * std::cout << "Loaded " << manager.getNames().size() << " colleges" << std::endl;
     * @endcode
     * 
     * @param[in] INPUT_FILE_TXT Path to the file containing distance data
     * 
     * @pre File must exist and be properly formatted with NUM_OF_COLLEGES header
     * @post distances vector and collegeNames are populated
     * @post listOfColleges is populated with College objects
     * 
     * @see initializeSouvenirs() - Function that is called for each college to initialize souvenirs
     * @see College::addSouvenir() - Used to add each souvenir to the college
     */
    void initializeDistances(const string INPUT_FILE_TXT);
    /**
     * @brief Gets the distance between two colleges
     * 
     * @details Provides the distance between any two colleges in the database
     * 
     * @code{.cpp}
     * // Example: Calculate distance between two colleges
     * CollegeManager manager;
     * double distance = manager.getDistance("Saddleback College", "University of Oregon");
     * std::cout << "Distance: " << distance << " miles" << std::endl;
     * @endcode
     * 
     * @param[in] startCollege Name of the origin college
     * @param[in] endCollege Name of the destination college
     * @return Distance between colleges, or -1 if either college is not found
     * 
     * @pre Both colleges must exist in the collegeNames vector
     * @post The distance is returned without modifying any data
     */
    double getDistance (string startCollege, string endCollege) const;
    /**
     * @brief Prints the distances from a specific college to all others
     * 
     * @details Uses the nameMap to find the college index and print distances
     * 
     * @param[in] CollegeToCheck Name of the college to check distances from
     * 
     * @pre CollegeToCheck must exist in nameMap
     * @post Distances are printed to console without modifying any data
     * @note Currently unused in GUI version
     */
    void printDistancesFrom(string& CollegeToCheck) const;
    //-------------listOfCollege Mutators-------------
    /**
     * @brief Adds a new college to the system
     * 
     * @details Adds a college to the local data structures and database
     * 
     * @param[in] name Name of the new college
     * @param[in] inDistances Vector of distances from this college to all others
     * 
     * @pre inDistances size should match the current number of colleges
     * @post College is added to collegeNames, distances, and database
     * @post numberOfColleges is incremented
     */
    void addCollege(string name, vector<double> inDistances);
    /**
     * @brief Removes a college from the system
     * 
     * @details Removes a college by index from all data structures and database
     * 
     * @code{.cpp}
     * // Example: Find and remove a college
     * CollegeManager manager;
     * vector<string> collegeNames = manager.getNames();
     * 
     * // Find the index of the college to remove
     * string targetName = "University of Oregon";
     * auto it = std::find(collegeNames.begin(), collegeNames.end(), targetName);
     * 
     * if(it != collegeNames.end()) {
     *     int index = std::distance(collegeNames.begin(), it);
     *     manager.removeCollege(index);
     *     std::cout << "Removed " << targetName << std::endl;
     * }
     * @endcode
     * 
     * @param[in] foundIndex Index of the college to remove
     * 
     * @pre foundIndex must be valid (>= 0 and < listOfColleges.size())
     * @post College is removed from listOfColleges, collegeNames, distances, and database
     * @post numberOfColleges is decremented
     */
    void removeCollege(int foundIndex);
    /**
     * @brief Updates a college's data in the database
     * 
     * @details Finds matching college by name and updates it with new data
     * 
     * @param[in] college College object with updated data
     * @return true if successful, false if college not found
     * 
     * @pre College must exist in listOfColleges
     * @post College data is updated in memory and database
     */
    bool updateCollege(const College& college);
    /**
     * @brief Adds a souvenir to a specific college
     * 
     * @details Finds the college by name, adds the souvenir, and updates database
     * 
     * @code{.cpp}
     * // Example: Add a new souvenir to a college
     * CollegeManager manager;
     * bool success = manager.addSouvenirToCollege(
     *     "University of California, Irvine (UCI)", 
     *     "UCI Coffee Mug", 
     *     12.99);
     * if(success) {
     *     std::cout << "Souvenir added successfully!" << std::endl;
     * }
     * @endcode
     * 
     * @param[in] collegeName Name of the college to add souvenir to
     * @param[in] souvenirName Name of the new souvenir
     * @param[in] cost Price of the new souvenir
     * @return true if successful, false if college not found
     * 
     * @pre College must exist in listOfColleges
     * @post Souvenir is added to the college and database is updated
     */
    bool addSouvenirToCollege(const string& collegeName, const string& souvenirName, double cost);
    //-------------Getters-------------
    /**
     * @brief Gets the vector of college names
     * 
     * @return Vector of college names
     * 
     * @post The object state remains unchanged
     */
    vector<string> getNames() {return collegeNames;} //Used in Rishab's adminWindow.cpp
    /**
     * @brief Gets the distance matrix
     * 
     * @return 2D vector of distances between colleges
     * 
     * @post The object state remains unchanged
     */
    vector<vector<double>> getDist() {return distances;} //Used in Rishab's adminWindow.cpp
    /**
     * @brief Gets a specific college by name
     * 
     * @details Finds a College object by its name in the collection
     * 
     * @code{.cpp}
     * // Example: Find a specific college
     * CollegeManager manager;
     * auto collegeIter = manager.getCollege("University of Oregon");
     * if(collegeIter != manager.getColleges().end()) {
     *     College oregon = *collegeIter;
     *     std::cout << "Found: " << oregon.getCollegeName() << std::endl;
     * }
     * @endcode
     * 
     * @param[in] collegeName Name of the college to find
     * @return Iterator to the found college, or listOfColleges.end() if not found
     * 
     * @pre collegeName should be a valid string
     * @post The object state remains unchanged
     */
    std::vector<College>::iterator getCollege(const string& collegeName); //Returns the iterator position of a college in listOfColleges
    /**
     * @brief Gets a platform-independent file path
     * 
     * @details Constructs a proper file path based on the current platform
     * 
     * @param[in] folder Subfolder name
     * @param[in] fileName File name
     * @return Complete file path as string
     * 
     * @pre Folder and fileName should be valid strings
     * @post The object state remains unchanged
     */
    string getFilePath(const string& folder, const string& fileName); //Relative path e.g.: folder = input | filenName = input.txt >>> ~/input/input.txt
    /**
     * @brief Initializes souvenirs for a college
     * 
     * @details Reads souvenirs from file and adds them to the specified college
     * 
     * @param[in] newCollege College to add souvenirs to
     * @param[in] inputFilePath Path to souvenir data file (default: "input/inputSouvenirs.txt")
     * 
     * @pre newCollege should be a valid College object
     * @pre inputFilePath file should exist if provided
     * @post newCollege is populated with souvenirs from the file
     * @see initializeDistances() - Parent function that calls this for each college
     * @see College::addSouvenir() - Used to add each souvenir to the college
     */
    void initializeSouvenirs(College& newCollege, const string& inputFilePath = "default"); //Hooks into initializeDistances and reads in inputSouvenirs.txt.
    /**
     * @brief Finds the optimal route between colleges
     * 
     * @details Uses a greedy algorithm to find shortest path through specified colleges
     * 
     * @param[in] startCollege Starting college name
     * @param[in] interestColleges Vector of colleges to visit
     * @return Queue of College objects representing the optimal route
     * 
     * @pre startCollege and all colleges in interestColleges must exist
     * @post The object state remains unchanged
     * @post A queue containing colleges in optimal visiting order is returned
     * @see getBestRoute() - Public interface that calls this recursive function
     */                                                                                        //Populates each College::vector<Souvenir> souvenirs
    queue<College> getBestRoute(string startCollege, vector<string> interestColleges);
    /**
     * @brief Recursive helper for finding optimal route
     * 
     * @details Implements greedy algorithm for finding shortest path
     * 
     * @code{.cpp}
     * // Example: Find optimal route starting at MIT and visiting three other colleges
     * CollegeManager manager;
     * vector<string> collegeList = {"Stanford", "UCLA", "Caltech"};
     * queue<College> bestRoute = manager.getBestRoute("MIT", collegeList);
     * 
     * // Calculate total trip distance
     * double totalDistance;
     * manager.totalTripDistance(bestRoute, totalDistance);
     * cout << "Total distance: " << totalDistance << " miles" << endl;
     * @endcode
     * @param[in] currentCollege Current college name
     * @param[in,out] remainingColleges Set of colleges still to visit
     * @param[in,out] route Queue being built with the optimal route
     * 
     * @pre currentCollege must exist in database
     * @post remainingColleges is modified as colleges are visited
     * @post route is populated with College objects in optimal order
     * 
     * @see bestRouteRecursive() - Helper function that implements the route finding algorithm
     */
    void bestRouteRecursive(string currentCollege, set<string>& remainingColleges, queue<College>& route);
    /**
     * @brief Calculates the total distance of a route
     * 
     * @details Sums up distances between consecutive colleges in the route
     * 
     * @code{.cpp}
     * // Example: Calculate total trip distance
     * CollegeManager manager;
     * vector<string> tripColleges = {"MIT", "Stanford", "UCLA", "Saddleback College"};
     * queue<College> route = manager.getBestRoute("MIT", tripColleges);
     * 
     * double distance;
     * manager.totalTripDistance(route, distance);
     * std::cout << "Total trip distance: " << distance << " miles" << std::endl;
     * @endcode
     * 
     * @param[in] bestRoute Queue of colleges in visiting order
     * @param[out] totalTripDistance Total distance of the trip
     * 
     * @pre bestRoute must contain at least one college
     * @post totalTripDistance contains the sum of all distances
     */
    void totalTripDistance(queue<College> bestRoute, double& totalTripDistance);
    /**
     * @brief Gets the vector of College objects
     * 
     * @code{.cpp}
     * // Example: Display all colleges and their souvenirs
     * CollegeManager manager;
     * vector<College> colleges = manager.getColleges();
     * 
     * for(const College& college : colleges) {
     *     std::cout << "College: " << college.getCollegeName() << std::endl;
     *     std::cout << "Souvenirs:" << std::endl;
     *     for(const Souvenir& souvenir : college.getSouvenirs()) {
     *         std::cout << " - " << souvenir.getName() 
     *                   << " ($" << souvenir.getCost() << ")" << std::endl;
     *     }
     * }
     * @endcode
     * 
     * @return Vector of all College objects
     * 
     * @post The object state remains unchanged
     */
    vector<College> getListOfColleges() {return listOfColleges;}
    /**
     * @brief Prints a 2D vector of doubles for debugging
     * 
     * @param[in] vec 2D vector to print
     * 
     * @post The object state remains unchanged
     * @post Vector contents are printed to console
     */
    void print2DDoubleVector(const vector<vector<double>> &vec) const; //Kelly's function, git blame is wrong

private:
    vector<College> listOfColleges;     ///<  Collection of College objects with their information and souvenirs
    vector <string> collegeNames;       ///<  Vector of college names, synchronized with distances matrix
    vector<vector<double>> distances;   ///<  Distance matrix between colleges
    ///< Total number of colleges managed
    int numberOfColleges;
    ///< Path to the program for file operations
    string programPath;
    ///< Path to the SQLite database file
    QString databasePath;


    /**
     * @brief Enumeration for mapping college names to indices
     * 
     * @details Used with nameMap for string-to-index lookup
     * 
     * @note Code below may or may not be used now that we have a GUI. This was used for the command prompt program during sprint #1.
     * This enum and map were created to pair with a map that will allow CollegeManager::printDistancesFrom()
     * and a future function that will print souvenirs to use a switch statement on the string input.
     * It also gets us points for using another data type.
     * Probably needs to be sent to its own class at some point
     */
    enum CollegeString
    {
        ArizonaStateUniversity, //0
        MassachusettsInstituteofTechnology, //1
        Northwestern, //2
        OhioStateUniversity, //3
        SaddlebackCollege, //4
        UniversityofMichigan, //5
        UniversityofCaliforniaIrvine, //6
        UniversityofCaliforniaLosAngeles, //7
        UniversityofOregon, //8
        UniversityofthePacific, //9
        UniversityofWisconsin, //10
        CaliforniaStateUniversityFullerton, //11
        UniversityofTexas //12
    };

    /**
     * @brief Map linking college names to their enum indices
     * 
     * @details Allows string-based lookup of college indices
     *
     * The map pairs with the enum above. Maps the string value to an int value for use with switches
     * and calling vector indices by string instead of by int
     */ 
    map<string, CollegeString> nameMap =
    {
        {"Arizona State University", ArizonaStateUniversity},
        {"Massachusetts Institute of Technology (MIT)", MassachusettsInstituteofTechnology},
        {"Northwestern", Northwestern},
        {"Ohio State University", OhioStateUniversity},
        {"Saddleback College", SaddlebackCollege},
        {"University of  Michigan", UniversityofMichigan},
        {"University of California, Irvine (UCI)", UniversityofCaliforniaIrvine},
        {"University of California, Los Angeles (UCLA)", UniversityofCaliforniaLosAngeles},
        {"University of Oregon", UniversityofOregon},
        {"University of the Pacific", UniversityofthePacific},
        {"University of Wisconsin", UniversityofWisconsin},
        {"California State University, Fullerton", CaliforniaStateUniversityFullerton},
        {"University of Texas", UniversityofTexas}
    };
};


#endif // COLLEGEMANAGER_H
