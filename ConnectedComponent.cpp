/*
CSC3022F Assignment 3
BLLCHA013
ConnectedComponent implementation file
*/

#include "ConnectedComponent.h"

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