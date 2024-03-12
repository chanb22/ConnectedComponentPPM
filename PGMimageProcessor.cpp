/*
CSC3022F Assignment 3
BLLCHA013
PGMimageProcessor implementation file
*/

#include "PGMimageProcessor.h"

#include <iostream>
#include <fstream>
#include <queue>

// Default Constructor
BLLCHA013::PGMimageProcessor::PGMimageProcessor() : imageHeight(0), imageWidth(0), image(nullptr), imagePPM(nullptr)
{}

// Custom Constructor
BLLCHA013::PGMimageProcessor::PGMimageProcessor(std::string inputFileName)
{
    std::ifstream in(inputFileName, std::ios::binary);
    if (!in) { // check if we could open the file
        std::cerr << "Error: couldn't open input file " << inputFileName << "." << '\n';
        exit(1);
    }

    std::string imageHeader;
    bool isPPM;

    // read the image header (should be P5 or P6)
    in >> imageHeader >> std::ws;
    if (imageHeader == "P5") {
        isPPM = false; // this is a greyscale PGM file
    }
    else if (imageHeader == "P6") {
        isPPM = true; // this is a colour PPM file
    }
    else {
        std::cerr << "Error: only P5 PGM / P6 PPM files are supported." << '\n';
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
        // if not 255, something is wrong, this might not be a valid PGM/PPM file so exit now
        std::cerr << "Error: PGM/PPM file seems to be malformed." << '\n';
        exit(1);
    }

    // new 2D pointer char pixel data array to hold greyscale PGM data
    image = new unsigned char*[imageHeight];
    for (int i = 0; i < imageHeight; ++i) {
        image[i] = new unsigned char[imageWidth];
    }

    // new 3D pointer char pixel data array to hold colour PPM data
    imagePPM = new unsigned char**[imageHeight];
    for (int i = 0; i < imageHeight; ++i) {
        imagePPM[i] = new unsigned char*[imageWidth];
        for (int j = 0; j < imageWidth; ++j) {
            imagePPM[i][j] = new unsigned char[3];
        }
    }

    if (isPPM) {    
        // read in the input colour PPM
        for (int i = 0; i < imageHeight; ++i) {
            for (int j = 0; j < imageWidth; ++j) {
                in.read(reinterpret_cast<char*>(imagePPM[i][j]), 3);
            }
        }

        // convert to greyscale and store in image array
        for (int i = 0; i < imageHeight; ++i) {
            for (int j = 0; j < imageWidth; ++j) {
                // conversion using equivalent luminance formula
                image[i][j] = static_cast<unsigned char>((0.299 * imagePPM[i][j][0]) + (0.587 * imagePPM[i][j][1]) + (0.114 * imagePPM[i][j][2]));
            }
        }
    }

    else {
        // read in the input greyscale PGM
        for (int i = 0; i < imageHeight; ++i) {
            in.read(reinterpret_cast<char*>(image[i]), imageWidth);
        }

        // convert to PPM format and store in imagePPM array
        for (int i = 0; i < imageHeight; ++i) {
            for (int j = 0; j < imageWidth; ++j) {
                for (int k = 0; k < 3; ++k) {
                    // R = G = B = intensity
                    imagePPM[i][j][k] = image[i][j];
                }
            }
        }
    }

    in.close(); // close the file since we are done with it
}

// Destructor
BLLCHA013::PGMimageProcessor::~PGMimageProcessor()
{
    // destroy image array
    if (image != NULL) {
        for (int i = 0; i < imageHeight; ++i) {
            delete[] image[i]; // delete column
        }
        delete[] image; // delete row
    }

    // destroy imagePPM array
    if (imagePPM != NULL) {
        for (int i = 0; i < imageHeight; ++i) {
            for (int j = 0; j < imageWidth; ++j) {
                delete[] imagePPM[i][j]; // delete pixels
            }
            delete[] imagePPM[i]; // delete column
        }
        delete[] imagePPM; // delete row
    }
}

// Copy Constructor
BLLCHA013::PGMimageProcessor::PGMimageProcessor(const PGMimageProcessor& p) : imageHeight(p.imageHeight), imageWidth(p.imageWidth), image(nullptr), imagePPM(nullptr)
{
    if (p.image != nullptr) {
        // allocate new image array
        image = new unsigned char*[imageHeight];
        for (int i = 0; i < imageHeight; ++i) {
            image[i] = new unsigned char[imageWidth];
            for (int j = 0; j < imageWidth; ++j) {
                image[i][j] = p.image[i][j];
            }
        }
    }

    if (p.imagePPM != nullptr) {
        // allocate new imagePPM array
        imagePPM = new unsigned char**[imageHeight];
        for (int i = 0; i < imageHeight; ++i) {
            imagePPM[i] = new unsigned char*[imageWidth];
            for (int j = 0; j < imageWidth; ++j) {
                // 3D array - need subpixel portion to store each pixel's 3 colour values
                imagePPM[i][j] = new unsigned char[3];
                for (int k = 0; k < 3; ++k) {
                    imagePPM[i][j][k] = p.imagePPM[i][j][k];
                }
            }
        }
    }
    
    for (const std::unique_ptr<BLLCHA013::ConnectedComponent>& component : p.connectedComponents) {
        this->connectedComponents.push_back(std::make_unique<BLLCHA013::ConnectedComponent>(*component));
    }
}

