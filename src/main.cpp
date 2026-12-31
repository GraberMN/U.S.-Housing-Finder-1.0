#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>
#include "Listing.h"
#include "HashMap.h"
#include "Set.h"

string toLowercase(string text){
    for (size_t i = 0; i < text.length(); i++){
        text[i] = (char)tolower((unsigned char)text[i]);
    }
    return text;
}

string trim(string text){
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == string::npos){
        return "";
    }
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

string readLine(string prompt){
    cout << prompt;
    string line;
    if (!getline(cin, line)){
        cout << endl;
        cout << "Thank you for using our U.S. Housing Finder 1.0!" << endl;
        exit(0);
    }
    return trim(line);
}

int readInt(string prompt){
    while (true){
        string line = readLine(prompt);
        try{
            size_t pos = 0;
            int value = stoi(line, &pos);
            if (pos == line.length() && value >= 0){
                return value;
            }
        }
        catch (...){
        }
        cout << "Invalid input. Please enter a whole number that is 0 or greater." << endl;
    }
}

double readDouble(string prompt){
    while (true){
        string line = readLine(prompt);
        try{
            size_t pos = 0;
            double value = stod(line, &pos);
            if (pos == line.length() && value >= 0){
                return value;
            }
        }
        catch (...){
        }
        cout << "Invalid input. Please enter a number that is 0 or greater (e.g., 1.5)." << endl;
    }
}

void readRange(string name, string unit, int& lower, int& upper){
    while (true){
        lower = readInt("Enter the lowest " + name + unit + ": ");
        upper = readInt("Enter the highest " + name + unit + ": ");
        if (lower <= upper){
            return;
        }
        cout << "The lowest " << name << " cannot be higher than the highest " << name << ". Please try again." << endl;
    }
}

string readType(){
    return toLowercase(readLine("Enter a housing type (apartment, house, townhouse, condo, duplex, manufactured, cottage/cabin, loft, flat, in-law, land, assisted living): "));
}

string readState(){
    while (true){
        string state = toLowercase(readLine("Enter a state (2-letter lowercase abbreviation, e.g., ca): "));
        if (state.length() == 2 && isalpha((unsigned char)state[0]) && isalpha((unsigned char)state[1])){
            return state;
        }
        cout << "Invalid input. Please enter exactly 2 letters (e.g., ca)." << endl;
    }
}

void printMenu(bool usingSet){
    cout << "==================================================" << endl;
    cout << "             U.S. HOUSING FINDER 1.0" << endl;
    cout << "==================================================" << endl;
    cout << "       By Mateo Graber and Jovani Francois" << endl;
    cout << endl;
    cout << "  Current data structure: " << (usingSet ? "Set" : "Map") << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "  1. Search by monthly rent" << endl;
    cout << "  2. Search by housing type" << endl;
    cout << "  3. Search by sq. feet" << endl;
    cout << "  4. Search by number of bedrooms" << endl;
    cout << "  5. Search by number of bathrooms" << endl;
    cout << "  6. Search by state" << endl;
    cout << "  7. Search by multiple criteria" << endl;
    cout << "  8. Print all" << endl;
    cout << "  9. Toggle between data structures (currently " << (usingSet ? "set" : "map") << ")" << endl;
    cout << "  0. Exit" << endl;
    cout << "--------------------------------------------------" << endl;
}

