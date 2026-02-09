#include "RestaurantIO.hpp"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>

using namespace std;

// ── Helpers ──────────────────────────────────────────────────────────────────

static int findIndexById(const vector<Restaurant> &database, int id) {
  for (size_t i = 0; i < database.size(); i++) {
    if (database[i].getId() == id)
      return static_cast<int>(i);
  }
  return -1;
}

// ── Add ──────────────────────────────────────────────────────────────────────

void addRestaurant(vector<Restaurant> &database) {
  int restaurantId;
  string restaurantName, cuisineType, categoryType;
  double ratingValue;

  cout << "Enter restaurant ID: ";
  cin >> restaurantId;
  if (cin.fail()) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Invalid input.\n";
    return;
  }
  cin.ignore();

  cout << "Enter restaurant name: ";
  getline(cin, restaurantName);

  cout << "Enter cuisine type: ";
  getline(cin, cuisineType);

  cout << "Enter category (e.g. Fast food, Fine dining, Casual): ";
  getline(cin, categoryType);

  cout << "Enter rating (0.0 - 5.0): ";
  cin >> ratingValue;
  if (cin.fail() || ratingValue < 0.0 || ratingValue > 5.0) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Invalid rating.\n";
    return;
  }
  cin.ignore(1000, '\n');

  Restaurant restaurant(restaurantId, restaurantName, cuisineType, categoryType,
                        ratingValue);

  int menuItemCount;
  cout << "Enter the number of menu items: ";
  cin >> menuItemCount;
  if (cin.fail() || menuItemCount < 0) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Invalid number.\n";
    return;
  }
  cin.ignore(1000, '\n');

  for (int i = 1; i <= menuItemCount; i++) {
    string itemName;
    double itemPrice;

    cout << "Enter item " << i << " name: ";
    getline(cin, itemName);

    cout << "Enter item " << i << " price: ";
    cin >> itemPrice;
    if (cin.fail() || itemPrice < 0) {
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "Invalid price.\n";
      return;
    }
    cin.ignore(1000, '\n');

    restaurant.addMenuItem(MenuItem(itemName, itemPrice));
  }

  database.push_back(restaurant);
}

// ── Delete ───────────────────────────────────────────────────────────────────

void deleteRestaurant(vector<Restaurant> &database) {
  int targetId;
  cout << "Enter restaurant ID to delete: ";
  cin >> targetId;
  if (cin.fail()) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Invalid input.\n";
    return;
  }
  cin.ignore(1000, '\n');

  int idx = findIndexById(database, targetId);
  if (idx == -1) {
    cout << "Restaurant with ID " << targetId << " not found.\n";
    return;
  }

  cout << "Deleting \"" << database[idx].getName() << "\"... Done.\n";
  database.erase(database.begin() + idx);
}

// ── Update ───────────────────────────────────────────────────────────────────

