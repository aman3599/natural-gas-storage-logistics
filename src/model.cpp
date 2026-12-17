#include "model.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
namespace {
void nonnegative(double x) { if (!std::isfinite(x) || x < 0) throw std::invalid_argument("expected finite nonnegative input"); }
void require_finite(double x) { if (!std::isfinite(x)) throw std::invalid_argument("expected finite input"); }
}
std::vector<Step> dispatch(const std::vector<double>& prices, Facility f, double buy, double sell) {
    nonnegative(f.capacity); nonnegative(f.injection); nonnegative(f.withdrawal);
    nonnegative(f.fee); nonnegative(f.discount); require_finite(buy); require_finite(sell);
    if (buy >= sell || prices.empty()) throw std::invalid_argument("invalid thresholds or empty curve");
    double inventory = 0; std::vector<Step> result;
    for (std::size_t t=0; t<prices.size(); ++t) {
        const double p=prices[t]; require_finite(p);
        const double remaining=static_cast<double>(prices.size()-t-1)*f.withdrawal;
        double change=0;
        // Reserve enough future withdrawal capacity to empty the facility.
        if (inventory > remaining) change=-std::min(f.withdrawal,inventory-remaining);
        else if (p <= buy) change=std::max(0.0,std::min({f.injection,f.capacity-inventory,remaining-inventory}));
        else if (p >= sell) change=-std::min(f.withdrawal,inventory);
        inventory += change;
        const double cash=-p*change-f.fee*std::abs(change);
        result.push_back({p,change,inventory,cash,cash/std::pow(1+f.discount,static_cast<double>(t))});
    }
    return result;
}
std::vector<Flow> transport(std::vector<Route> routes, double destination, double demand) {
    require_finite(destination); nonnegative(demand);
    for (const auto& r:routes) { require_finite(r.origin); nonnegative(r.tariff); nonnegative(r.capacity); }
    std::stable_sort(routes.begin(),routes.end(),[](const Route& a,const Route& b){return a.origin+a.tariff < b.origin+b.tariff;});
    std::vector<Flow> result;
    for (const auto& r:routes) {
        const double margin=destination-r.origin-r.tariff;
        const double volume=margin>0?std::min(demand,r.capacity):0;
        demand-=volume; result.push_back({r.name,volume,margin,volume*margin});
    }
    return result;
}
