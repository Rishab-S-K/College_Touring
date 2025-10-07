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
 * @see collegeManager.cpp
 * @see College
 * @see Souvenir
 * @see DatabaseManager
 * @see adminWindow
 * 
 * @author Thong Nguyen, Doug Kaplan, Kelly Dempster, Rishab Senthil Kumar 
 * @date 2025-02-07
 * 
 * @copyright Copyright (c) 2025 Team Grand Tour
 */
#include "collegeManager.h"

CollegeManager::CollegeManager() {
    numberOfColleges = 0;

    // Set database path to be in the same directory as the executable
    // This doesn't actually create the path but when I tried to create it
    // I had some lasting issues. It should create colleges.db in the same
    // directory as the .exe
    databasePath = QCoreApplication::applicationDirPath() + "/../data/colleges.db";
    qDebug() << "Database path: " << databasePath;


    // Initialize database connection
    if (!DatabaseManager::instance().initialize(databasePath)) {
        std::cerr << "Failed to initialize database" << std::endl;
    }
    else {
        // Try to load data from database
        if (!loadFromDatabase()) {
            std::cerr << "Could not load data from database, starting with empty data" << std::endl;
        }
    }
}

CollegeManager::~CollegeManager()
{
    // Save data to database
    saveToDatabase();

    // Close database connection
    DatabaseManager::instance().close();
}

bool CollegeManager::saveToDatabase()
{
    // Save colleges and their souvenirs
    if (!DatabaseManager::instance().saveColleges(listOfColleges)) {
        std::cerr << "Failed to save colleges to database" << std::endl;
        return false;
    }

    // Save distances
    if (!DatabaseManager::instance().saveDistances(collegeNames, distances)) {
        std::cerr << "Failed to save distances to database" << std::endl;
        return false;
    }

    return true;
}

bool CollegeManager::loadFromDatabase() {
    // Load colleges and their souvenirs
    if (!DatabaseManager::instance().loadColleges(listOfColleges)) {
        std::cerr << "Failed to load colleges from database" << std::endl;
        return false;
    }

    // Update collegeNames from listOfColleges
    collegeNames.clear();
    for (const auto& college : listOfColleges) {
        collegeNames.push_back(college.getCollegeName());
    }

    // Load distances
    if (!DatabaseManager::instance().loadDistances(collegeNames, distances)) {
        std::cerr << "Failed to load distances from database" << std::endl;
        return false;
    }

    // Update the number of colleges
    numberOfColleges = collegeNames.size();

    return true;
}

CollegeManager::CollegeManager(const string INPUT_FILE_TXT)
{

    //-----------------Create or load colleges.db below-----------------

    // Set database path to be in the same directory as the executable
    // This doesn't actually create the path but when I tried to create it
    // I had some lasting issues. It should create colleges.db in the same
    // directory as the .exe

#if 0
    databasePath = QCoreApplication::applicationDirPath() + "/colleges";
    qDebug() << "DataBase : " << databasePath;
#endif

#if 1
    databasePath = QCoreApplication::applicationDirPath() + "/../data/colleges.db";
    qDebug() << "Database path: " << databasePath;
#endif

    // Initialize database connection
    if (!DatabaseManager::instance().initialize(databasePath)) {
        std::cerr << "Failed to initialize database" << std::endl;
    }
    else {
        // Try to load data from database
        if (!loadFromDatabase()) {
            std::cerr << "Could not load data from database, starting with empty data" << std::endl;
        }
    }


    //-----------------Load from text file below-----------------

    // fills up the distance vector(s) from file & initializes numberOfColleges
    initializeDistances(INPUT_FILE_TXT);

    // Set database path
    auto databasePath = QCoreApplication::applicationDirPath() + "/colleges.db";

    // Initialize database connection
    if (!DatabaseManager::instance().initialize(databasePath)) {
        std::cerr << "Failed to initialize database" << std::endl;
    }

    // Try to load data from database
    if (!loadFromDatabase() || listOfColleges.empty())
    {
        // If database is empty or failed to load, initialize from text files
        initializeDistances(INPUT_FILE_TXT);
        // Initialize other data from files

        // Save initialized data to database
        saveToDatabase();
    }
}


