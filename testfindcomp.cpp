/*
CSC3022F Assignment 3
BLLCHA013
Unit testing driver file
*/

#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "PGMimageProcessor.h"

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
