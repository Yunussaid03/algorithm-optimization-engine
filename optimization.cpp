#include "optimization.h"
#include "hotel.h"
#include <iostream>
#include <vector>

void optimizeHotelSelection(const std::vector<Hotel>& hotels, double budget) {
    int n = hotels.size();
    std::vector<int> prices(n);
    std::vector<int> ratings(n);

    // Extract price and rating, converting price to int (for DP simplicity)
    for (int i = 0; i < n; ++i) {
        prices[i] = static_cast<int>(hotels[i].price);
        ratings[i] = static_cast<int>(hotels[i].rating * 10); // Scale rating to avoid decimals
    }

    int W = static_cast<int>(budget);
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(W + 1, 0));

    // 0/1 Knapsack DP Table
    for (int i = 1; i <= n; ++i) {
        for (int w = 0; w <= W; ++w) {
            if (prices[i - 1] <= w) {
                dp[i][w] = std::max(dp[i - 1][w],
                                    dp[i - 1][w - prices[i - 1]] + ratings[i - 1]);
            } else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    // Trace selected hotels
    std::vector<Hotel> selected;
    int w = W;
    for (int i = n; i > 0 && w > 0; --i) {
        if (dp[i][w] != dp[i - 1][w]) {
            selected.push_back(hotels[i - 1]);
            w -= prices[i - 1];
        }
    }

    // Output
    if (selected.empty()) {
        std::cout << "No combination of hotels fits your budget.\n";
        return;
    }

    std::cout << "\n Best hotel combination within budget:\n";
    std::cout << "------------------------------------------------------\n";
    double totalPrice = 0;
    double totalRating = 0;

    for (const auto& h : selected) {
        std::cout << "Name: " << h.name << " | Price: RM " << h.price
                  << " | Rating: " << h.rating << "\n";
        totalPrice += h.price;
        totalRating += h.rating;
    }

    std::cout << "------------------------------------------------------\n";
    std::cout << "Total Price: RM " << totalPrice << "\n";
    std::cout << "Total Rating: " << totalRating << "\n";
}