void CollegeManager::initializeDistances(const string INPUT_FILE_TXT)
{
    distances.clear(); // clears previous data
    collegeNames.clear();
    listOfColleges.clear();

    ifstream fin(INPUT_FILE_TXT);
    if (!fin) {
        cerr << "[ERR] File not found / Unable to open." << endl;
        return;
    }

    int numOfColleges;
    string getter;
    double numFromFile;
    vector<double> temp;

    // Read number of colleges
    getline(fin, getter);
    if (getter.find("NUM_OF_COLLEGES:") != string::npos)
    {
        getter = getter.substr(getter.find(":") + 1);
        numOfColleges = stoi(getter);
    }
    else
    {
        cerr << "[ERR] NUM_OF_COLLEGES NOT FOUND." << endl;
        return;
    }

    // Read college data
    for (int colleges = 0; colleges < numOfColleges; colleges++)
    {
        temp.clear();

        // Find "COLLEGE:"
        while (getline(fin, getter)) {
            if (getter.find("COLLEGE:") != string::npos) {
                getter = getter.substr(getter.find(":") + 2);
                collegeNames.push_back(getter);  // Store only once
                //Update 2-23-2025: Line below initializes vector<College> listOfColleges.
                //collegeNames is now redundant but currently necessary for current UI implementation
                //initializeSouvenirs takes a College and an optional filepath. If none is provided, uses /input/inputSouvenirs.txt
                //Note: This loop does not load the souvenirs for CSF and UT because these schools are not in the original inputDistances.txt
                College newCollege(getter);
                initializeSouvenirs(newCollege);
                listOfColleges.push_back(newCollege);
                break;
            }
        }

        // Read distances
        for (int i = 0; i < numOfColleges; i++)
        {
            if (!(fin >> numFromFile)) {
                cerr << "[ERROR] Failed to read distance for college: " << getter << ". Check input file." << endl;
                temp.push_back(0);
            } else {
                temp.push_back(numFromFile);
            }
        }

        fin.ignore(1000, '\n'); // Skip newline
        distances.push_back(temp);
    }
    fin.close();
    saveToDatabase();

    cout << "[DEBUG] Successfully loaded college list." << endl;
//     for (auto e: listOfColleges)
//     {
//         cout << e.getCollegeName() << endl;

//         for (auto s: e.getSouvenirs())
//         {
//             cout << s.getName() << '\t' << s.getCost() << endl;
//         }
//     }
}

double CollegeManager::getDistance(string startCollege, string endCollege) const
{
    // Trim spaces (handles any leading/trailing spaces in user input)
    startCollege.erase(0, startCollege.find_first_not_of(" \t"));
    startCollege.erase(startCollege.find_last_not_of(" \t") + 1);

    endCollege.erase(0, endCollege.find_first_not_of(" \t"));
    endCollege.erase(endCollege.find_last_not_of(" \t") + 1);

    // Find indices
    auto startIt = find(collegeNames.begin(), collegeNames.end(), startCollege);
    auto endIt = find(collegeNames.begin(), collegeNames.end(), endCollege);

    // Check if college exists
    if (startIt == collegeNames.end() || endIt == collegeNames.end()) {
        cerr << "[ERROR] College not found: " << startCollege << " or " << endCollege << endl;
        return -1; // Return an invalid distance
    }

    int firstIndex = distance(collegeNames.begin(), startIt);
    int secondIndex = distance(collegeNames.begin(), endIt);

    return distances[firstIndex][secondIndex];  // Safe indexing
}

//Currently unused in GUI version
void CollegeManager::printDistancesFrom(string& CollegeToCheck) const
{
    //Searches the map to find the iterator where the key (CollegeToCheck) is stored.
    auto rowValue = nameMap.find(CollegeToCheck);

    //If it reaches the end (after the last key:value pair) without finding it then there is an error
    if (rowValue == nameMap.end())
    {
        cout << "ERROR: " << CollegeToCheck << " IS NOT VALID\n";
    }
    else
    {
        int index = 0;
        //rowValue->second is the value. Corresponds with the enum in collegeManager.h
        //The range based for loop iterates over every distance value in the vector from the
        //perspective of the college the user is searching for.
        cout << "Distance from " << CollegeToCheck << ":\n";
        for (auto e: distances.at(rowValue->second))
        {
            cout << collegeNames.at(index) << ": " << e << endl;
            ++index;
        }
    }
}

