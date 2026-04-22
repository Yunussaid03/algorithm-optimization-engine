#include "hotel.h"
#include <iostream>
#include <iomanip>
#include <vector>

static int currentHotelId = 1; // Auto-increment hotel ID

// Function to add a hotel based on user input
void addHotel(std::vector<Hotel>& hotels) {
    Hotel h;
    h.id = currentHotelId++;

    std::cout << "\n--- Add New Hotel ---\n";
    std::cout << "Enter hotel name: ";
    std::cin.ignore(); // Clear newline from input buffer
    std::getline(std::cin, h.name);

    std::cout << "Enter price (in RM): ";
    std::cin >> h.price;

    std::cout << "Enter rating (1 to 5): ";
    std::cin >> h.rating;

    std::cout << "Enter distance from city center (km): ";
    std::cin >> h.distance;

    hotels.push_back(h);
    std::cout << "Hotel added successfully!\n";
}

// Function to display all hotels
void displayHotels(const std::vector<Hotel>& hotels) {
    if (hotels.empty()) {
        std::cout << "No hotels available.\n";
        return;
    }

    std::cout << std::left
              << std::setw(5)  << "ID"
              << std::setw(20) << "Name"
              << std::setw(10) << "Price"
              << std::setw(10) << "Rating"
              << std::setw(15) << "Distance (km)" << "\n";

    std::cout << "-----------------------------------------------------------\n";

    for (const auto& h : hotels) {
        std::cout << std::left
                  << std::setw(5)  << h.id
                  << std::setw(20) << h.name
                  << std::setw(10) << std::fixed << std::setprecision(2) << h.price
                  << std::setw(10) << h.rating
                  << std::setw(15) << h.distance << "\n";
    }
}

// Function to preload hotels for testing
void preloadHotels(std::vector<Hotel>& hotels) {
    hotels.push_back({currentHotelId++, "Safari Lodge", 100.0, 4.5, 2.0});
    hotels.push_back({currentHotelId++, "Ocean View", 150.0, 4.8, 1.2});
    hotels.push_back({currentHotelId++, "Budget Stay", 70.0, 3.2, 3.5});
    hotels.push_back({currentHotelId++, "Mountain Inn", 120.0, 4.0, 5.0});
    hotels.push_back({currentHotelId++, "City Hotel", 200.0, 4.9, 0.8});
}
