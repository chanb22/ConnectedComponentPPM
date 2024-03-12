/*
CSC3022F Assignment 3
BLLCHA013
PGMimageProcessor implementation file
*/

#include "PGMimageProcessor.h"

#include <iostream>
#include <fstream>
#include <queue>

BLLCHA013::PGMimageProcessor::PGMimageProcessor() : imageHeight(0), imageWidth(0), image(nullptr), imagePPM(nullptr) // default constructor
{}

BLLCHA013::PGMimageProcessor::PGMimageProcessor(std::string inputFileName) // custom constructor
{
    std::ifstream in(inputFileName, std::ios::binary);
    if (!in) { // check if we could open the file
        std::cerr << "Error: couldn't open input file " << inputFileName << "." << '\n';
        exit(1);
    }

    // read the image header (should be P5)
    std::string imageHeader;
    bool isPPM;

    in >> imageHeader >> std::ws;
    if (imageHeader == "P5") {
        isPPM = false;
    }
    else if (imageHeader == "P6") {
        isPPM = true;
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
        // if not 255, something is wrong, this might not be a valid PGM file so exit now
        std::cerr << "Error: PGM/PPM header seems to be malformed." << '\n';
        exit(1);
    }

    // new 2D pointer char pixel data array to hold input image pixel data
    image = new unsigned char*[imageHeight];
    for (int i = 0; i < imageHeight; ++i) {
        image[i] = new unsigned char[imageWidth];
    }

    imagePPM = new unsigned char**[imageHeight];
    for (int i = 0; i < imageHeight; ++i) {
        imagePPM[i] = new unsigned char*[imageWidth];
        for (int j = 0; j < imageWidth; ++j) {
            imagePPM[i][j] = new unsigned char[3];
        }
    }

    if (isPPM) {    
        // read in the input image pixel data
        // using a single read() call for the entire image causes image corruption
        // so instead read each row in one go
        for (int i = 0; i < imageHeight; ++i) {
            for (int j = 0; j < imageWidth; ++j) {
                in.read(reinterpret_cast<char*>(imagePPM[i][j]), 3);
            }
        }

        for (int i = 0; i < imageHeight; ++i) {
            for (int j = 0; j < imageWidth; ++j) {
                image[i][j] = static_cast<unsigned char>((0.299 * imagePPM[i][j][0]) + (0.587 * imagePPM[i][j][1]) + (0.114 * imagePPM[i][j][2]));
            }
        }
    }
    else {
        for (int i = 0; i < imageHeight; ++i) {
            in.read(reinterpret_cast<char*>(image[i]), imageWidth);
        }

        for (int i = 0; i < imageHeight; ++i) {
            for (int j = 0; j < imageWidth; ++j) {
                for (int k = 0; k < 3; ++k) {
                    imagePPM[i][j][k] = image[i][j];
                }
            }
        }
    }

    in.close(); // close the file since we are done with it
}

BLLCHA013::PGMimageProcessor::~PGMimageProcessor() // destructor
{
    if (image != NULL) {
        for (int i = 0; i < imageHeight; ++i) {
            delete[] image[i]; // delete column
        }
        delete[] image; // delete row
    }

    if (imagePPM != NULL) {
        for (int i = 0; i < imageHeight; ++i) {
            for (int j = 0; j < imageWidth; ++j) {
                delete[] imagePPM[i][j];
            }
            delete[] imagePPM[i];
        }
        delete[] imagePPM;
    }
}

BLLCHA013::PGMimageProcessor::PGMimageProcessor(const PGMimageProcessor& p) : imageHeight(p.imageHeight), imageWidth(p.imageWidth), image(nullptr), imagePPM(nullptr) // copy constructor
{
    if (p.image != nullptr) {
        image = new unsigned char*[imageHeight];
        for (int i = 0; i < imageHeight; ++i) {
            image[i] = new unsigned char[imageWidth];
            for (int j = 0; j < imageWidth; ++j) {
                image[i][j] = p.image[i][j];
            }
        }
    }

    if (p.imagePPM != nullptr) {
        imagePPM = new unsigned char**[imageHeight];
        for (int i = 0; i < imageHeight; ++i) {
            imagePPM[i] = new unsigned char*[imageWidth];
            for (int j = 0; j < imageWidth; ++j) {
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

BLLCHA013::PGMimageProcessor& BLLCHA013::PGMimageProcessor::operator=(const BLLCHA013::PGMimageProcessor& rhs) // copy assignment operator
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
                    delete[] imagePPM[i][j];
                }
                delete[] imagePPM[i];
            }
            delete[] imagePPM;

            this->imagePPM = nullptr;
        }

        if (rhs.image != nullptr) {
            image = new unsigned char*[imageHeight];
            for (int i = 0; i < imageHeight; ++i) {
                image[i] = new unsigned char[imageWidth];
                for (int j = 0; j < imageWidth; ++j) {
                    image[i][j] = rhs.image[i][j];
                }
            }
        }

        if (rhs.imagePPM != nullptr) {
            imagePPM = new unsigned char**[imageHeight];
            for (int i = 0; i < imageHeight; ++i) {
                imagePPM[i] = new unsigned char*[imageWidth];
                for (int j = 0; j < imageWidth; ++j) {
                    imagePPM[i][j] = new unsigned char[3];
                    for (int k = 0; k < 3; ++k) {
                        imagePPM[i][j][k] = rhs.imagePPM[i][j][k];
                    }
                }
            }
        }

        this->connectedComponents.clear();
        for (const std::unique_ptr<BLLCHA013::ConnectedComponent>& component : rhs.connectedComponents) {
            this->connectedComponents.push_back(std::make_unique<BLLCHA013::ConnectedComponent>(*component));
        }
    }

    return *this;
}

