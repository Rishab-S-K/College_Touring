/**
 * @file college.h
 * @brief Header file defining the College class for the College Touring application
 *
 * @details This file contains the declaration of the College class, which is a core component of 
 * the College Touring application. The College class represents educational institutions 
 * with associated souvenir items that can be purchased by visitors. It provides functionality 
 * for managing college information and the souvenirs available at each college.
 *
 * The class implements a composition relationship with the Souvenir class, storing and
 * managing a collection of Souvenir objects. It provides methods for adding, removing,
 * and finding souvenirs, as well as basic college information management.
 *
 * @author Doug Kaplan
 * @date 2025-02-07
 *
 * @copyright Copyright (c) 2025 Team Grand Tour
 */

#ifndef COLLEGE_H
#define COLLEGE_H

#include <list> //For private: souvenirs
#include <string>
#include <algorithm> //For souvenir admin functions. find_if gets used in findSouvenir
#include "souvenir.h"

/**
 * @class College
 * @brief Represents a college with a name and collection of souvenirs.
 * 
 * This class manages all information related to a single college including 
 * its name and a list of souvenirs that can be purchased at the college.
 * It provides functionality to add, remove, and find souvenirs as well as
 * basic college information management.
 */
class College
{
public:
    /**
     * @brief Default constructor
     * 
     * Initializes an empty College object with no name and no souvenirs.
     * 
     * @post A College object is created with an empty name and empty souvenirs list
     */
    College();
    
    /**
     * @brief Constructor with name parameter
     * 
     * @param[in] name The name of the college to initialize
     * 
     * @pre name should be a valid college name
     * @post A College object is created with the specified name and an empty souvenirs list
     */
    College(std::string &name);
    
    /**
     * @brief Destructor
     * 
     * @post All resources associated with the College object are properly freed
     */
    ~College();

    // ------------------College Admin functions------------------

    /**
     * @brief Sets the name of the college
     * 
     * @param[in] name The new name to assign to the college
     * 
     * @pre name should be a valid, non-empty string
     * @post The college's name is updated to the specified value
     */
    void setCollegeName(const std::string &name);

    //------------------Souvenir List Admin functions------------------
    
    /**
     * @brief Adds a new souvenir to the college's souvenir list
     * 
     * @param[in] name The name of the souvenir to add
     * @param[in] cost The cost/price of the souvenir
     * 
     * @pre cost must be non-negative (>= 0.0)
     * @post A new Souvenir with the specified name and cost is added to the college's souvenirs list
     * 
     * @see Souvenir - The class that represents individual souvenirs
     */
    void addSouvenir(const std::string& name, const double cost);

    /**
     * @brief Removes a souvenir from the college's souvenir list
     * 
     * @param[in] name The name of the souvenir to remove
     * @return true if the souvenir was found and removed, false otherwise
     * 
     * @pre name should be a valid souvenir name
     * @post If the souvenir exists, it will be removed from the list and true is returned.
     *       If the souvenir doesn't exist, the list remains unchanged and false is returned.
     * 
     * @see findSouvenir() - Method used internally to locate the souvenir
     */
    bool removeSouvenir(const std::string& name); //If the souvenir is found, returns true and removes it from private member 'souvenirs'. Otherwise returns false

    /**
     * @note Souvenir Administration
     * 
     * Administrative functions to modify individual souvenirs are located within the Souvenir class itself.
     * The findSouvenir() method in this class can be used to locate specific Souvenir objects in the list
     * for modification through method chaining. Make sure to use arrows for souvenir functions.
     * 
     * Example usage:
     * @code{.cpp}
     * collegeManagerObj.getCollege("Northwestern")->findSouvenir("Hat")->setName("Festive Hat");
     * collegeManagerObj.getCollege("Northwestern")->findSouvenir("Hat")->setCost(5.5);
     * collegeManagerObj.getCollege("Northwestern")->findSouvenir("Hat")->setQuantity(2);
     * @endcode
     * 
     * This design separates the responsibilities between classes while maintaining a 
     * convenient interface for souvenir modification.
     */

    //------------------Accessors------------------
    /**
     * @brief Gets the name of the college
     * 
     * @return The college name as a string reference
     * 
     * @post The object state remains unchanged
     */
    const std::string& getCollegeName() const;


    /**
     * @brief Gets the complete list of souvenirs available at this college
     * 
     * @return A list of all Souvenir objects
     * 
     * @post The object state remains unchanged unless the user modifies with Souvenir class methods
     * @warning The list that is returned is the actual list of souvenirs, not a copy to allow for manipulation of Souvenir objects
     */
    std::list<Souvenir> getSouvenirs() const; //Returns the whole list
    
    /**
     * @brief Finds a souvenir by name in the college's souvenir list
     * 
     * This method is not const because it returns an iterator that can be used
     * to modify the souvenir. This enables method chaining for souvenir modifications.
     * 
     * @param[in] souvenirName The name of the souvenir to find
     * @return Iterator to the found souvenir, or end() if not found
     * 
     * @pre souvenirName should be a valid string
     * @post The iterator pointing to the found souvenir is returned, or souvenirs.end() if not found
     *       The souvenirs list is not modified
     * 
     * @see Souvenir - The class that represents individual souvenirs
     * @see std::find_if - Standard algorithm used for searching the list. More explanation in .cpp file.
     */
    std::list<Souvenir>::iterator findSouvenir(const std::string& souvenirName); //Finds iterator position of a Souvenir by name. Not const b/c used when method chaining to modify college
private:
    std::string name;              ///< The name of the college
    std::list<Souvenir> souvenirs; ///< Collection of souvenirs available at this college
};

#endif // COLLEGE_H
