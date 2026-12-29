
#include "ofApp.h"

string apiKey;

void ofApp::setup() {
	ofSetWindowTitle("World Explorer - Country Facts");
	ofSetWindowShape(900, 650);

	ofBuffer keyFile = ofBufferFromFile("api_key.txt");
	apiKey = keyFile.getText();

	ofStringReplace(apiKey, "REST_COUNTRIES_API_KEY=", "");
	ofStringReplace(apiKey, "\n", "");
	ofStringReplace(apiKey, "\r", "");
}

void ofApp::update() {
}

void ofApp::draw() {

	ofBackground(12, 20, 42);

	ofSetColor(255, 255, 255);
	ofDrawBitmapString("WORLD EXPLORER", 50, 55);

	ofSetColor(130, 190, 230);
	ofDrawBitmapString("Discover countries around the world", 50, 80);

	ofSetColor(210, 225, 245);
	ofDrawBitmapString("ENTER A COUNTRY", 50, 125);

	ofSetColor(28, 43, 72);
	ofDrawRectangle(50, 140, 490, 48);

	ofSetColor(255, 255, 255);
	ofDrawBitmapString(countryName, 65, 169);

	ofSetColor(36, 107, 253);
	ofDrawRectangle(555, 140, 135, 48);

	ofSetColor(255, 255, 255);
	ofDrawBitmapString("SEARCH", 595, 169);

	ofSetColor(170, 55, 80);
	ofDrawRectangle(705, 140, 135, 48);

	ofSetColor(255, 255, 255);
	ofDrawBitmapString("CLEAR", 748, 169);

	ofSetColor(90, 220, 190);
	ofDrawBitmapString(searchMessage, 50, 225);

	ofSetColor(23, 37, 65);
	ofDrawRectangle(50, 250, 250, 300);

	ofSetColor(120, 190, 230);
	ofDrawBitmapString("COUNTRY FLAG", 75, 285);

	if (flagImage.isAllocated()) {
		flagImage.draw(75, 325, 200, 130);
	} else {
		ofSetColor(150, 165, 190);
		ofDrawBitmapString("Search for a country", 85, 390);
	}

	ofSetColor(23, 37, 65);
	ofDrawRectangle(330, 250, 245, 135);
	ofDrawRectangle(595, 250, 245, 135);
	ofDrawRectangle(330, 405, 245, 135);
	ofDrawRectangle(595, 405, 245, 135);

	ofSetColor(120, 190, 230);
	ofDrawBitmapString("CAPITAL", 350, 285);
	ofDrawBitmapString("REGION", 615, 285);
	ofDrawBitmapString("POPULATION", 350, 440);
	ofDrawBitmapString("CURRENCY", 615, 440);

	ofSetColor(255, 255, 255);
	ofDrawBitmapString(capitalName, 350, 325);
	ofDrawBitmapString(countryRegion, 615, 325);
	ofDrawBitmapString(countryPopulation, 350, 480);
	ofDrawBitmapString(currencyName, 615, 480);

	ofSetColor(110, 135, 170);
	ofDrawBitmapString("WORLD EXPLORER | COUNTRY FACTS", 50, 610);
}

void ofApp::keyPressed(int key) {

	if (key == OF_KEY_BACKSPACE) {
		if (!countryName.empty()) {
			countryName.pop_back();
		}
	}
	else if (key >= 32 && key <= 126) {
		countryName += (char)key;
	}
}

void ofApp::mousePressed(int x, int y, int button) {

	// CLEAR button
	if (x >= 705 && x <= 840 && y >= 140 && y <= 188) {

		countryName = "";
		searchMessage = "";
		capitalName = "";
		countryRegion = "";
		countryPopulation = "";
		currencyName = "";

		currentCountry.clear();
		flagImage.clear();

		return;
	}

	// SEARCH button
	if (x >= 555 && x <= 690 && y >= 140 && y <= 188) {

		if (countryName.empty()) {
			searchMessage = "Please enter a country name.";
			return;
		}

		currentCountry.clear();
		flagImage.clear();

		capitalName = "";
		countryRegion = "";
		countryPopulation = "";
		currencyName = "";

		string country = countryName;
		ofStringReplace(country, " ", "%20");

		string url =
			"https://api.restcountries.com/countries/v5?q=" + country;

		ofHttpRequest request(url, "country_search");
		request.headers["Authorization"] = "Bearer " + apiKey;

		ofURLFileLoader loader;
		ofHttpResponse response = loader.handleRequest(request);

		if (response.status == 200) {

			try {

				ofJson result =
					ofJson::parse(response.data.getText());

				if (result.contains("data") &&
					result["data"].contains("objects") &&
					!result["data"]["objects"].empty()) {

					ofJson countryData =
						result["data"]["objects"][0];

					// Store information in the Country object
					currentCountry.name =
						countryData["names"]["common"].get<string>();

					currentCountry.capital = "Not available";

					if (countryData.contains("capitals") &&
						countryData["capitals"].is_array() &&
						!countryData["capitals"].empty()) {

						currentCountry.capital =
							countryData["capitals"][0]["name"].get<string>();
					}

					currentCountry.region =
						countryData.value("region", string("Not available"));

					currentCountry.population =
						ofToString(countryData.value("population", 0LL));

					currentCountry.currency = "Not available";

					if (countryData.contains("currencies") &&
						countryData["currencies"].is_array() &&
						!countryData["currencies"].empty()) {

						currentCountry.currency =
							countryData["currencies"][0]["name"].get<string>();
					}

					// Copy stored information to the display variables
					capitalName = currentCountry.capital;
					countryRegion = currentCountry.region;
					countryPopulation = currentCountry.population;
					currencyName = currentCountry.currency;

					if (countryData.contains("flag") &&
						countryData["flag"].contains("url_png")) {

						currentCountry.flagUrl =
							countryData["flag"]["url_png"].get<string>();

						ofHttpRequest flagRequest(
							currentCountry.flagUrl, "flag_image");

						ofHttpResponse flagResponse =
							loader.handleRequest(flagRequest);

						if (flagResponse.status == 200) {
							flagImage.load(flagResponse.data);
						}
					}

					searchMessage =
						"Country found: " + currentCountry.name;

				} else {
					searchMessage = "Country not found.";
				}

			} catch (const std::exception& e) {

				searchMessage =
					"Could not read country information.";

				ofLogError() << e.what();
			}

		} else {

			searchMessage =
				"API error: " + ofToString(response.status);
		}
	}
}
