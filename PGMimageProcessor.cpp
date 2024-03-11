/*
CSC3022F Assignment 3
BLLCHA013
PGMimageProcessor implementation file
*/

#include "PGMimageProcessor.h"

#include <iostream>
#include <fstream>

BLLCHA013::PGMimageProcessor::PGMimageProcessor() // default constructor
{
    std::cout << "PGMimageProcessor: Default constructor called" << std::endl;
}

BLLCHA013::PGMimageProcessor::PGMimageProcessor(std::string inputFileName) // custom constructor
{
    std::cout << "PGMimageProcessor: Custom constructor called" << std::endl;
}

BLLCHA013::PGMimageProcessor::~PGMimageProcessor() // destructor
{
    std::cout << "PGMimageProcessor: Destructor called" << std::endl;
}

BLLCHA013::PGMimageProcessor::PGMimageProcessor(const PGMimageProcessor& p) // copy constructor
{
    std::cout << "PGMimageProcessor: Copy constructor called" << std::endl;

    for (const std::unique_ptr<BLLCHA013::ConnectedComponent>& component : p.connectedComponents) {
        this->connectedComponents.push_back(std::make_unique<BLLCHA013::ConnectedComponent>(*component));
    }

    std::cout << "PGMimageProcessor: Copy constructor finished" << std::endl;
}

BLLCHA013::PGMimageProcessor::PGMimageProcessor(PGMimageProcessor&& p) : connectedComponents(std::move(p.connectedComponents)) // move constructor
{
    std::cout << "PGMimageProcessor: Move constructor called" << std::endl;
}

BLLCHA013::PGMimageProcessor& BLLCHA013::PGMimageProcessor::operator=(const BLLCHA013::PGMimageProcessor& rhs) // copy assignment operator
{
    std::cout << "PGMimageProcessor: Copy assignment operator called" << std::endl;

    if (this != &rhs) {
        this->connectedComponents.clear();
        for (const std::unique_ptr<BLLCHA013::ConnectedComponent>& component : rhs.connectedComponents) {
            this->connectedComponents.push_back(std::make_unique<BLLCHA013::ConnectedComponent>(*component));
        }
    }

    std::cout << "PGMimageProcessor: Copy assignment operator finished" << std::endl;

    return *this;
}

BLLCHA013::PGMimageProcessor& BLLCHA013::PGMimageProcessor::operator=(BLLCHA013::PGMimageProcessor&& rhs) // move assignment operator
{
    std::cout << "PGMimageProcessor: Move assignment operator called" << std::endl;

    if (this != &rhs) {
        this->connectedComponents = std::move(rhs.connectedComponents);
    }

    std::cout << "PGMimageProcessor: Move assignment operator finished" << std::endl;

    return *this;
}

int BLLCHA013::PGMimageProcessor::extractComponents(unsigned char threshold, int minValidSize)
{
    /* process the input image to extract all the connected components,
       based on the supplied threshold (0...255) and excluding any components
       of less than the minValidSize. The final number of components that
       you store in your container (after discarding the undersize one)
       must be returned.
    */
   std::cout << "PGMimageProcessor: extractComponents() called" << std::endl;

   return connectedComponents.size();
}

int BLLCHA013::PGMimageProcessor::filterComponentsBySize(int minSize, int maxSize)
{
    /* iterate - with an interator - through your container of connected
       components and filter out (remove) all the components which do not
       obey the size criteria passed as arguments. The number remaining
       after this operation should be returned.
    */
    std::cout << "PGMimageProcessor: filterComponentsBySize() called" << std::endl;

    std::vector<std::unique_ptr<BLLCHA013::ConnectedComponent>>::iterator ptr;
    for (ptr = connectedComponents.begin(); ptr != connectedComponents.end();) {
        int numPixels = ptr->get()->getNumPixels();
        if ((numPixels < minSize) || (numPixels > maxSize)) {
            ptr = connectedComponents.erase(ptr);
        }
        else {
            ++ptr;
        }
    }

    std::cout << "PGMimageProcessor: filterComponentsBySize() finished" << std::endl;

    return connectedComponents.size();
}

bool BLLCHA013::PGMimageProcessor::writeComponents(const std::string& outFileName)
{
    /* create a new PGM file which contains all current components
       (255=component pixel, 0 otherwise) and write this to outFileName as a
       valid PGM. The return value indicates success of operation.
    */
    std::cout << "PGMimageProcessor: writeComponents() called" << std::endl;

    std::ofstream out(outFileName, std::ios::binary);
    out << "P5" << '\n';
    out << "# Created by BLLCHA013 findcomp program" << '\n';
    out << "512" << ' ' << "512" << '\n';
    out << "255" << '\n';

    //out.write();

    out.close();

    std::cout << "PGMimageProcessor: writeComponents() finished" << std::endl;

    return out.bad();
}

int BLLCHA013::PGMimageProcessor::getComponentCount(void) const
{
    // return number of components
    std::cout << "PGMimageProcessor: getComponentCount() called" << std::endl;
    return connectedComponents.size();
}

int BLLCHA013::PGMimageProcessor::getLargestSize(void) const
{
    // return number of pixels in largest component
    std::cout << "PGMimageProcessor: getLargestSize() called" << std::endl;

    int largest = connectedComponents.front().get()->getNumPixels();
    for (std::unique_ptr<BLLCHA013::ConnectedComponent> const &c : connectedComponents) {
        int numPixels = c.get()->getNumPixels();
        if (numPixels > largest) {
            largest = numPixels;
        }
    }

    std::cout << "PGMimageProcessor: getLargestSize() finished" << std::endl;

    return largest;
}
int BLLCHA013::PGMimageProcessor::getSmallestSize(void) const
{
    // return number of pixels in smallest component
    std::cout << "PGMimageProcessor: getSmallestSize() called" << std::endl;

    int smallest = connectedComponents.front().get()->getNumPixels();
    for (std::unique_ptr<BLLCHA013::ConnectedComponent> const &c : connectedComponents) {
        int numPixels = c.get()->getNumPixels();
        if (numPixels < smallest) {
            smallest = numPixels;
        }
    }

    std::cout << "PGMimageProcessor: getSmallestSize() finished" << std::endl;
    
    return smallest;
}

void BLLCHA013::PGMimageProcessor::printComponentData(const ConnectedComponent& theComponent) const
{
    /* print the data for a component to std::cout
       see ConnectedComponent class;
       print out to std::cout: component ID, number of pixels
    */
   std::cout << "PGMimageProcessor: printComponentData() called" << std::endl;

   std::cout << theComponent.getID() << ' ' << theComponent.getNumPixels() << '\n';

   std::cout << "PGMimageProcessor: printComponentData() finished" << std::endl;
}
