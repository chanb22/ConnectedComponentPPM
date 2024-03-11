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
            ConnectedComponent();
            ~ConnectedComponent();
            
            int getNumPixels(void) const;
            int getID(void) const;
            std::vector<std::pair<int, int>> getPixels(void) const;
    };
}

#endif
