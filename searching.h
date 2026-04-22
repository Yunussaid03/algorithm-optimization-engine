#ifndef SEARCHING_H
#define SEARCHING_H

#include <vector>
#include <string>
#include "hotel.h"

// Sort by name before search
void sortHotelsByName(std::vector<Hotel>& hotels);

// Perform binary search on hotel name
int binarySearchHotelByName(const std::vector<Hotel>& hotels, const std::string& name);

// Handle user interaction
void searchHotelByName(std::vector<Hotel>& hotels);

#endif // SEARCHING_H
