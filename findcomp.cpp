/*
CSC3022F Assignment 3
BLLCHA013
Driver file
*/

#include "PGMimageProcessor.h"
#include <iostream>

int main (int argc, char *argv[]) {
    unsigned char threshold = 128;
    int minSize = 3;
    int maxSize = -1;
    std::string inputFileName;
    std::string outputFileName = "";
    std::string outputPPMName = "";
    bool printComponentData = false;
    bool writeOutputFile = false;
    bool doBoundingBoxes = false;

    if (argc < 2) {
        std::cerr << "Error: too few arguments. Please see README.txt for valid arguments." << '\n';
        return 1;
    }

    if (std::string(argv[argc - 1])[0] != '-') {
        inputFileName = std::string(argv[argc - 1]);
    }
    else {
        std::cerr << "Error: must provide input file name as last argument. Please see README.txt for valid arguments." << '\n';
        return 1;
    }

    for (int i = 1; i < (argc - 1); i += 2) {
        if (std::string(argv[i]) == "-s") {
            if (((i + 1) == (argc - 1)) || ((i + 2) == (argc - 1))) {
                std::cerr << "Error: too few arguments. Please see README.txt for valid arguments." << '\n';
                return 1;
            }
            minSize = std::stoi(argv[i + 1]);
            maxSize = std::stoi(argv[i + 2]);
            ++i;
            
            if ((minSize < 0) || (minSize > maxSize)) {
                std::cerr << "Error: minSize cannot be greater than maxSize or less than 0. Please see README.txt for valid arguments." << '\n';
                return 1;
            }
        }
        else if (std::string(argv[i]) == "-t") {
            if ((i + 1) == (argc - 1)) {
                std::cerr << "Error: too few arguments. Please see README.txt for valid arguments." << '\n';
                return 1;
            }
            int thresh = std::stoi(argv[i + 1]);

            if ((threshold >= 0) && (threshold <= 255)) {
                threshold = static_cast<unsigned char>(thresh);
            }
            else {
                std::cerr << "Error: Threshold cannot be greater than 255 or less than 0. Please see README.txt for valid arguments." << '\n';
                return 1;
            }
        }
        else if (std::string(argv[i]) == "-p") {
            --i;
            printComponentData = true;
        }
        else if (std::string(argv[i]) == "-w") {
            if ((i + 1) == (argc - 1)) {
                std::cerr << "Error: too few arguments. Please see README.txt for valid arguments." << '\n';
                return 1;
            }
            outputFileName = argv[i + 1];
            writeOutputFile = true;
        }
        else if (std::string(argv[i]) == "-b") {
            if ((i + 1) == (argc - 1)) {
                std::cerr << "Error: too few arguments. Please see README.txt for valid arguments." << '\n';
                return 0;
            }
            outputPPMName = argv[i + 1];
            doBoundingBoxes = true;
        }
    }

    BLLCHA013::PGMimageProcessor imageProcessor(inputFileName);
    imageProcessor.extractComponents(threshold, minSize);
    imageProcessor.filterComponentsBySize(minSize, maxSize);

    if (printComponentData) {
        imageProcessor.printComponentDataAll();
        
        int numComponents = imageProcessor.getComponentCount();
        int smallestComponentSize = imageProcessor.getSmallestSize();
        int largestComponentSize = imageProcessor.getLargestSize();

        std::cout << "Number of components: " << numComponents << '\n';
        std::cout << "Smallest component size: " << smallestComponentSize << '\n';
        std::cout << "Largest component size: " << largestComponentSize << '\n';
    }

    if (writeOutputFile || doBoundingBoxes) {
        bool success = imageProcessor.writeComponents(outputFileName, outputPPMName);
        if (success) {
            return 0;
        }
        else {
            std::cerr << "Error: an error occurred while trying to write the output file." << '\n';
            return 1;
        }
    }

    return 0;
}
