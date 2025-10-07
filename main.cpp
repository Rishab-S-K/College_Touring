/**
 * @file main.cpp
 * @brief Main entry point for the College Touring application
 * 
 * @details This file contains the main function and supporting utilities for the College 
 * Touring application. The program allows users to plan and visualize optimal routes 
 * between different colleges based on distance, manage souvenirs, and perform 
 * administrative operations through both a GUI and command-line interface.
 * 
 * Usage: Access to the different interfaces are controlled by setting the
 *        #if 0/1 macro to 0 (not shown) or 1 (shown).
 * 
 * The application supports several use cases including:
 * - Planning custom trips between selected colleges
 * - Displaying distances from a reference college
 * - Calculating optimal routes between multiple colleges
 * - Testing souvenir management functionality
 * - Administrative operations through a secure interface
 *  
 * @author Doug Kaplan, Rishab Senthil Kumar, Kelly Dempster, Thong Nguyen
 * @date 2025-02-07
 * 
 * @copyright Copyright (c) 2025 Team Grand Tour
 */

#include "mainWindow.h"
#include "adminWindow.h"
#include "login.h"
#include "summary.h"
#include <QApplication>
#include <iostream>
#include <string>
#include <vector>
#include "collegeManager.h"
#include <iostream>
#include "progress.h"
#include <QtGlobal>
#include <QStyleFactory>

using namespace std;
/**
 * @brief Gets the platform-independent file path to the input data
 * 
 * @details Constructs a path to the input data directory by determining the current
 * executable's location and creating appropriate relative paths based on the operating system.
 * 
 * @return String containing the full path to the input distances file
 * 
 * @pre Filesystem API must be available
 * @pre Application must have read access to the directory structure
 * @post A valid file path is returned if the directory structure exists
 * 
 * @note Uses filesystem features to handle path creation in a cross-platform manner
 */
string getPathString();
/**
 * @brief Calculates the optimal route between colleges
 * 
 * @details Determines the best sequence to visit the specified colleges based on minimal distances
 * 
 * @param[in] startCollege The name of the starting college
 * @param[in] interestColleges Vector containing names of colleges to visit
 * @return Vector of college names in the optimal visiting order
 * 
 * @pre startCollege must be a valid college name in the database
 * @pre All names in interestColleges must be valid college names
 * @post Returns a vector containing the sequence of colleges in optimal order
 */
vector<string> getBestRoute(string startCollege,
                            vector<string> interestColleges);
                            /**
 * @brief Calculates the distance between two colleges
 * 
 * @details Retrieves the distance between two named colleges from the distance matrix
 * 
 * @param[in] college1 Name of the first college
 * @param[in] college2 Name of the second college
 * @return Integer representing the distance between the colleges
 * 
 * @pre college1 and college2 must be valid college names in the database
 * @post Returns distance value if both colleges exist, -1 otherwise
 */
int distanceTo(const string &college1, const string &college2);
/**
 * @brief Main entry point for the application
 * 
 * @details Initializes the application, sets up the GUI environment, and provides
 * a command-line interface for testing and demonstration purposes. Manages the lifecycle
 * of the application including database connections.
 * 
 * @param argc Number of command line arguments
 * @param argv Array of command line arguments
 * @return Application exit code
 * 
 * @pre Qt environment must be properly configured
 * @pre Database file must be accessible or creatable
 * @post Resources are properly initialized and later cleaned up
 * @post Database connection is closed on application exit
 */
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    a.setStyle(QStyleFactory::create("Fusion"));

    // Coment these two lines out to not pop out window
    // MainWindow w;
    // w.show();
    // QString startCollege;
    string pathStr = getPathString();
    string startCollege;
    string interestCollege;
    vector<string> interestColleges;
    queue<College> bestRoute;
    queue<College> printRoute;
    CollegeManager collegeData(pathStr);
    int menuChoice; // User's menu

    // Code to test progress page
    MainWindow mainWindow(collegeData);
    mainWindow.show();

//cout << pathStr;

#if 1

    MainWindow M(collegeData);
    // M.show();

#endif

