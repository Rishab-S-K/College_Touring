/**
 * @file souvenir.h
 * @brief Header file defining the Souvenir class for the College Touring application
 *
 * @details This file contains the declaration of the Souvenir class, which represents
 * purchasable items available at colleges in the College Touring application.
 * Each souvenir has a name, cost, and quantity that can be modified through setter methods.
 * 
 * @author Doug Kaplan
 * @date 2025-02-07
 *
 * @copyright Copyright (c) 2025 Team Grand Tour
 */

#ifndef SOUVENIR_H
#define SOUVENIR_H

#include <string>
#include <QtSql>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>

/**
 * @class Souvenir
 * @brief Represents a purchasable souvenir item from a college
 * 
 * This class encapsulates information about a souvenir including its name,
 * cost, and the quantity purchased by a user. It provides methods to get and set
 * these properties while maintaining appropriate access restrictions.
 */
class Souvenir
{
private:
    std::string name;    ///< The name of the souvenir item
    double cost;         ///< The cost of the souvenir in dollars
    int quantity;        ///< The quantity of this souvenir purchased by the user

public:
    /**
     * @brief Default constructor
     * 
     * @post A Souvenir object is created with name="Placeholder", cost=0.0, and quantity=0
     */
    Souvenir();

    /**
     * @brief Parameterized constructor
     * 
     * @param[in] name The name of the souvenir
     * @param[in] cost The cost of the souvenir in dollars
     * 
     * @pre cost should be non-negative
     * @post A Souvenir object is created with the specified name and cost, and quantity=0
     */
    Souvenir(const std::string &name, double cost);

    /**
     * @brief Destructor
     * 
     * @post The Souvenir object is properly cleaned up
     */
    ~Souvenir();

    /**
     * @brief Sets the name of the souvenir
     * 
     * This method should be restricted to admin users in future implementations.
     * Currently it allows all users to change the name.
     * 
     * @param[in] name The new name for the souvenir
     * 
     * @pre User should have admin privileges (not currently enforced)
     * @post The souvenir's name will be updated if user has sufficient privileges
     */
    void setName(const std::string& name);

    /**
     * @brief Sets the cost of the souvenir
     * 
     * @param[in] cost The new cost for the souvenir in dollars
     * 
     * @pre cost must be non-negative (>= 0.0)
     * @post The souvenir's cost will be updated if cost is valid, otherwise unchanged
     */
    void setCost(const double cost);

    /**
     * @brief Sets the quantity of the souvenir purchased by the user
     * 
     * @param[in] quantity The new quantity value
     * 
     * @pre quantity must be non-negative (>= 0)
     * @post The souvenir's quantity will be updated if quantity is valid, otherwise unchanged
     */
    void setQuantity(const int quantity);

    /**
     * @brief Increments or decrements the quantity of the souvenir
     * 
     * This method modifies the quantity based on the operation specified.
     * 
     * @param[in] operation 'i' or '+' for increment, 'd' or '-' for decrement
     * 
     * @pre operation must be one of: 'i', '+', 'd', '-'
     * @post If incrementing: quantity will increase by 1
     * @post If decrementing: quantity will decrease by 1 if current quantity > 0, otherwise remain unchanged
     */
    void incrementDecrementQuantity(const char operation);

    /**
     * @brief Gets the name of the souvenir
     * 
     * @return The souvenir name as a string
     * 
     * @post The object state remains unchanged
     */
    std::string getName() const;

    /**
     * @brief Gets the cost of the souvenir
     * 
     * @return The souvenir cost in dollars
     * 
     * @post The object state remains unchanged
     */
    double getCost() const;

    /**
     * @brief Gets the quantity of the souvenir purchased by the user
     * 
     * @return The quantity as an integer
     * 
     * @post The object state remains unchanged
     */
    int getQuantity() const;
};

#endif // SOUVENIR_H
