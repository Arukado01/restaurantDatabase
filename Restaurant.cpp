#include "Restaurant.hpp"
#include <iomanip>
#include <sstream>

Restaurant::Restaurant() : id(0), rating(0.0) {}

Restaurant::Restaurant(int id, string name, string cuisine, string category,
                       double rating)
    : id(id), name(move(name)), cuisine(move(cuisine)),
      category(move(category)), rating(rating) {}

void Restaurant::addMenuItem(const MenuItem &item) {
  menuItems.push_back(item);
}

void Restaurant::clearMenu() { menuItems.clear(); }

int Restaurant::getId() const { return id; }
const string &Restaurant::getName() const { return name; }
const string &Restaurant::getCuisine() const { return cuisine; }
const string &Restaurant::getCategory() const { return category; }
double Restaurant::getRating() const { return rating; }
const vector<MenuItem> &Restaurant::getMenu() const { return menuItems; }

void Restaurant::setName(const string &n) { name = n; }
void Restaurant::setCuisine(const string &c) { cuisine = c; }
void Restaurant::setCategory(const string &c) { category = c; }
void Restaurant::setRating(double r) { rating = r; }

// Formato: id#name#cuisine#category#rating#itemCount#item1name|item1price#...
ostream &operator<<(ostream &outputStream, const Restaurant &restaurant) {
  outputStream << restaurant.id << '#' << restaurant.name << '#'
               << restaurant.cuisine << '#' << restaurant.category << '#'
               << fixed << setprecision(1) << restaurant.rating << '#'
               << restaurant.menuItems.size();

  for (const auto &item : restaurant.menuItems) {
    outputStream << '#' << item;
  }

  return outputStream;
}

istream &operator>>(istream &inputStream, Restaurant &restaurant) {
  string rawLine;

  if (!getline(inputStream, rawLine)) {
    return inputStream;
  }

  restaurant.menuItems.clear();

  stringstream lineStream(rawLine);
  string field;

  if (!getline(lineStream, field, '#'))
    return inputStream;
  restaurant.id = stoi(field);

  if (!getline(lineStream, restaurant.name, '#'))
    return inputStream;
  if (!getline(lineStream, restaurant.cuisine, '#'))
    return inputStream;
  if (!getline(lineStream, restaurant.category, '#'))
    return inputStream;

  if (!getline(lineStream, field, '#'))
    return inputStream;
  restaurant.rating = stod(field);

  if (!getline(lineStream, field, '#'))
    return inputStream;
  int itemCount = stoi(field);

  for (int i = 0; i < itemCount; i++) {
    MenuItem item;
    if (!(lineStream >> item)) {
      return inputStream;
    }
    restaurant.menuItems.push_back(item);
  }

  return inputStream;
}
