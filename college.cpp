/**
 * @file college.cpp
 * @brief Implementation of the College class for the College Touring application
 *
 * @author Doug Kaplan
 * @date 2025-02-07
 *
 * @copyright Copyright (c) 2025 Team Grand Tour
 */
#include "college.h"

College::College()
{
}

College::College(std::string &name)
{
    this->name = name;
}

College::~College()
{
}

void College::setCollegeName(const std::string &name)
{
    this->name = name;
}

void College::addSouvenir(const std::string& name, const double cost)
{
    souvenirs.push_back(Souvenir(name, cost));
}



//Finds the iterator to a specific souvenir by name.
//Allows for method chaining to return or modify the souvenirs for admin use because each souvenir is unique
//ie: [....].findSouvenir("Hat").[whichever souvenir method you want]
/**
 * @brief Finds a souvenir by name in the college's souvenir list
 * 
 * @details The method uses std::find_if with a lambda function to search through
 * the souvenirs list. The lambda captures souvenirName by reference and compares
 * it with each souvenir's name in the list.
 * 
 * The search process works as follows:
 * 1. Lambda searches from souvenirs.begin() through souvenirs.end()
 * 2. For each souvenir, the lambda compares its name with souvenirName
 * 3. If a match is found (lambda returns true), find_if stops and returns that iterator
 * 4. If no match is found, returns souvenirs.end()
 * 
 * @param[in] souvenirName The name of the souvenir to find
 * @return Iterator pointing to the matching souvenir, or souvenirs.end() if not found
 * 
 * @code{.cpp}
 * // Example usage:
 * auto it = college.findSouvenir("Hat");
 * if (it != college.getSouvenirs().end()) {
 *     it->setCost(19.99);  // Modify the found souvenir
 * }
 * @endcode
 */
std::list<Souvenir>::iterator College::findSouvenir(const std::string& souvenirName)
{
    //> This lambda function searches from souvenirs.begin() through souvenirs.end()
    //and uses &souvenirName from this function's scope to compare it to souvenirToCheck's souvenirName
    //If the lambda returns true (it's a match), the find_if stops and sets 'it' to the matching node
    //If the lambda never returns true, 'it' will == souvenirs.end()
    auto it = std::find_if(souvenirs.begin(), souvenirs.end(),
                           [&souvenirName](Souvenir& souvenirToCheck) { return souvenirToCheck.getName() == souvenirName; });

    return it;
}


bool College::removeSouvenir(const std::string& name)
{
    auto it = findSouvenir(name); //Position in the list

    if (it != souvenirs.end())
    {
        souvenirs.erase(it);
        return true;  // Souvenir was found and removed
    }

    return false;  // Souvenir was not found
}


const std::string& College::getCollegeName() const
{
    return name;
}


//Returns the whole list
std::list<Souvenir> College::getSouvenirs() const
{
    return souvenirs;
}