// used for debug
void CollegeManager::print2DDoubleVector(const vector<vector<double>>& vec) const {
    for (const auto& row : vec) {
        for (double val : row) {
            std::cout << val << " ";
        }
        std::cout << std::endl;
    }
}

void CollegeManager::addCollege(string name, vector<double> inDistances)
{
    collegeNames.push_back(name);
    distances.push_back(inDistances);
    numberOfColleges++;

    // Add to database

    College newCollege(name);

    DatabaseManager::instance().addCollege(newCollege);
}

void CollegeManager::removeCollege(int foundIndex) {
    if (foundIndex >= 0 && foundIndex < listOfColleges.size()) {
        // Remove from database first
        DatabaseManager::instance().removeCollege(listOfColleges[foundIndex].getCollegeName());

        // Remove from local data structures
        listOfColleges.erase(listOfColleges.begin() + foundIndex);
        collegeNames.erase(collegeNames.begin() + foundIndex);
        distances.erase(distances.begin() + foundIndex);
        numberOfColleges--;

        // Remove the corresponding distances from other colleges
        for (auto& row : distances) {
            row.erase(row.begin() + foundIndex);
        }
    }
}

std::vector<College>::iterator CollegeManager::getCollege(const string& collegeName)
{
    //This lambda function searches from listOfColleges.begin() through listOfColleges.end()
    //and uses &souvenirName from this function's scope to compare it to souvenirToCheck's souvenirName
    //If the lambda returns true (it's a match), the find_if stops and sets 'it' to the matching node
    //If the lambda never returns true, 'it' will == listOfColleges.end()
    auto it = std::find_if(listOfColleges.begin(), listOfColleges.end(),
                        [&collegeName](College& collegeToCheck) {return collegeToCheck.getCollegeName() == collegeName;});

    return it; // If not found, it returns listOfColleges.end() (null)
}


//This is mostly a repeat of the function in main.cpp, but this is modified so that the user can specify the folder and filename and it works within the CollegeManager class
//Returns the correct filepath for Windows, Mac, and Linux.
//Example:
//string newFile = getFilePath("input", "inputSouvenirs.txt)
//cout << newFile; //~CS1D_QT_Projects/CS1D_P1_College_Touring/input/inputSouvenirs.txt
string CollegeManager::getFilePath(const string& folder, const string& fileName) {
    std::filesystem::path exePath = std::filesystem::current_path();
    std::filesystem::path exeDir;

#ifdef Q_OS_WIN
        // For Windows: Go up two levels to reach the source directory
    exeDir = exePath.parent_path().parent_path();
#else
        // For Mac/Linux: Stay in Contents/MacOS/
    exeDir = exePath;
#endif

    std::filesystem::path fullPath = exeDir / folder / fileName;
    string pathStr = fullPath.string();
    // std::cout << "Trying to open " << fileName << " at: " << pathStr << std::endl; // Debug output
    return pathStr;
}

void CollegeManager::initializeSouvenirs(College& newCollege, const string& inputFilePath)
{
    string pathStr = (inputFilePath == "default") ?
                         getFilePath("input", "inputSouvenirs.txt") :
                         inputFilePath;

    ifstream inputFile(pathStr);
    if (!inputFile.is_open()) {
        cerr << "Unable to open file: " << inputFilePath << endl;
        return;
    }

    string line;
    string collegeName = newCollege.getCollegeName();
    // Trim any trailing whitespace from the college name
    collegeName = collegeName.erase(collegeName.find_last_not_of(" \t") + 1);

    while (getline(inputFile, line)) {
        // Trim trailing whitespace
        line = line.erase(line.find_last_not_of(" \n\r\t") + 1);

        if (line.empty()) continue;

        // Trim trailing spaces for comparison
        string trimmedLine = line;
        trimmedLine = trimmedLine.erase(trimmedLine.find_last_not_of(" \t") + 1);

        // If this is our college, start processing souvenirs
        if (trimmedLine == collegeName) {
            // Read souvenirs until we hit the next college or end of file
            while (getline(inputFile, line)) {
                // Trim the line
                line = line.erase(line.find_last_not_of(" \n\r\t") + 1);

                if (line.empty()) continue;

                // If we hit a line that doesn't start with space or tab,
                // we've reached the next college
                if (line[0] != '\t' && line[0] != ' ') break;

                // Trim leading whitespace
                line = line.substr(line.find_first_not_of(" \t"));

                try {
                    size_t lastTab = line.find_last_of('\t');
                    if (lastTab != string::npos) {
                        string souvenirName = line.substr(0, lastTab);
                        string costStr = line.substr(lastTab + 1);

                        // Remove '$' and convert to double
                        if (!costStr.empty() && costStr[0] == '$') {
                            costStr = costStr.substr(1);
                        }
                        double souvenirCost = stod(costStr);
                        newCollege.addSouvenir(souvenirName, souvenirCost);
                    }
                }
                catch (const exception& e) {
                    cerr << "Error processing line: " << line << "\n" << e.what() << endl;
                }
            }
        }
    }

    inputFile.close();
}

