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
            int numPixels;
            int ID;
            std::vector<std::pair<int, int>> pixels;
        public:
            //ConnectedComponent(); // default constructor
            //ConnectedComponent(); // custom constructor

            //~ConnectedComponent(); // destructor

            //ConnectedComponent(const ConnectedComponent &c); // copy constructor
            //ConnectedComponent(ConnectedComponent &&c); // move constructor

            //ConnectedComponent& operator=(const ConnectedComponent &rhs); // copy assignment operator
            //ConnectedComponent& operator=(ConnectedComponent &&rhs); // move assignment operator
            
            int getNumPixels(void) const;
            int getID(void) const;
            std::vector<std::pair<int, int>> getPixels(void) const;
    };
}

#endif