//test console menu (replace 0 w/ 1)
#if 0
    do //while (menuChoice)
    {
        //	INPUT - Menu options. User chooses which feature to try.
        cout << left;
        cout << "\nCOLLEGE TOUR MENU OPTIONS\n\n";
        cout << "1 - Story 1: Plan a custom trip to 3 colleges\n";
        cout << "2 - Story 2: Display the list of college campuses and their distances from Saddleback College.\n";
        cout << "3 - Story 3: Plan a custom trip (#5 pdf)\n";
        cout << "4 - Story 4: Plan a trip from Saddleback to all 11 initial colleges (#8)\n";
        cout << "5 - Souvenir Story Tests\n";
        cout << "6 - Testing Total Travel Distance\n";
        cout << "7 - Initialize new colleges\n";
        cout << "0 - Exit\n";
        cout << "Enter an option (0 to exit): ";
        cin >> menuChoice;
        cin.ignore(10000, '\n');
        cout << right;

        switch (menuChoice)
        {
        case 1: //Custom Trip To 3 Campuses
            cout << "Please select college to start with: ";
            getline(cin, startCollege);
            cout << "Please select three colleges of interest:\nFirst: ";
            getline(cin, interestCollege);
            interestColleges.push_back(interestCollege);
            cout << "\nSecond: ";
            getline(cin, interestCollege);
            interestColleges.push_back(interestCollege);
            cout << "\nThird: ";
            getline(cin, interestCollege);
            interestColleges.push_back(interestCollege);
            //Commented this out because we only need 3 campuses:
            // cout << "\nFourth: ";
            // getline(cin, interestCollege);
            // interestColleges.push_back(interestCollege);

            // Determine best route
            bestRoute = collegeData.getBestRoute(startCollege, interestColleges);

            // Print out best route queue
            printRoute = bestRoute;
            cout << endl;
            cout << "Your route: ";

            if (!printRoute.empty()) {
                cout << printRoute.front().getCollegeName(); // Print first college
                printRoute.pop();
            }

            while (!printRoute.empty()) {
                cout << " --> " << printRoute.front().getCollegeName();
                printRoute.pop();
            }

            cout << endl;
            menuChoice = -999; //Sends user back to the menu

            interestColleges.clear();
                        break;
        case 2: //Display distance from Saddleback College
            startCollege = "Saddleback College";
            cout << "\nAll schools and their distance from Saddleback College:\n";
            // collegeData.initializeDistances(pathStr);
            collegeData.printDistancesFrom(startCollege);
            menuChoice = -999; //Sends user back to the menu
            break;
        case 3: //Custom Trip (#5)
            cout << "Enter your starting college:\n";
            getline(cin, startCollege);
            cout << "\nPlease enter a college of interest then press enter: (Stop by entering \"STOP\")\n";
            // getline(cin, interestCollege);
            // interestColleges.push_back(interestCollege);

            while(true)
            {
                cout << "\nEnter college: ";
                getline(cin, interestCollege);

                if(interestCollege == "STOP")
                {
                    break;
                }
                interestColleges.push_back(interestCollege);
            }

            // Determine best route
            bestRoute = collegeData.getBestRoute(startCollege, interestColleges);

            // Print out best route queue
            printRoute = bestRoute;
            cout << endl;
            cout << "Your route: ";

            if (!printRoute.empty()) {
                cout << printRoute.front().getCollegeName(); // Print first college
                printRoute.pop();
            }

            while (!printRoute.empty()) {
                cout << " --> " << printRoute.front().getCollegeName();
                printRoute.pop();
            }

            cout << endl;
            menuChoice = -999; //Sends user back to the menu

            interestColleges.clear();
            break;

        case 4:
            // Hardcode all 11 colleges
            startCollege = "Saddleback College";
            interestColleges.push_back("Arizona State University");
            interestColleges.push_back("Massachusetts Institute of Technology (MIT)");
            interestColleges.push_back("Northwestern");
            interestColleges.push_back("Ohio State University");
            interestColleges.push_back("University of Michigan");
            interestColleges.push_back("University of California, Irvine (UCI)");
            interestColleges.push_back("University of California, Los Angeles (UCLA)");
            interestColleges.push_back("University of Oregon");
            interestColleges.push_back("University of the Pacific");
            interestColleges.push_back("University of Wisconsin");

            // Determine best route
            bestRoute = collegeData.getBestRoute(startCollege, interestColleges);

            // Print out best route queue
            printRoute = bestRoute;
            cout << endl;
            cout << "Your route: ";

            if (!printRoute.empty()) {
                cout << printRoute.front().getCollegeName(); // Print first college
                printRoute.pop();
            }

            while (!printRoute.empty()) {
                cout << " --> " << printRoute.front().getCollegeName();
                printRoute.pop();
            }

            cout << endl;

            menuChoice = -999; //Sends user back to the menu
            interestColleges.clear();
            break;
        case 5: //Souvenir Story Tests
            cout << "Testing Souvenir stories...\n";
            cout << "Original souvenirs under Saddleback College: ";
            for (auto e : collegeData.getCollege("Saddleback College")->getSouvenirs())
            {
                cout << e.getName() << " " << e.getCost() << "    ";
            }
            cout << endl << "Adding new souvenir 'Wallet' for $12.50...\n";
            collegeData.getCollege("Saddleback College")->addSouvenir("Wallet", 12.50);
            cout << "New Saddleback Souvenirs: ";
            for (auto e : collegeData.getCollege("Saddleback College")->getSouvenirs())
            {
                cout << e.getName() << " " << e.getCost() << "    ";
            }
            cout << endl << "Changing souvenir 'Wallet' to 'Mug' and '12.50' to 8.75...";
            collegeData.getCollege("Saddleback College")->findSouvenir("Wallet")->setName("Mug");
            collegeData.getCollege("Saddleback College")->findSouvenir("Mug")->setCost(8.75);
            cout << endl << "New Saddleback Souvenirs: ";
            for (auto e : collegeData.getCollege("Saddleback College")->getSouvenirs())
            {
                cout << e.getName() << " " << e.getCost() << "    ";
            }
            cout << endl << "Removing Mug";
            collegeData.getCollege("Saddleback College")->removeSouvenir("Mug");
            cout << endl << "New Saddleback Souvenirs: ";
            for (auto e : collegeData.getCollege("Saddleback College")->getSouvenirs())
            {
                cout << e.getName() << " " << e.getCost() << "    ";
            }
            cout << endl;
            break;

        case 6: // Test total travel distance
            // Variables
            double totalTravelDistance;

            //Hardcode colleges
            startCollege = "Saddleback College";
            // interestColleges.push_back("Ohio State University");
            // interestColleges.push_back("Northwestern");

            // Determine best route
            bestRoute = collegeData.getBestRoute(startCollege, interestColleges);

            // Find total travel distance of best route
            collegeData.totalTripDistance(bestRoute, totalTravelDistance);

            cout << "Total Travel Distance of the route: " << totalTravelDistance;
            cout << endl;

            interestColleges.clear();
            break;

        case 7: //Initialize list again
            collegeData.initializeDistances(collegeData.getFilePath("input", "inputDistancesAdditional.txt")); //pulls from /input/inputDistancesAdditional.txt
            collegeData.saveToDatabase();
            for (auto e : collegeData.getNames())
            {
                cout << e << endl;
            }
            collegeData.removeCollege(1);
            // collegeData.addSouvenirToCollege("University of Arizona", "Test", 999);
        default:
            break;
        }
    } while (menuChoice);
    // Save data to database
    collegeData.saveToDatabase();
