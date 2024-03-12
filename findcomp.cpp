/*
CSC3022F Assignment 3
BLLCHA013
Driver file
*/

#include "PGMimageProcessor.h"
#include <iostream>

int main (int argc, char *argv[]) {
    // define variables, some with default values
    unsigned char threshold = 128;
    int minSize = 3;
    int maxSize = -1;
    std::string inputFileName;
    std::string outputFileName = "";
    std::string outputPPMName = "";
    bool printComponentData = false;
    bool writeOutputFile = false;
    bool doBoundingBoxes = false;

    // check if too few arguments
    if (argc < 2) {
        std::cerr << "Error: too few arguments. Please see README.txt for valid arguments." << '\n';
        return 1;
    }

    // check that last argument doesn't start with a "-"
    if (std::string(argv[argc - 1])[0] != '-') {
        inputFileName = std::string(argv[argc - 1]);
    }
    else {
        std::cerr << "Error: must provide input file name as last argument. Please see README.txt for valid arguments." << '\n';
        return 1;
    }

    // run through and check all arguments
    for (int i = 1; i < (argc - 1); i += 2) {
        // check for size argument
        if (std::string(argv[i]) == "-s") {
            // check if sizes actually provided
            if (((i + 1) == (argc - 1)) || ((i + 2) == (argc - 1))) {
                std::cerr << "Error: too few arguments. Please see README.txt for valid arguments." << '\n';
                return 1;
            }

            // get min and max sizes from arguments
            minSize = std::stoi(argv[i + 1]);
            maxSize = std::stoi(argv[i + 2]);
            ++i; // skip an item in args array since -s specifies 2 values before the next argument
            
            // check for valid size range
            if ((minSize < 0) || (minSize > maxSize)) {
                std::cerr << "Error: minSize cannot be greater than maxSize or less than 0. Please see README.txt for valid arguments." << '\n';
                return 1;
            }
        }
        // check for threshold argument
        else if (std::string(argv[i]) == "-t") {
            // check if threshold actually provided
            if ((i + 1) == (argc - 1)) {
                std::cerr << "Error: too few arguments. Please see README.txt for valid arguments." << '\n';
                return 1;
            }

            int thresh = std::stoi(argv[i + 1]);

            // check if threshold in pixel value range
            if ((threshold >= 0) && (threshold <= 255)) {
                threshold = static_cast<unsigned char>(thresh);
            }
            else {
                std::cerr << "Error: Threshold cannot be greater than 255 or less than 0. Please see README.txt for valid arguments." << '\n';
                return 1;
            }
        }
        // check for print argument
        else if (std::string(argv[i]) == "-p") {
            --i; // "-p" argument does not contain an actual argument after it, so don't skip the next argv item
            printComponentData = true;
        }
        // check for write output file argument
        else if (std::string(argv[i]) == "-w") {
            // check if output file actually given
            if ((i + 1) == (argc - 1)) {
                std::cerr << "Error: too few arguments. Please see README.txt for valid arguments." << '\n';
                return 1;
            }

            outputFileName = argv[i + 1];
            writeOutputFile = true;
        }
        // check for bounding box argument
        else if (std::string(argv[i]) == "-b") {
            // check if bounding output file actually given
            if ((i + 1) == (argc - 1)) {
                std::cerr << "Error: too few arguments. Please see README.txt for valid arguments." << '\n';
                return 0;
            }
            outputPPMName = argv[i + 1];
            doBoundingBoxes = true;
        }
    }

    // create new image processor
    BLLCHA013::PGMimageProcessor imageProcessor(inputFileName);
    // run methods to extract and filter components by supplied sizes and threshold
    imageProcessor.extractComponents(threshold, minSize);
    imageProcessor.filterComponentsBySize(minSize, maxSize);

    if (printComponentData) {
        imageProcessor.printComponentDataAll(); // print all component data
        
        // get additional information
        int numComponents = imageProcessor.getComponentCount();
        int smallestComponentSize = imageProcessor.getSmallestSize();
        int largestComponentSize = imageProcessor.getLargestSize();

        // print additional information
        std::cout << "Number of components: " << numComponents << '\n';
        std::cout << "Smallest component size: " << smallestComponentSize << '\n';
        std::cout << "Largest component size: " << largestComponentSize << '\n';
    }

    if (writeOutputFile || doBoundingBoxes) {
        // write output file and get status
        bool success = imageProcessor.writeComponents(outputFileName, outputPPMName);

        // check if writing method returned success and act accordingly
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