BLLCHA013::PGMimageProcessor::PGMimageProcessor(PGMimageProcessor&& p) : connectedComponents(std::move(p.connectedComponents)), image(p.image), imagePPM(p.imagePPM) // move constructor
{
    p.image = nullptr;
    p.imagePPM = nullptr;
}

// Copy Assignment Operator
BLLCHA013::PGMimageProcessor& BLLCHA013::PGMimageProcessor::operator=(const BLLCHA013::PGMimageProcessor& rhs)
{
    if (this != &rhs) {
        this->imageHeight = rhs.imageHeight;
        this->imageWidth = rhs.imageWidth;

        if (this->image != nullptr) {
            for (int i = 0; i < imageHeight; ++i) {
                delete[] image[i]; // delete column
            }
            delete[] image; // delete row
            
            this->image = nullptr;
        }

        if (this->imagePPM != nullptr) {
            for (int i = 0; i < imageHeight; ++i) {
                for (int j = 0; j < imageWidth; ++j) {
                    delete[] imagePPM[i][j]; // delete pixels
                }
                delete[] imagePPM[i]; // delete column
            }
            delete[] imagePPM; // delete row

            this->imagePPM = nullptr;
        }

        if (rhs.image != nullptr) {
            // allocate new image array
            image = new unsigned char*[imageHeight];
            for (int i = 0; i < imageHeight; ++i) {
                image[i] = new unsigned char[imageWidth];
                for (int j = 0; j < imageWidth; ++j) {
                    image[i][j] = rhs.image[i][j];
                }
            }
        }

        if (rhs.imagePPM != nullptr) {
            // allocate new imagePPM array
            imagePPM = new unsigned char**[imageHeight];
            for (int i = 0; i < imageHeight; ++i) {
                imagePPM[i] = new unsigned char*[imageWidth];
                for (int j = 0; j < imageWidth; ++j) {
                    // 3D array - need subpixel portion to store each pixel's 3 colour values
                    imagePPM[i][j] = new unsigned char[3];
                    for (int k = 0; k < 3; ++k) {
                        imagePPM[i][j][k] = rhs.imagePPM[i][j][k];
                    }
                }
            }
        }

        this->connectedComponents.clear(); // clear any current components
        for (const std::unique_ptr<BLLCHA013::ConnectedComponent>& component : rhs.connectedComponents) {
            this->connectedComponents.push_back(std::make_unique<BLLCHA013::ConnectedComponent>(*component));
        }
    }

    return *this;
}

