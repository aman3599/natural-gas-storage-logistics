#pragma once
#include <vector>
#include <string>
struct Facility { double capacity, injection, withdrawal, fee, discount; };
struct Step { double price, change, inventory, cash, pv; };
// Zero initial and terminal inventory; positive change means injection.
std::vector<Step> dispatch(const std::vector<double>& prices, Facility f, double buy, double sell);
struct Route { std::string name; double origin, tariff, capacity; };
struct Flow { std::string name; double volume, margin, profit; };
std::vector<Flow> transport(std::vector<Route> routes, double destination, double demand);