#endif


//test admin window (replace 0 w/ 1)
#if 0
    adminwindow W(collegeData);

    if(W.checkLogin())
    {
        W.show();
    }
#endif

//test summary screen
#if 0
    double totalTravelDistance = 0.0;
    std::vector<std::string> colleges;
    std::vector<int> souvenirsPerCollege;
    int totalSouvenirs = 0;
    std::vector<double> amountSpentPerCollege;
    double totalAmountSpent = 0.0;

    // **TEST MODE FOR SUMMARY UI**
    bool testSummary = true;  // Set this to true to test the summary window
    if (testSummary)
    {
        // **Fake Test Data**
        totalTravelDistance = 345.6;  // Example travel distance

        // Mock college data
        colleges = {"MIT", "Harvard", "Stanford", "UCLA"};

        // Mock souvenir purchases per college
        souvenirsPerCollege = {5, 3, 7, 2};
        totalSouvenirs = 5 + 3 + 7 + 2;

        // Mock amount spent per college
        amountSpentPerCollege = {25.50, 18.75, 40.20, 12.99};
        totalAmountSpent = 25.50 + 18.75 + 40.20 + 12.99;

        // Create and Display Summary UI
        Summary summaryWindow;
        summaryWindow.setTotalTravelDistance(totalTravelDistance);
        summaryWindow.setSouvenirsData(colleges, souvenirsPerCollege, totalSouvenirs);
        summaryWindow.setAmountSpentData(colleges, amountSpentPerCollege, totalAmountSpent);
        summaryWindow.exec();  // Show in modal mode (blocks execution)
    }
#endif
    return a.exec();
}

/**
 * @brief Gets the platform-independent file path to the input data
 * 
 * @details This function determines the appropriate file path to the input data files
 * based on the current execution environment and operating system. It handles differences
 * between Windows and Unix-like systems by constructing appropriate paths.
 *
 * The function:
 * 1. Gets the current executable's path
 * 2. Navigates to the parent directories as needed based on OS
 * 3. Constructs a path to the input data file
 * 
 * @return String containing the full path to the input distances file
 */
string getPathString()
{
    // Get the current executable's path
    std::filesystem::path exePath = std::filesystem::current_path();
    // Get the directory of the program
    //cout << exePath << endl;
    std::filesystem::path exeDir = exePath.parent_path().parent_path();

#ifdef Q_OS_WIN
    exeDir = exePath.parent_path().parent_path();
#else
    exeDir = exePath;
#endif

    //cout << exeDir << endl;
    // Set the current working directory to the program's directory
    // std::filesystem::path current_path(exeDir);
    // Relative path based on this directory
    // This didn't work because we have our exe in another similarly named folder.
    // Leaving the code commented out for future reference
    // std::filesystem::path filePath = "input\\inputDistances.txt";
    //Full path
    std::filesystem::path fullPath = exeDir / "input" / "inputDistances.txt";
    //Full path as a string
    string pathStr = fullPath.string();

    return pathStr;
}

