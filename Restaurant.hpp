#pragma once
#include "MenuItem.hpp"
#include <string>
#include <vector>
using namespace std;

class Restaurant {
private:
  int id;
  string name;
  string cuisine;
  string category;
  double rating;
  vector<MenuItem> menuItems;

public:
  Restaurant();
  Restaurant(int id, string name, string cuisine, string category,
             double rating);

  void addMenuItem(const MenuItem &item);
  void clearMenu();

  int getId() const;
  const string &getName() const;
  const string &getCuisine() const;
  const string &getCategory() const;
  double getRating() const;
  const vector<MenuItem> &getMenu() const;

  void setName(const string &name);
  void setCuisine(const string &cuisine);
  void setCategory(const string &category);
  void setRating(double rating);

  friend ostream &operator<<(ostream &outputStream,
                             const Restaurant &restaurant);
  friend istream &operator>>(istream &inputStream, Restaurant &restaurant);
};
