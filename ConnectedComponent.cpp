/*
CSC3022F Assignment 3
BLLCHA013
ConnectedComponent implementation file
*/

#include "ConnectedComponent.h"

// Default Constructor
BLLCHA013::ConnectedComponent::ConnectedComponent() : ID(0), numPixels(0)
{}

// Custom Constructor
BLLCHA013::ConnectedComponent::ConnectedComponent(int theID, const std::vector<std::pair<int, int>>& thePixels) : ID(theID), pixels(thePixels)
{
    this->numPixels = pixels.size();
}

// Destructor
BLLCHA013::ConnectedComponent::~ConnectedComponent()
{}

// Copy Constructor
BLLCHA013::ConnectedComponent::ConnectedComponent(const ConnectedComponent& c) : ID(c.ID), numPixels(c.numPixels)
{
    for (const std::pair<int, int>& pixel : c.pixels) {
        this->pixels.push_back(pixel);
    }
}

// Move Constructor
BLLCHA013::ConnectedComponent::ConnectedComponent(ConnectedComponent&& c) : ID(c.ID), numPixels(c.numPixels), pixels(std::move(c.pixels))
{}

// Copy Assignment Operator
BLLCHA013::ConnectedComponent& BLLCHA013::ConnectedComponent::operator=(const BLLCHA013::ConnectedComponent& rhs)
{
    if (this != &rhs) {
        this->ID = rhs.ID;
        this->numPixels = rhs.numPixels;
        
        this->pixels.clear();
        for (const std::pair<int, int>& pixel : rhs.pixels) {
            this->pixels.push_back(pixel);
        }
    }

    return *this;
}

// Move Assignment Operator
BLLCHA013::ConnectedComponent& BLLCHA013::ConnectedComponent::operator=(BLLCHA013::ConnectedComponent&& rhs)
{
    if (this != &rhs) {
        this->ID = rhs.ID;
        this->numPixels = rhs.numPixels;
        this->pixels = std::move(rhs.pixels);
    }

    return *this;
}

int BLLCHA013::ConnectedComponent::getNumPixels(void) const
{
    return numPixels;
}

int BLLCHA013::ConnectedComponent::getID(void) const
{
    return ID;
}

std::vector<std::pair<int, int>> BLLCHA013::ConnectedComponent::getPixels(void) const
{
    return pixels;
}