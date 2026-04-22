#include "sorting.h"
#include "hotel.h"
#include <iostream>
#include <iomanip>

// ---------- Bubble Sort by Price (Ascending) ----------
void bubbleSortByPrice(std::vector<Hotel>& hotels) {
    int n = hotels.size();
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; ++j) {
            if (hotels[j].price > hotels[j + 1].price) {
                std::swap(hotels[j], hotels[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

// ---------- Merge Sort by Rating (Descending) ----------
void merge(std::vector<Hotel>& hotels, int left, int mid, int right) {
    std::vector<Hotel> leftArr(hotels.begin() + left, hotels.begin() + mid + 1);
    std::vector<Hotel> rightArr(hotels.begin() + mid + 1, hotels.begin() + right + 1);
    int i = 0, j = 0, k = left;

    while (i < leftArr.size() && j < rightArr.size()) {
        if (leftArr[i].rating >= rightArr[j].rating) {
            hotels[k++] = leftArr[i++];
        } else {
            hotels[k++] = rightArr[j++];
        }
    }
    while (i < leftArr.size()) hotels[k++] = leftArr[i++];
    while (j < rightArr.size()) hotels[k++] = rightArr[j++];
}

void mergeSortByRating(std::vector<Hotel>& hotels, int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;
        mergeSortByRating(hotels, left, mid);
        mergeSortByRating(hotels, mid + 1, right);
        merge(hotels, left, mid, right);
    }
}

void mergeSortByRating(std::vector<Hotel>& hotels) {
    if (!hotels.empty()) {
        mergeSortByRating(hotels, 0, hotels.size() - 1);
    }
}

// ---------- Quick Sort by Distance (Ascending) ----------
int partition(std::vector<Hotel>& hotels, int low, int high) {
    double pivot = hotels[high].distance;
    int i = low - 1;

    for (int j = low; j < high; ++j) {
        if (hotels[j].distance <= pivot) {
            i++;
            std::swap(hotels[i], hotels[j]);
        }
    }
    std::swap(hotels[i + 1], hotels[high]);
    return i + 1;
}

void quickSortByDistance(std::vector<Hotel>& hotels, int low, int high) {
    if (low < high) {
        int pi = partition(hotels, low, high);
        quickSortByDistance(hotels, low, pi - 1);
        quickSortByDistance(hotels, pi + 1, high);
    }
}

void quickSortByDistance(std::vector<Hotel>& hotels) {
    if (!hotels.empty()) {
        quickSortByDistance(hotels, 0, hotels.size() - 1);
    }
}

// ---------- Sorting Menu ----------
void sortingMenu(std::vector<Hotel>& hotels) {
    int choice;
    std::cout << "\n---- Sorting Options ----\n";
    std::cout << "1. Sort by Price (Bubble Sort - Ascending)\n";
    std::cout << "2. Sort by Rating (Merge Sort - Descending)\n";
    std::cout << "3. Sort by Distance (Quick Sort - Ascending)\n";
    std::cout << "Enter your choice: ";
    std::cin >> choice;

    switch (choice) {
        case 1:
            bubbleSortByPrice(hotels);
            std::cout << "\nHotels Sorted by Price (Ascending):\n";
            displayHotels(hotels);
            break;
        case 2:
            mergeSortByRating(hotels);
            std::cout << "\nHotels Sorted by Rating (Descending):\n";
            displayHotels(hotels);
            break;
        case 3:
            quickSortByDistance(hotels);
            std::cout << "\nHotels Sorted by Distance (Ascending):\n";
            displayHotels(hotels);
            break;
        default:
            std::cout << " Invalid option. Returning to main menu.\n";
    }
}
