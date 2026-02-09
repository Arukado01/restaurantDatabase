#include "MenuItem.hpp"
#include <iomanip>
#include <sstream>

MenuItem::MenuItem() : price(0.0) {}

MenuItem::MenuItem(string name, double price)
    : name(move(name)), price(price) {}

const string &MenuItem::getName() const { return name; }

double MenuItem::getPrice() const { return price; }

ostream &operator<<(ostream &os, const MenuItem &item) {
  os << item.name << '|' << fixed << setprecision(2) << item.price;
  return os;
}

istream &operator>>(istream &is, MenuItem &item) {
  string field;
  if (!getline(is, field, '|'))
    return is;
  item.name = field;

  if (!getline(is, field, '#'))
    return is;
  item.price = stod(field);

  return is;
}
