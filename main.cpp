#include "hotel.h"
#include "sorting.h"
#include "searching.h"
#include "optimization.h"
#include "graph.h"
#include <iostream>
#include <vector>

void showMainMenu() {
    std::cout << "\n=========== Hotel Management System ===========\n";
    std::cout << "1. View all hotels\n";
    std::cout << "2. Add a new hotel\n";
    std::cout << "3. Sort hotels\n";
    std::cout << "4. Search hotel by name\n";
    std::cout << "5. Optimize hotel selection by budget\n";
    std::cout << "6. Add path between destinations\n";
    std::cout << "7. Find shortest path between destinations(Dijkstra)\n";
    std::cout << "0. Exit\n";
    std::cout << "===============================================\n";
    std::cout << "Enter your choice: ";
}


int main() {
    std::vector<Hotel> hotels;
    preloadHotels(hotels); // Load sample hotels

    int choice;
    do {
        showMainMenu();
        std::cin >> choice;

        switch (choice) {
            case 1:
                displayHotels(hotels);
                break;

            case 2:
                addHotel(hotels);
                break;

            case 3:
                sortingMenu(hotels);
                break;

            case 4:
                searchHotelByName(hotels);
                break;

            case 5: {
                double budget;
                std::cout << "Enter your budget (RM): ";
                std::cin >> budget;
                optimizeHotelSelection(hotels, budget);
                break;
            }
          case 6: addPath();
                break;

          case 7: handleShortestPath();
                break;

            case 0:
                std::cout << "\nExiting the system. Goodbye!\n";
                break;

            default:
                std::cout << " Invalid choice. Please try again.\n";
        }
    } while (choice != 0);

    return 0;
}
