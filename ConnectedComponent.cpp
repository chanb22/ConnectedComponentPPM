/*
CSC3022F Assignment 3
BLLCHA013
ConnectedComponent implementation file
*/

#include "ConnectedComponent.h"
#include <iostream>

BLLCHA013::ConnectedComponent::ConnectedComponent() : ID(0), numPixels(0) // default constructor
{
    //std::cout << "ConnectedComponent: Default constructor called" << std::endl;
    //std::cout << "ConnectedComponent: Default constructor finished" << std::endl;
}

BLLCHA013::ConnectedComponent::ConnectedComponent(int theID, const std::vector<std::pair<int, int>>& thePixels) : ID(theID), pixels(thePixels) // custom constructor
{
    //std::cout << "ConnectedComponent: Custom constructor called" << std::endl;

    this->numPixels = pixels.size();

    //std::cout << "ConnectedComponent: Custom constructor finished" << std::endl;
}

BLLCHA013::ConnectedComponent::~ConnectedComponent() // destructor
{
    //std::cout << "ConnectedComponent: Destructor called" << std::endl;
    //std::cout << "ConnectedComponent: Destructor finished" << std::endl;
}

BLLCHA013::ConnectedComponent::ConnectedComponent(const ConnectedComponent& c) : ID(c.ID), numPixels(c.numPixels) // copy constructor
{
    std::cout << "ConnectedComponent: Copy constructor called" << std::endl;

    for (const std::pair<int, int>& pixel : c.pixels) {
        this->pixels.push_back(pixel);
    }

    std::cout << "ConnectedComponent: Copy constructor finished" << std::endl;
}

BLLCHA013::ConnectedComponent::ConnectedComponent(ConnectedComponent&& c) : ID(c.ID), numPixels(c.numPixels), pixels(std::move(c.pixels)) // move constructor
{
    std::cout << "ConnectedComponent: Move constructor called" << std::endl;
    std::cout << "ConnectedComponent: Move constructor finished" << std::endl;
}

BLLCHA013::ConnectedComponent& BLLCHA013::ConnectedComponent::operator=(const BLLCHA013::ConnectedComponent& rhs) // copy assignment operator
{
    std::cout << "ConnectedComponent: Copy assignment operator called" << std::endl;

    if (this != &rhs) {
        this->ID = rhs.ID;
        this->numPixels = rhs.numPixels;
        
        this->pixels.clear();
        for (const std::pair<int, int>& pixel : rhs.pixels) {
            this->pixels.push_back(pixel);
        }
    }

    std::cout << "ConnectedComponent: Copy assignment operator finished" << std::endl;

    return *this;
}

BLLCHA013::ConnectedComponent& BLLCHA013::ConnectedComponent::operator=(BLLCHA013::ConnectedComponent&& rhs) // move assignment operator
{
    std::cout << "ConnectedComponent: Move assignment operator called" << std::endl;

    if (this != &rhs) {
        this->ID = rhs.ID;
        this->numPixels = rhs.numPixels;
        this->pixels = std::move(rhs.pixels);
    }

    std::cout << "ConnectedComponent: Move assignment operator finished" << std::endl;

    return *this;
}

int BLLCHA013::ConnectedComponent::getNumPixels(void) const
{
    std::cout << "ConnectedComponent: getNumPixels() called" << std::endl;
    std::cout << "ConnectedComponent: getNumPixels() finished" << std::endl;
    return numPixels;
}

int BLLCHA013::ConnectedComponent::getID(void) const
{
    std::cout << "ConnectedComponent: getID() called" << std::endl;
    std::cout << "ConnectedComponent: getID() finished" << std::endl;
    return ID;
}

std::vector<std::pair<int, int>> BLLCHA013::ConnectedComponent::getPixels(void) const
{
    std::cout << "ConnectedComponent: getPixels() called" << std::endl;
    std::cout << "ConnectedComponent: getPixels() finished" << std::endl;
    return pixels;
}