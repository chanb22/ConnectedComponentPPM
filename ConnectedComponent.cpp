/*
CSC3022F Assignment 3
BLLCHA013
ConnectedComponent implementation file
*/

#include "ConnectedComponent.h"
#include <iostream>

int BLLCHA013::ConnectedComponent::getNumPixels(void) const
{
    std::cout << "ConnectedComponent: getNumPixels() called" << std::endl;
    return numPixels;
}

int BLLCHA013::ConnectedComponent::getID(void) const
{
    std::cout << "ConnectedComponent: getID() called" << std::endl;
    return ID;
}

std::vector<std::pair<int, int>> BLLCHA013::ConnectedComponent::getPixels(void) const
{
    std::cout << "ConnectedComponent: getPixels() called" << std::endl;
    return pixels;
}