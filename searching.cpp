#include "searching.h"
#include "hotel.h"
#include <iostream>
#include <algorithm>

// ---------- Helper: Sort hotels alphabetically by name ----------
bool compareByName(const Hotel& a, const Hotel& b) {
    return a.name < b.name;
}

void sortHotelsByName(std::vector<Hotel>& hotels) {
    std::sort(hotels.begin(), hotels.end(), compareByName);
}

// ---------- Binary Search for Hotel Name ----------
int binarySearchHotelByName(const std::vector<Hotel>& hotels, const std::string& name) {
    int left = 0, right = hotels.size() - 1;

    while (left <= right) {
        int mid = (left + right) / 2;
        if (hotels[mid].name == name) {
            return mid;
        } else if (hotels[mid].name < name) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1; // Not found
}

// ---------- Search Menu Function ----------
void searchHotelByName(std::vector<Hotel>& hotels) {
    if (hotels.empty()) {
        std::cout << "No hotels available to search.\n";
        return;
    }

    std::string name;
    std::cout << "\nEnter hotel name to search: ";
    std::cin.ignore();
    std::getline(std::cin, name);

    // Sort first (requirement)
    sortHotelsByName(hotels);

    int index = binarySearchHotelByName(hotels, name);
    if (index != -1) {
        std::cout << "\n Hotel found:\n";
        std::cout << "ID: " << hotels[index].id << "\n";
        std::cout << "Name: " << hotels[index].name << "\n";
        std::cout << "Price: RM " << hotels[index].price << "\n";
        std::cout << "Rating: " << hotels[index].rating << "\n";
        std::cout << "Distance: " << hotels[index].distance << " km\n";
    } else {
        std::cout << " Hotel \"" << name << "\" not found.\n";
    }
}