BLLCHA013::PGMimageProcessor& BLLCHA013::PGMimageProcessor::operator=(BLLCHA013::PGMimageProcessor&& rhs) // move assignment operator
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
                    delete[] imagePPM[i][j];
                }
                delete[] imagePPM[i];
            }
            delete[] imagePPM;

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
                        int yNeighbour = pixel.first + yDirections[k];
                        int xNeighbour = pixel.second + xDirections[k];

                        if ((xNeighbour >= 0) && (xNeighbour < imageWidth) && (yNeighbour >= 0) && (yNeighbour < imageHeight)) {
                            if ((image[yNeighbour][xNeighbour] != static_cast<unsigned char>(0)) && (image[yNeighbour][xNeighbour] >= threshold)) {
                                bfsQueue.push({yNeighbour, xNeighbour});
                                image[yNeighbour][xNeighbour] = static_cast<unsigned char>(0);
                            }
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

    return connectedComponents.size();
}

int BLLCHA013::PGMimageProcessor::filterComponentsBySize(int minSize, int maxSize)
{
    /* iterate - with an interator - through your container of connected
       components and filter out (remove) all the components which do not
       obey the size criteria passed as arguments. The number remaining
       after this operation should be returned.
    */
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
    if (outFileName != "") {
        writeOutputPGM = true;
    }
    if (outputPPMName != "") {
        doBoundingBoxes = true;
    }

    if (doBoundingBoxes) {
        for (const std::unique_ptr<BLLCHA013::ConnectedComponent>& component : connectedComponents ) {
            int y0 = component->getPixels()[0].first;
            int x0 = component->getPixels()[0].second;
            int y1 = y0;
            int x1 = x0;

            for (const std::pair<int, int>& pixelPair : component->getPixels()) {
                if (pixelPair.first  < y0) y0 = pixelPair.first;
                if (pixelPair.second < x0) x0 = pixelPair.second;
                if (pixelPair.first  > y1) y1 = pixelPair.first;
                if (pixelPair.second > x1) x1 = pixelPair.second;
            }

            for (int i = x0; i < x1; ++i) {
                imagePPM[y0][i][0] = static_cast<unsigned char>(255);
                imagePPM[y0][i][1] = static_cast<unsigned char>(0);
                imagePPM[y0][i][2] = static_cast<unsigned char>(0);

                imagePPM[y1][i][0] = static_cast<unsigned char>(255);
                imagePPM[y1][i][1] = static_cast<unsigned char>(0);
                imagePPM[y1][i][2] = static_cast<unsigned char>(0);
            }

            for (int i = y0; i < y1; ++i) {
                imagePPM[i][x0][0] = static_cast<unsigned char>(255);
                imagePPM[i][x0][1] = static_cast<unsigned char>(0);
                imagePPM[i][x0][2] = static_cast<unsigned char>(0);

                imagePPM[i][x1][0] = static_cast<unsigned char>(255);
                imagePPM[i][x1][1] = static_cast<unsigned char>(0);
                imagePPM[i][x1][2] = static_cast<unsigned char>(0);
            }
        }
    }

    if (writeOutputPGM) {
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
    }

    bool badBit = false;

    if (writeOutputPGM) {
        std::ofstream out(outFileName, std::ios::binary);
        out << "P5" << '\n';
        out << "# Created by BLLCHA013 findcomp program" << '\n';
        out << imageWidth << ' ' << imageHeight << '\n';
        out << "255" << '\n';

        for (int i = 0; i < imageHeight; ++i) {
           out.write(reinterpret_cast<char*>(image[i]), imageWidth);
        }
        out.close();
        badBit = out.bad();
    }


    if (doBoundingBoxes) {
        std::ofstream out(outputPPMName, std::ios::binary);
        out << "P6" << '\n';
        out << "# Created by BLLCHA013 findcomp program" << '\n';
        out << imageWidth << ' ' << imageHeight << '\n';
        out << "255" << '\n';

        for (int i = 0; i < imageHeight; ++i) {
            for (int j = 0; j < imageWidth; ++j) {
                out.write(reinterpret_cast<char*>(imagePPM[i][j]), 3);
            }
        }
        out.close();
        badBit = out.bad();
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
    for (std::unique_ptr<BLLCHA013::ConnectedComponent> const &c : connectedComponents) {
        printComponentData(*c.get());
    }
}

int BLLCHA013::PGMimageProcessor::getNumThresholdedPixels(void) const
{
    int numThresholdedPixels = 0;

    for (std::unique_ptr<BLLCHA013::ConnectedComponent> const &c : connectedComponents) {
        numThresholdedPixels += c.get()->getNumPixels();
    }

    return numThresholdedPixels;
}
