#pragma once
#include <iostream>
#include <string>
using namespace std;

class MenuItem {
private:
  string name;
  double price;

public:
  MenuItem();
  MenuItem(string name, double price);

  const string &getName() const;
  double getPrice() const;

  friend ostream &operator<<(ostream &os, const MenuItem &item);
  friend istream &operator>>(istream &is, MenuItem &item);
};
