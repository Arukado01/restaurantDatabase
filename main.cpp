#include "RestaurantIO.hpp"
#include <iostream>
using namespace std;

int main() {
  vector<Restaurant> restaurantDatabase;
  const string databaseFile = "restaurants.txt";

  loadDatabase(restaurantDatabase, databaseFile);

  int userChoice;
  do {
    cout << "\n--- Restaurant Database ---\n"
         << "1. Add Restaurant\n"
         << "2. View Restaurants\n"
         << "3. View Sorted\n"
         << "4. Update Restaurant\n"
         << "5. Delete Restaurant\n"
         << "6. Save & Exit\n"
         << "Choice: ";
    cin >> userChoice;

    if (cin.fail()) {
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "Invalid choice.\n";
      continue;
    }

    switch (userChoice) {
    case 1:
      addRestaurant(restaurantDatabase);
      saveDatabase(restaurantDatabase, databaseFile);
      cout << "Data auto-saved.\n";
      break;
    case 2:
      displayRestaurants(restaurantDatabase);
      break;
    case 3:
      displaySorted(restaurantDatabase);
      break;
    case 4:
      updateRestaurant(restaurantDatabase);
      saveDatabase(restaurantDatabase, databaseFile);
      cout << "Data auto-saved.\n";
      break;
    case 5:
      deleteRestaurant(restaurantDatabase);
      saveDatabase(restaurantDatabase, databaseFile);
      cout << "Data auto-saved.\n";
      break;
    case 6:
      saveDatabase(restaurantDatabase, databaseFile);
      cout << "Data saved. Goodbye!\n";
      break;
    default:
      cout << "Please choose a valid option (1-6).\n";
    }
  } while (userChoice != 6);

  return 0;
}
