/*
CSC3022F Assignment 3
BLLCHA013
Unit testing driver file
*/

#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "PGMimageProcessor.h"

// Test case for ConnectedComponent class
TEST_CASE("ConnectedComponent Unit Tests") {
	SECTION("Default Constructor") {
		BLLCHA013::ConnectedComponent component;
		
		REQUIRE(component.getID() == 0);
		REQUIRE(component.getNumPixels() == 0);
		REQUIRE(component.getPixels().size() == 0);
	}

	SECTION("Custom Constructor") {
        std::vector<std::pair<int, int>> thePixels;
        thePixels.push_back(std::pair<int, int>(12, 13));

		BLLCHA013::ConnectedComponent component(7, thePixels);

		REQUIRE(component.getID() == 7);
		REQUIRE(component.getNumPixels() == 1);
		REQUIRE(component.getPixels()[0].first == 12);
		REQUIRE(component.getPixels()[0].second == 13);
	}

	SECTION("Copy Constructor") {
        std::vector<std::pair<int, int>> thePixels;
        thePixels.push_back(std::pair<int, int>(12, 13));

		BLLCHA013::ConnectedComponent component1(7, thePixels);
		BLLCHA013::ConnectedComponent component2 = component1;

		REQUIRE(component1.getID() == 7);
		REQUIRE(component1.getNumPixels() == 1);
		REQUIRE(component1.getPixels()[0].first == 12);
		REQUIRE(component1.getPixels()[0].second == 13);

		REQUIRE(component2.getID() == 7);
		REQUIRE(component2.getNumPixels() == 1);
		REQUIRE(component2.getPixels()[0].first == 12);
		REQUIRE(component2.getPixels()[0].second == 13);
	}

	SECTION("Copy Assignment Operator") {
        std::vector<std::pair<int, int>> thePixels;
        thePixels.push_back(std::pair<int, int>(12, 13));

		BLLCHA013::ConnectedComponent component1(7, thePixels);
		BLLCHA013::ConnectedComponent component2(component1);

		REQUIRE(component1.getID() == 7);
		REQUIRE(component1.getNumPixels() == 1);
		REQUIRE(component1.getPixels()[0].first == 12);
		REQUIRE(component1.getPixels()[0].second == 13);

		REQUIRE(component2.getID() == 7);
		REQUIRE(component2.getNumPixels() == 1);
		REQUIRE(component2.getPixels()[0].first == 12);
		REQUIRE(component2.getPixels()[0].second == 13);
	}

	SECTION("Move Constructor") {
        std::vector<std::pair<int, int>> thePixels;
        thePixels.push_back(std::pair<int, int>(12, 13));

		BLLCHA013::ConnectedComponent component1(7, thePixels);
		BLLCHA013::ConnectedComponent component2 = std::move(component1);

		REQUIRE(component2.getID() == 7);
		REQUIRE(component2.getNumPixels() == 1);
		REQUIRE(component2.getPixels()[0].first == 12);
		REQUIRE(component2.getPixels()[0].second == 13);
	}

	SECTION("Move Assignment Operator") {
        std::vector<std::pair<int, int>> thePixels;
        thePixels.push_back(std::pair<int, int>(12, 13));

		BLLCHA013::ConnectedComponent component1(7, thePixels);
		BLLCHA013::ConnectedComponent component2;
		component2 = std::move(component1);

		REQUIRE(component2.getID() == 7);
		REQUIRE(component2.getNumPixels() == 1);
		REQUIRE(component2.getPixels()[0].first == 12);
		REQUIRE(component2.getPixels()[0].second == 13);
	}
}

// Test case for PGMimageProcessor class
TEST_CASE("PGMimageProcessor Unit Tests") {
	// Run a battery of tests on PGMimageProcessor.
	// Check for expected state after each method call.
	SECTION("Input Image Battery-Test") {
        BLLCHA013::PGMimageProcessor imageProcessor("chess.pgm");

        REQUIRE(imageProcessor.getComponentCount() == 0);
        REQUIRE(imageProcessor.getLargestSize() == 0);
        REQUIRE(imageProcessor.getSmallestSize() == (609 * 252));
        REQUIRE(imageProcessor.getNumThresholdedPixels() == 0);

        int numComponents = imageProcessor.extractComponents(180, 0);

        REQUIRE(numComponents == 6);
        REQUIRE(imageProcessor.getComponentCount() == 6);
        REQUIRE(imageProcessor.getLargestSize() == 8010);
        REQUIRE(imageProcessor.getSmallestSize() == 4340);
        REQUIRE(imageProcessor.getNumThresholdedPixels() == 39389);

        int numRemainingComponents = imageProcessor.filterComponentsBySize(5000, 7000);

        REQUIRE(numRemainingComponents == 2);
        REQUIRE(imageProcessor.getComponentCount() == 2);
        REQUIRE(imageProcessor.getLargestSize() == 6537);
        REQUIRE(imageProcessor.getSmallestSize() == 5778);
        REQUIRE(imageProcessor.getNumThresholdedPixels() == 12315);

        bool writeSuccess = imageProcessor.writeComponents("testoutput.pgm", "");

        REQUIRE(writeSuccess == true);
        REQUIRE(imageProcessor.getComponentCount() == 2);
        REQUIRE(imageProcessor.getLargestSize() == 6537);
        REQUIRE(imageProcessor.getSmallestSize() == 5778);
        REQUIRE(imageProcessor.getNumThresholdedPixels() == 12315);
	}
}