// Move Assignment Operator
BLLCHA013::PGMimageProcessor& BLLCHA013::PGMimageProcessor::operator=(BLLCHA013::PGMimageProcessor&& rhs)
{
    if (this != &rhs) {
        this->imageHeight = rhs.imageHeight;
        this->imageWidth = rhs.imageWidth;

        if (this->image != nullptr) {
            for (int i = 0; i < imageHeight; ++i) {
                delete[] image[i]; // delete column
            }
            delete[] image; // delete row
            
            this->image = nullptr;
        }

        if (this->imagePPM != nullptr) {
            for (int i = 0; i < imageHeight; ++i) {
                for (int j = 0; j < imageWidth; ++j) {
                    delete[] imagePPM[i][j]; // delete pixels
                }
                delete[] imagePPM[i]; // delete column
            }
            delete[] imagePPM; // delete row

            this->imagePPM = nullptr;
        }

        if (rhs.image != nullptr) {
            this->image = rhs.image;
            rhs.image = nullptr;
        }

        if (rhs.imagePPM != nullptr) {
            this->imagePPM = rhs.imagePPM;
            rhs.imagePPM = nullptr;
        }

        this->connectedComponents = std::move(rhs.connectedComponents);
    }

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

    int ID = 0; // start IDs from 0

    for (int i = 0; i < imageHeight; ++i) {
        for (int j = 0; j < imageWidth; ++j) {

            ++ID; // incremement ID (to keep unique)

            if (image[i][j] >= threshold) {
                std::vector<std::pair<int, int>> pixels;

                // arrays of directions to easily test each direction
                int xDirections[] = {-1, 1, 0, 0};
                int yDirections[] = {0, 0, -1, 1};

                // Breadth First Search algorithm
                std::queue<std::pair<int, int>> bfsQueue; // BFS queue
                bfsQueue.push({i, j});
                image[i][j] = static_cast<unsigned char>(0); // set this pixel to 0 so we don't revisit it later

                while (!bfsQueue.empty()) {
                    // get a pixel from the queue
                    std::pair<int, int> pixel = bfsQueue.front();
                    bfsQueue.pop();

                    pixels.push_back(pixel);

                    for (int k = 0; k < 4; ++k) { // check each direction for a neighbour
                        int yNeighbour = pixel.first + yDirections[k];
                        int xNeighbour = pixel.second + xDirections[k];

                        // check if direction has a valid neighbour (avoid going off the edge of the image)
                        if ((xNeighbour >= 0) && (xNeighbour < imageWidth) && (yNeighbour >= 0) && (yNeighbour < imageHeight)) {
                            // check if neighbour isn't 0, and above threshold
                            if ((image[yNeighbour][xNeighbour] != static_cast<unsigned char>(0)) && (image[yNeighbour][xNeighbour] >= threshold)) {
                                bfsQueue.push({yNeighbour, xNeighbour}); // add to BFS queue
                                image[yNeighbour][xNeighbour] = static_cast<unsigned char>(0); // set pixel to 0
                            }
                        }
                    }
                }
                
                // only add component if it is larger than the minimum valid size
                if (pixels.size() >= minValidSize) {
                    std::unique_ptr<BLLCHA013::ConnectedComponent> component(new BLLCHA013::ConnectedComponent(ID, pixels));
                    connectedComponents.push_back(std::move(component));
                }                
            }
        }
    }

    return connectedComponents.size();
}

int BLLCHA013::PGMimageProcessor::filterComponentsBySize(int minSize, int maxSize)
{
    /* iterate - with an interator - through your container of connected
       components and filter out (remove) all the components which do not
       obey the size criteria passed as arguments. The number remaining
       after this operation should be returned.
    */

   // check if "infinite size"
    if (maxSize == -1) {
        // if "infinite" then max size is the total number of pixels in the image
        maxSize = imageHeight * imageWidth;
    }

    // iterate with iterator through container
    std::vector<std::unique_ptr<BLLCHA013::ConnectedComponent>>::iterator ptr;
    for (ptr = connectedComponents.begin(); ptr != connectedComponents.end();) {
        int numPixels = ptr->get()->getNumPixels();
        // remove component if it violates the size boundaries
        if ((numPixels < minSize) || (numPixels > maxSize)) {
            ptr = connectedComponents.erase(ptr);
        }
        else {
            ++ptr; // point to next item in container
        }
    }

    return connectedComponents.size();
}