int main(){
    Set listingSet;
    HashMap listingMap;

    cout << "Loading listings into the Set..." << endl;
    listingSet.readInData();
    cout << "Loading listings into the Map..." << endl;
    listingMap.readInData();

    bool usingSet = true;
    bool running = true;
    while (running){
        printMenu(usingSet);
        string choice = readLine("Enter a numerical option (0 through 9): ");
        cout << endl;

        if (choice == "1"){
            int lower;
            int upper;
            readRange("monthly rent", " ($)", lower, upper);
            cout << endl;
            if (usingSet){
                listingSet.searchByMonthlyRent(lower, upper);
            }
            else{
                listingMap.searchByMonthlyRent(lower, upper);
            }
        }
        else if (choice == "2"){
            string type = readType();
            cout << endl;
            if (usingSet){
                listingSet.searchByType(type);
            }
            else{
                listingMap.searchByType(type);
            }
        }
        else if (choice == "3"){
            int lower;
            int upper;
            readRange("square feet", "", lower, upper);
            cout << endl;
            if (usingSet){
                listingSet.searchBySqFeet(lower, upper);
            }
            else{
                listingMap.searchBySqFeet(lower, upper);
            }
        }
        else if (choice == "4"){
            int beds = readInt("Enter the number of bedrooms: ");
            cout << endl;
            if (usingSet){
                listingSet.searchByNumBeds(beds);
            }
            else{
                listingMap.searchByNumBeds(beds);
            }
        }
        else if (choice == "5"){
            double baths = readDouble("Enter the number of bathrooms (e.g., 1.5): ");
            cout << endl;
            if (usingSet){
                listingSet.searchByNumBaths(baths);
            }
            else{
                listingMap.searchByNumBaths(baths);
            }
        }
        else if (choice == "6"){
            string state = readState();
            cout << endl;
            if (usingSet){
                listingSet.searchByState(state);
            }
            else{
                listingMap.searchByState(state);
            }
        }
        else if (choice == "7"){
            string confirm = toLowercase(readLine("Do you want monthly rent to be a factor in your search? (y/n): "));
            cout << endl;
            int lowerMR;
            int upperMR;
            bool usingMR;
            if (confirm == "y" || confirm == "yes"){
                readRange("monthly rent", " ($)", lowerMR, upperMR);
                cout << endl;
                usingMR = true;
            }
            else{
                lowerMR = 0;
                upperMR = INT_MAX;
                usingMR = false;
            }

            confirm = toLowercase(readLine("Do you want housing type to be a factor in your search? (y/n): "));
            cout << endl;
            string type;
            bool usingType;
            if (confirm == "y" || confirm == "yes"){
                type = readType();
                cout << endl;
                usingType = true;
            }
            else{
                type = "any";
                usingType = false;
            }

            confirm = toLowercase(readLine("Do you want square feet to be a factor in your search? (y/n): "));
            cout << endl;
            int lowerSF;
            int upperSF;
            bool usingSF;
            if (confirm == "y" || confirm == "yes"){
                readRange("square feet", "", lowerSF, upperSF);
                cout << endl;
                usingSF = true;
            }
            else{
                lowerSF = 0;
                upperSF = INT_MAX;
                usingSF = false;
            }

            confirm = toLowercase(readLine("Do you want number of bedrooms to be a factor in your search? (y/n): "));
            cout << endl;
            int beds;
            bool usingBeds;
            if (confirm == "y" || confirm == "yes"){
                beds = readInt("Enter the number of bedrooms: ");
                cout << endl;
                usingBeds = true;
            }
            else{
                beds = -1;
                usingBeds = false;
            }

            confirm = toLowercase(readLine("Do you want number of bathrooms to be a factor in your search? (y/n): "));
            cout << endl;
            double baths;
            bool usingBaths;
            if (confirm == "y" || confirm == "yes"){
                baths = readDouble("Enter the number of bathrooms (e.g., 1.5): ");
                cout << endl;
                usingBaths = true;
            }
            else{
                baths = -1.0;
                usingBaths = false;
            }

            confirm = toLowercase(readLine("Do you want state to be a factor in your search? (y/n): "));
            cout << endl;
            string state;
            bool usingState;
            if (confirm == "y" || confirm == "yes"){
                state = readState();
                cout << endl;
                usingState = true;
            }
            else{
                state = "any";
                usingState = false;
            }

            if (usingSet){
                listingSet.searchByMultiple(lowerMR, upperMR, usingMR, type, usingType, lowerSF, upperSF, usingSF, beds, usingBeds, baths, usingBaths, state, usingState);
            }
            else{
                listingMap.searchByMultiple(lowerMR, upperMR, usingMR, type, usingType, lowerSF, upperSF, usingSF, beds, usingBeds, baths, usingBaths, state, usingState);
            }
        }
        else if (choice == "8"){
            string confirm = toLowercase(readLine("This will print every listing (380,000+). Continue? (y/n): "));
            cout << endl;
            if (confirm == "y" || confirm == "yes"){
                if (usingSet){
                    listingSet.printAll();
                }
                else{
                    listingMap.printAll();
                }
            }
        }
        else if (choice == "9"){
            usingSet = !usingSet;
            cout << "Data structure has been toggled to " << (usingSet ? "set" : "map") << "." << endl;
            cout << endl;
        }
        else if (choice == "0"){
            running = false;
        }
        else{
            cout << "Invalid option. Please enter a number from 0 through 9." << endl;
            cout << endl;
        }
    }

    cout << "Thank you for using our U.S. Housing Finder 1.0!" << endl;
    return 0;
}