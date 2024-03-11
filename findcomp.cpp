/*
CSC3022F Assignment 3
BLLCHA013
Driver file
*/

#include "PGMimageProcessor.h"
#include <iostream>

int main (int argc, char *argv[]) {
    // instantiate single instance of PGMimageProcessor on stack

    // temporary hardcoded values for testing
    unsigned char threshold = 128;
    int minValidSize = 3;
    int maxValidSize = 512 * 512;
    std::string inputFileName = "mona512.pgm";
    std::string outputFileName = "output.pgm";

    BLLCHA013::PGMimageProcessor imageProcessor(inputFileName);
    int num = imageProcessor.extractComponents(threshold, minValidSize);
    int remaining = imageProcessor.filterComponentsBySize(minValidSize, maxValidSize);
    imageProcessor.writeComponents(outputFileName);

    std::cout << num << ' ' << remaining << '\n';

    return 0;
}
