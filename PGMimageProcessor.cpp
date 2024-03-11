/*
CSC3022F Assignment 3
BLLCHA013
PGMimageProcessor implementation file
*/

#include "PGMimageProcessor.h"

#include <iostream>
#include <fstream>
#include <queue>

BLLCHA013::PGMimageProcessor::PGMimageProcessor() // default constructor
{
    std::cout << "PGMimageProcessor: Default constructor called" << std::endl;
    std::cout << "PGMimageProcessor: Default constructor finished" << std::endl;
}

BLLCHA013::PGMimageProcessor::PGMimageProcessor(std::string inputFileName) // custom constructor
{
    std::cout << "PGMimageProcessor: Custom constructor called" << std::endl;

    std::ifstream in(inputFileName, std::ios::binary);
    if (!in) { // check if we could open the file
        std::cerr << "Error: couldn't open input file " << inputFileName << "." << '\n';
        exit(1);
    }

    // read the image header (should be P5)
    std::string imageHeader;
    in >> imageHeader >> std::ws;
    if (imageHeader != "P5") {
        std::cerr << "Error: only P5 PGM files are supported." << '\n';
        exit(1);
    }

    // read and discard any comment lines
    in >> imageHeader >> std::ws;
    while (imageHeader[0] == '#') {
        std::getline(in, imageHeader);
        in >> imageHeader >> std::ws;
    }

    // read the image width and height
    imageWidth = std::stoi(imageHeader); // convert to int
    in >> imageHeight >> std::ws;
    in >> imageHeader >> std::ws;

    // check if the last part of the header was 255 (indicates max pixel value)
    if (imageHeader != "255") {
        // if not 255, something is wrong, this might not be a valid PGM file so exit now
        std::cerr << "Error: PGM header seems to be malformed." << '\n';
        exit(1);
    }

    // new 2D pointer char pixel data array to hold input image pixel data
    image = new unsigned char*[imageHeight];
    for (int i = 0; i < imageHeight; ++i) {
        image[i] = new unsigned char[imageWidth];
    }

    // read in the input image pixel data
    // using a single read() call for the entire image causes image corruption
    // so instead read each row in one go
    for (int i = 0; i < imageHeight; ++i) {
        in.read(reinterpret_cast<char*>(image[i]), imageWidth);
    }
    in.close(); // close the file since we are done with it

    std::cout << "PGMimageProcessor: Custom constructor finished" << std::endl;
}

BLLCHA013::PGMimageProcessor::~PGMimageProcessor() // destructor
{
    std::cout << "PGMimageProcessor: Destructor called" << std::endl;

    if (image != NULL) {
        for (int i = 0; i < imageHeight; ++i) {
            delete[] image[i]; // delete column
        }
        delete[] image; // delete row
    }

    std::cout << "PGMimageProcessor: Destructor finished" << std::endl;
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
    std::cout << "PGMimageProcessor: Move constructor finished" << std::endl;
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

    int ID = 0;
    for (int i = 0; i < imageHeight; ++i) {
        for (int j = 0; j < imageWidth; ++j) {
            ++ID;

            if (image[i][j] >= threshold) {
                std::vector<std::pair<int, int>> pixels;

                int xDirections[] = {-1, 1, 0, 0};
                int yDirections[] = {0, 0, -1, 1};

                std::queue<std::pair<int, int>> bfsQueue;
                bfsQueue.push({i, j});
                image[i][j] = static_cast<unsigned char>(0);

                while (!bfsQueue.empty()) {
                    std::pair<int, int> pixel = bfsQueue.front();
                    bfsQueue.pop();

                    pixels.push_back(pixel);

                    for (int k = 0; k < 4; ++k) {
                        int xNeighbour = pixel.first + xDirections[k];
                        int yNeighbour = pixel.second + yDirections[k];

                        if ((xNeighbour >= static_cast<unsigned char>(0)) && (xNeighbour < imageWidth)
                        && (yNeighbour >= static_cast<unsigned char>(0)) && (yNeighbour < imageHeight)
                        && (image[xNeighbour][yNeighbour] != static_cast<unsigned char>(0))
                        && (image[xNeighbour][yNeighbour] >= threshold)) {
                            bfsQueue.push({xNeighbour, yNeighbour});
                            image[xNeighbour][yNeighbour] = static_cast<unsigned char>(0);
                        }
                    }
                }
                
                if (pixels.size() >= minValidSize) {
                    std::unique_ptr<BLLCHA013::ConnectedComponent> component(new BLLCHA013::ConnectedComponent(ID, pixels));
                    connectedComponents.push_back(std::move(component));
                }                
            }
        }
    }

   std::cout << "PGMimageProcessor: extractComponents() finished" << std::endl;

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

    if (maxSize == -1) {
        maxSize = imageHeight * imageWidth;
    }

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

    // blank out image (reusing allocated image memory)
    for (int i = 0; i < imageHeight; ++i) {
        for (int j = 0; j < imageWidth; ++j) {
            image[i][j] = static_cast<unsigned char>(0);
        }
    }

    for (const std::unique_ptr<BLLCHA013::ConnectedComponent>& component : connectedComponents ) {
        for (const std::pair<int, int>& pixelPair : component->getPixels()) {
            image[pixelPair.first][pixelPair.second] = static_cast<unsigned char>(255);
        }
    }

    std::ofstream out(outFileName, std::ios::binary);
    out << "P5" << '\n';
    out << "# Created by BLLCHA013 findcomp program" << '\n';
    out << imageWidth << ' ' << imageHeight << '\n';
    out << "255" << '\n';

    for (int i = 0; i < imageHeight; ++i) {
       out.write(reinterpret_cast<char*>(image[i]), imageWidth);
    }

    out.close();

    std::cout << "PGMimageProcessor: writeComponents() finished" << std::endl;

    return out.bad();
}

int BLLCHA013::PGMimageProcessor::getComponentCount(void) const
{
    // return number of components
    std::cout << "PGMimageProcessor: getComponentCount() called" << std::endl;
    std::cout << "PGMimageProcessor: getComponentCount() finished" << std::endl;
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
