/**
 * @file souvenir.cpp
 * @brief Implementation of the Souvenir class for the College Touring application
 *
 * @author Doug Kaplan
 * @date 2025-02-07
 *
 * @copyright Copyright (c) 2025 Team Grand Tour
 */
#include "souvenir.h"

Souvenir::Souvenir()
{
    name = "Placeholder";
    cost = 0.0;
    quantity = 0;
}

Souvenir::Souvenir(const std::string &name, double cost)
{
    this->name = name;
    this->cost = cost;
    quantity = 0; //default to 0 owned by the user at the start
}

Souvenir::~Souvenir()
{
}

void Souvenir::setName(const std::string &name)
{
    // TO-DO:
    // Need to protect this from normal users. Change the
    // if statement to something like if (user.getAcctStatus() == "admin" or 1 or whatever)
    // flag you set to make someone an admin. For now, it will be if(true) so it will function
    // for every user
    if (true)
    {
        this->name = name;
    }
}

void Souvenir::setCost(const double cost)
{
    if(cost >= 0.0)
    {
        this->cost = cost;    
    }
}

void Souvenir::setQuantity(const int quantity)
{
    if(quantity >= 0)
    {
        this->quantity = quantity;
    }
}

void Souvenir::incrementDecrementQuantity(const char operation)
{
    if (operation == 'i' || operation == '+')
    {
        ++quantity;
    }
    else if (operation == 'd' || operation == '-')
    {
        if (quantity > 0)
        {
            --quantity;
        }
    }
}

std::string Souvenir::getName() const
{
    return name;
}

double Souvenir::getCost() const
{
    return cost;
}

int Souvenir::getQuantity() const
{
    return quantity;
}
