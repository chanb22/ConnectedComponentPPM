/*
CSC3022F Assignment 3
BLLCHA013
PGMimageProcessor header file
*/

#ifndef PGMIMAGEPROCESSOR_H
#define PGMIMAGEPROCESSOR_H

#include "ConnectedComponent.h"

#include <memory>

namespace BLLCHA013 {
    class PGMimageProcessor {
        private:
            // vector of smart pointers to connected components
            std::vector<std::unique_ptr<BLLCHA013::ConnectedComponent>> connectedComponents;

            unsigned char** image; // dynamic 2D array for PGM pixel data
            unsigned char*** imagePPM; // dynamic 3D array for PPM colour pixel data

            int imageWidth, imageHeight;

        public:
            PGMimageProcessor(); // default constructor
            PGMimageProcessor(std::string inputFileName); // custom constructor
            
            ~PGMimageProcessor(); // destructor

            PGMimageProcessor(const PGMimageProcessor& p); // copy constructor
            PGMimageProcessor(PGMimageProcessor&& p); // move constructor

            PGMimageProcessor& operator=(const PGMimageProcessor& rhs); // copy assignment operator
            PGMimageProcessor& operator=(PGMimageProcessor&& rhs); // move assignment operator
            
            /* process the input image to extract all the connected components,
               based on the supplied threshold (0...255) and excluding any components
               of less than the minValidSize. The final number of components that
               you store in your container (after discarding the undersize one)
               must be returned.
            */
            int extractComponents(unsigned char threshold, int minValidSize);

            /* iterate - with an interator - through your container of connected
               components and filter out (remove) all the components which do not
               obey the size criteria passed as arguments. The number remaining
               after this operation should be returned.
            */
            int filterComponentsBySize(int minSize, int maxSize);

            /* create a new PGM file which contains all current components
               (255=component pixel, 0 otherwise) and write this to outFileName as a
               valid PGM. The return value indicates success of operation.
            */
            bool writeComponents(const std::string& outFileName, const std::string& outputPPMName);

            // return number of components
            int getComponentCount(void) const;

            // return number of pixels in largest component
            int getLargestSize(void) const;

            // return number of pixels in smallest component
            int getSmallestSize(void) const;

            /* print the data for a component to std::cout
               see ConnectedComponent class;
               print out to std::cout: component ID, number of pixels
            */
            void printComponentData(const ConnectedComponent& theComponent) const;

            // print the data for all components (uses printComponentData())
            void printComponentDataAll(void) const;

            // return number of pixels above threshold
            int getNumThresholdedPixels(void) const;
    };
}

#endif
