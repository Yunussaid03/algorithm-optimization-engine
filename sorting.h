#ifndef SORTING_H
#define SORTING_H
#include <vector>
#include "hotel.h"

// Sort hotels by price using Bubble Sort (ascending)
void bubbleSortByPrice(std::vector<Hotel>& hotels);

// Sort hotels by rating using Merge Sort (descending)
void mergeSortByRating(std::vector<Hotel>& hotels);

// Sort hotels by distance using Quick Sort (ascending)
void quickSortByDistance(std::vector<Hotel>& hotels);

// Show sorting menu and handle user choice
void sortingMenu(std::vector<Hotel>& hotels);

#endif // SORTING_H
