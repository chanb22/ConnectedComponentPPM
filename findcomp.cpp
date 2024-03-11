/*
CSC3022F Assignment 3
BLLCHA013
Driver file
*/

#include "PGMimageProcessor.h"

int main (int argc, char *argv[]) {
    // instantiate single instance of PGMimageProcessor on stack

    // temporary hardcoded values for testing
    unsigned char threshold = 128;
    int minValidSize = 3;
    int maxValidSize = 512 * 512;
    std::string inputFileName = "mona512.pgm";
    std::string outputFileName = "output.pgm";

    BLLCHA013::PGMimageProcessor imageProcessor(inputFileName);
    imageProcessor.extractComponents(threshold, minValidSize);
    imageProcessor.filterComponentsBySize(minValidSize, maxValidSize);
    imageProcessor.writeComponents(outputFileName);

    return 0;
}