queue<College> CollegeManager::getBestRoute(string startCollege, vector<string> interestColleges)
{
    // database: listOfColleges
    queue<College> bestRoute;

    // Convert vector to set for efficient removal later!
    // Remaining colleges list is like the list of colleges that have to be compared
    set<string> remainingColleges(interestColleges.begin(), interestColleges.end());

    auto it = getCollege(startCollege); // iterator points to a College type
    bestRoute.push(*it);

    // Recursive function
    // This function pass by reference so it returns value for bestRoute declared above!
    bestRouteRecursive(startCollege, remainingColleges, bestRoute);

    return bestRoute;
}

void CollegeManager::bestRouteRecursive(string currentCollege, set<string>& remainingColleges, queue<College>& route)
{
    //Base case
    if(remainingColleges.empty())
        return;

    //Find the closest college to currentCollege
    string closestCollege;
    double minDistance = numeric_limits<double>::max(); // You could set to -1 if wanted

    // Compare all remaining colleges to current college
    for(const string& college : remainingColleges)
    {
        if(college == currentCollege) // if the compared college is itself
            continue; // move to the next college in remaining list

        double distance = getDistance(currentCollege, college);

        // Finding the ONE minimum distance from remaining colleges to the current college
        if (distance > 0 && distance < minDistance)
        {
            minDistance = distance;
            closestCollege = college;
        }
    }

    // Check if there exists a closest college to current college
    if(!closestCollege.empty())
    {
        //Enque the closest college to variable route
        auto it = getCollege(closestCollege); // iterator points to a College type
        if (it != listOfColleges.end()) // check to make sure iterator isn't pointing
                                        // to the position right next to last element in vector (optional!)
        {
            route.push(*it);
        }

        // Remove from set and recurse
        remainingColleges.erase(closestCollege); // Update the remaining colleges list so it does not fall into infinite recursion
        bestRouteRecursive(closestCollege, remainingColleges, route);
    }
}

void CollegeManager::totalTripDistance(queue<College> bestRoute, double& totalTripDistance)
{
    queue<College> route = bestRoute;
    College prevCollege = route.front();
    int count = 0;
    totalTripDistance = 0;

    // Loop through each college (start at index 1 instead of 0!!!)
    while(!route.empty())
    {
        // Check if the college is located in index 0
        if(count != 0)
        {
            // Determine the distance between this college and previous college
            // Add up this distance to totalDistance

            totalTripDistance += getDistance(prevCollege.getCollegeName(), route.front().getCollegeName());

            //Set current college to prev so we can compare it with next college
            prevCollege = route.front();
        }
        count++;
        route.pop();
    }


}


bool CollegeManager::addSouvenirToCollege(const string& collegeName, const string& souvenirName, double cost)
{
    auto collegeIter = getCollege(collegeName);
    if (collegeIter != listOfColleges.end()) {
        // Add the souvenir to the college
        collegeIter->addSouvenir(souvenirName, cost);

        // Save changes to database
        return saveToDatabase();
    }
    return false;
}

bool CollegeManager::updateCollege(const College& college) {
    auto it = getCollege(college.getCollegeName());
    if (it != listOfColleges.end()) {
        *it = college;
        return DatabaseManager::instance().updateCollege(college);
    }
    return false;
}
