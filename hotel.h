#ifndef HOTEL_H
#define HOTEL_H

#include <string>
#include <vector>

// Struct to represent a hotel
struct Hotel {
    int id;
    std::string name;
    double price;
    double rating;
    double distance;
};

// Adds a new hotel from user input
void addHotel(std::vector<Hotel>& hotels);

// Displays all hotels in a formatted table
void displayHotels(const std::vector<Hotel>& hotels);

// Preloads a few sample hotels for testing/demo
void preloadHotels(std::vector<Hotel>& hotels);

#endif // HOTEL_H