bool BLLCHA013::PGMimageProcessor::writeComponents(const std::string& outFileName, const std::string& outputPPMName)
{
    /* create a new PGM file which contains all current components
       (255=component pixel, 0 otherwise) and write this to outFileName as a
       valid PGM. The return value indicates success of operation.
    */

    bool doBoundingBoxes = false;
    bool writeOutputPGM = false;

    // check if output is needed
    if (outFileName != "") {
        writeOutputPGM = true;
    }
    if (outputPPMName != "") {
        doBoundingBoxes = true;
    }

    if (doBoundingBoxes) {
        for (const std::unique_ptr<BLLCHA013::ConnectedComponent>& component : connectedComponents ) {
            // get initial y0,x0 and y1,x1 coordinates
            int y0 = component->getPixels()[0].first;
            int x0 = component->getPixels()[0].second;
            int y1 = y0;
            int x1 = x0;

            // find the smallest and largest values to get the corners of the rectangular bounding box
            for (const std::pair<int, int>& pixelPair : component->getPixels()) {
                if (pixelPair.first  < y0) y0 = pixelPair.first;
                if (pixelPair.second < x0) x0 = pixelPair.second;
                if (pixelPair.first  > y1) y1 = pixelPair.first;
                if (pixelPair.second > x1) x1 = pixelPair.second;
            }

            // draw both horizontal bounding box lines (using red colour)
            for (int i = x0; i < x1; ++i) {
                //first line
                imagePPM[y0][i][0] = static_cast<unsigned char>(255);
                imagePPM[y0][i][1] = static_cast<unsigned char>(0);
                imagePPM[y0][i][2] = static_cast<unsigned char>(0);

                //second line
                imagePPM[y1][i][0] = static_cast<unsigned char>(255);
                imagePPM[y1][i][1] = static_cast<unsigned char>(0);
                imagePPM[y1][i][2] = static_cast<unsigned char>(0);
            }

            // draw both vertical bounding box lines (using red colour)
            for (int i = y0; i < y1; ++i) {
                // first line
                imagePPM[i][x0][0] = static_cast<unsigned char>(255);
                imagePPM[i][x0][1] = static_cast<unsigned char>(0);
                imagePPM[i][x0][2] = static_cast<unsigned char>(0);

                // second line
                imagePPM[i][x1][0] = static_cast<unsigned char>(255);
                imagePPM[i][x1][1] = static_cast<unsigned char>(0);
                imagePPM[i][x1][2] = static_cast<unsigned char>(0);
            }
        }
    }

    if (writeOutputPGM) {
        // blank out image to 0 (reusing allocated image memory)
        for (int i = 0; i < imageHeight; ++i) {
            for (int j = 0; j < imageWidth; ++j) {
                image[i][j] = static_cast<unsigned char>(0);
            }
        }

        // set all component pixels to white (255)
        for (const std::unique_ptr<BLLCHA013::ConnectedComponent>& component : connectedComponents ) {
            for (const std::pair<int, int>& pixelPair : component->getPixels()) {
                image[pixelPair.first][pixelPair.second] = static_cast<unsigned char>(255);
            }
        }
    }

    bool badBit = false;

    // write out PGM if requested
    if (writeOutputPGM) {
        std::ofstream out(outFileName, std::ios::binary);
        out << "P5" << '\n'; // greyscale P5 PGM
        out << "# Created by BLLCHA013 findcomp program" << '\n';
        out << imageWidth << ' ' << imageHeight << '\n';
        out << "255" << '\n'; // max pixel value

        // write out image data
        for (int i = 0; i < imageHeight; ++i) {
           out.write(reinterpret_cast<char*>(image[i]), imageWidth);
        }

        out.close();
        badBit = out.bad(); // get bad bit status (used for error reporting)
    }

    // write out bounding box image if requested
    if (doBoundingBoxes) {
        std::ofstream out(outputPPMName, std::ios::binary);
        out << "P6" << '\n'; // colour P6 PPM
        out << "# Created by BLLCHA013 findcomp program" << '\n';
        out << imageWidth << ' ' << imageHeight << '\n';
        out << "255" << '\n'; // max subpixel value

        // write out imagePPM data
        for (int i = 0; i < imageHeight; ++i) {
            for (int j = 0; j < imageWidth; ++j) {
                // handle subpixels (RGB)
                out.write(reinterpret_cast<char*>(imagePPM[i][j]), 3);
            }
        }

        out.close();
        badBit = out.bad(); // get bad bit status (used for error reporting)
    }

    return !badBit;
}

int BLLCHA013::PGMimageProcessor::getComponentCount(void) const
{
    // return number of components
    return connectedComponents.size();
}

int BLLCHA013::PGMimageProcessor::getLargestSize(void) const
{
    // return number of pixels in largest component
    int largest = 0;
    for (std::unique_ptr<BLLCHA013::ConnectedComponent> const &c : connectedComponents) {
        int numPixels = c.get()->getNumPixels();
        // check if this pixel is larger than the current largest
        if (numPixels > largest) {
            largest = numPixels;
        }
    }

    return largest;
}
int BLLCHA013::PGMimageProcessor::getSmallestSize(void) const
{
    // return number of pixels in smallest component
    int smallest = imageWidth * imageHeight;
    for (std::unique_ptr<BLLCHA013::ConnectedComponent> const &c : connectedComponents) {
        int numPixels = c.get()->getNumPixels();
        // check if this pixel is smaller than the current smallest
        if (numPixels < smallest) {
            smallest = numPixels;
        }
    }

    return smallest;
}

void BLLCHA013::PGMimageProcessor::printComponentData(const ConnectedComponent& theComponent) const
{
    /* print the data for a component to std::cout
       see ConnectedComponent class;
       print out to std::cout: component ID, number of pixels
    */
   std::cout << theComponent.getID() << ' ' << theComponent.getNumPixels() << '\n';
}

void BLLCHA013::PGMimageProcessor::printComponentDataAll(void) const
{
    // print out all component data (calls printComponentData() for each component in connectedComponents)
    for (std::unique_ptr<BLLCHA013::ConnectedComponent> const &c : connectedComponents) {
        printComponentData(*c.get());
    }
}

int BLLCHA013::PGMimageProcessor::getNumThresholdedPixels(void) const
{
    // get the total number of thresholded pixels (pixels that are above the threshold)
    
    int numThresholdedPixels = 0;

    for (std::unique_ptr<BLLCHA013::ConnectedComponent> const &c : connectedComponents) {
        numThresholdedPixels += c.get()->getNumPixels();
    }

    return numThresholdedPixels;
}
