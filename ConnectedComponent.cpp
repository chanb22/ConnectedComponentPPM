/*
CSC3022F Assignment 3
BLLCHA013
ConnectedComponent implementation file
*/

#include "ConnectedComponent.h"

BLLCHA013::ConnectedComponent::ConnectedComponent() : ID(0), numPixels(0) // default constructor
{}

BLLCHA013::ConnectedComponent::ConnectedComponent(int theID, const std::vector<std::pair<int, int>>& thePixels) : ID(theID), pixels(thePixels) // custom constructor
{
    this->numPixels = pixels.size();
}

BLLCHA013::ConnectedComponent::~ConnectedComponent() // destructor
{}

BLLCHA013::ConnectedComponent::ConnectedComponent(const ConnectedComponent& c) : ID(c.ID), numPixels(c.numPixels) // copy constructor
{
    for (const std::pair<int, int>& pixel : c.pixels) {
        this->pixels.push_back(pixel);
    }
}

BLLCHA013::ConnectedComponent::ConnectedComponent(ConnectedComponent&& c) : ID(c.ID), numPixels(c.numPixels), pixels(std::move(c.pixels)) // move constructor
{}

BLLCHA013::ConnectedComponent& BLLCHA013::ConnectedComponent::operator=(const BLLCHA013::ConnectedComponent& rhs) // copy assignment operator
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

BLLCHA013::ConnectedComponent& BLLCHA013::ConnectedComponent::operator=(BLLCHA013::ConnectedComponent&& rhs) // move assignment operator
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