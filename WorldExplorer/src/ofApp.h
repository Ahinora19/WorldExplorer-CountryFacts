#pragma once

#include "ofMain.h"
#include "Country.h"

class ofApp : public ofBaseApp {

public:
	void setup();
	void update();
	void draw();

	void keyPressed(int key);
	void mousePressed(int x, int y, int button);

	Country currentCountry;

	string countryName = "";
	string searchMessage = "";
	string capitalName = "";
	string countryRegion = "";
	string countryPopulation = "";
	string currencyName = "";

	ofImage flagImage;
};