void updateRestaurant(vector<Restaurant> &database) {
  int targetId;
  cout << "Enter restaurant ID to update: ";
  cin >> targetId;
  if (cin.fail()) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Invalid input.\n";
    return;
  }
  cin.ignore(1000, '\n');

  int idx = findIndexById(database, targetId);
  if (idx == -1) {
    cout << "Restaurant with ID " << targetId << " not found.\n";
    return;
  }

  Restaurant &r = database[idx];

  cout << "\nUpdating \"" << r.getName()
       << "\" (leave blank to keep current)\n";

  string input;

  cout << "New name [" << r.getName() << "]: ";
  getline(cin, input);
  if (!input.empty())
    r.setName(input);

  cout << "New cuisine [" << r.getCuisine() << "]: ";
  getline(cin, input);
  if (!input.empty())
    r.setCuisine(input);

  cout << "New category [" << r.getCategory() << "]: ";
  getline(cin, input);
  if (!input.empty())
    r.setCategory(input);

  cout << "New rating [" << fixed << setprecision(1) << r.getRating() << "]: ";
  getline(cin, input);
  if (!input.empty()) {
    double newRating = stod(input);
    if (newRating >= 0.0 && newRating <= 5.0)
      r.setRating(newRating);
    else
      cout << "Invalid rating, keeping previous value.\n";
  }

  cout << "Replace menu items? (y/n): ";
  getline(cin, input);
  if (input == "y" || input == "Y") {
    r.clearMenu();
    int count;
    cout << "Enter the number of new menu items: ";
    cin >> count;
    if (cin.fail() || count < 0) {
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "Invalid number.\n";
      return;
    }
    cin.ignore(1000, '\n');

    for (int i = 1; i <= count; i++) {
      string itemName;
      double itemPrice;

      cout << "Enter item " << i << " name: ";
      getline(cin, itemName);

      cout << "Enter item " << i << " price: ";
      cin >> itemPrice;
      if (cin.fail() || itemPrice < 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid price.\n";
        return;
      }
      cin.ignore(1000, '\n');

      r.addMenuItem(MenuItem(itemName, itemPrice));
    }
  }

  cout << "Restaurant updated.\n";
}

// ── Display ──────────────────────────────────────────────────────────────────

void displayRestaurants(const vector<Restaurant> &database) {
  if (database.empty()) {
    cout << "\nNo restaurants in database.\n";
    return;
  }

  for (const auto &restaurant : database) {
    cout << "\nID: " << restaurant.getId() << "\nName: " << restaurant.getName()
         << "\nCuisine: " << restaurant.getCuisine()
         << "\nCategory: " << restaurant.getCategory() << "\nRating: " << fixed
         << setprecision(1) << restaurant.getRating() << " / 5.0"
         << "\nMenu:\n";

    for (const auto &item : restaurant.getMenu()) {
      cout << "  - " << item.getName() << "  $" << fixed << setprecision(2)
           << item.getPrice() << '\n';
    }
  }
}

// ── Display sorted ───────────────────────────────────────────────────────────

void displaySorted(vector<Restaurant> database) {
  if (database.empty()) {
    cout << "\nNo restaurants in database.\n";
    return;
  }

  int sortChoice;
  cout << "\nSort by:\n"
       << "1. Name\n"
       << "2. Cuisine\n"
       << "3. Rating (highest first)\n"
       << "Choice: ";
  cin >> sortChoice;
  if (cin.fail()) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Invalid choice.\n";
    return;
  }
  cin.ignore(1000, '\n');

  switch (sortChoice) {
  case 1:
    sort(database.begin(), database.end(),
         [](const Restaurant &a, const Restaurant &b) {
           return a.getName() < b.getName();
         });
    break;
  case 2:
    sort(database.begin(), database.end(),
         [](const Restaurant &a, const Restaurant &b) {
           return a.getCuisine() < b.getCuisine();
         });
    break;
  case 3:
    sort(database.begin(), database.end(),
         [](const Restaurant &a, const Restaurant &b) {
           return a.getRating() > b.getRating();
         });
    break;
  default:
    cout << "Invalid option, showing unsorted.\n";
    break;
  }

  displayRestaurants(database);
}

// ── File I/O ─────────────────────────────────────────────────────────────────

bool loadDatabase(vector<Restaurant> &database, const string &filename) {
  ifstream inputFile(filename);

  if (!inputFile) {
    cerr << "[WARN] Could not open " << filename << " for reading.\n";
    return false;
  }

  database.clear();

  Restaurant temp;
  while (inputFile >> temp) {
    database.push_back(temp);
  }

  inputFile.close();
  return true;
}

void saveDatabase(const vector<Restaurant> &database, const string &filename) {
  ofstream outputFile(filename);

  if (!outputFile) {
    cerr << "[ERR] Could not open " << filename << " for writing.\n";
    return;
  }

  for (const auto &restaurant : database) {
    outputFile << restaurant << '\n';
  }

  outputFile.close();
}
