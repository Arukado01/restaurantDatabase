#pragma once
#include "Restaurant.hpp"
#include <string>
#include <vector>

void addRestaurant(std::vector<Restaurant> &database);
void deleteRestaurant(std::vector<Restaurant> &database);
void updateRestaurant(std::vector<Restaurant> &database);
void displayRestaurants(const std::vector<Restaurant> &database);
void displaySorted(std::vector<Restaurant> database);
bool loadDatabase(std::vector<Restaurant> &database,
                  const std::string &filename);
void saveDatabase(const std::vector<Restaurant> &database,
                  const std::string &filename);
