/*
CSC3022F Assignment 3
BLLCHA013
ConnectedComponent header file
*/

#ifndef CONNECTEDCOMPONENT_H
#define CONNECTEDCOMPONENT_H

#include <vector>

namespace BLLCHA013 {
    class ConnectedComponent {
        private:
            int ID; // ID of this component
            int numPixels; // number of pixels that make up this component

            std::vector<std::pair<int, int>> pixels; // vector of pairs of int pixel coordinates (y, x)
        public:
            ConnectedComponent(); // default constructor
            ConnectedComponent(int theID, const std::vector<std::pair<int, int>>& thePixels); // custom constructor

            ~ConnectedComponent(); // destructor

            ConnectedComponent(const ConnectedComponent& c); // copy constructor
            ConnectedComponent(ConnectedComponent&& c); // move constructor

            ConnectedComponent& operator=(const ConnectedComponent& rhs); // copy assignment operator
            ConnectedComponent& operator=(ConnectedComponent&& rhs); // move assignment operator
            
            int getNumPixels(void) const; // get the number of pixels this component contains
            int getID(void) const; // get the ID of this component
            std::vector<std::pair<int, int>> getPixels(void) const; // get the actual pixel pairs vector
    };
}

#endif
