#include "model.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <filesystem>
#include <stdexcept>
#include <cmath>
std::vector<double> read_prices(const std::string& path) {
    std::ifstream in(path); std::string line;
    if (!std::getline(in,line) || line!="period,price") throw std::runtime_error("expected period,price header");
    std::vector<double> prices;
    while (std::getline(in,line)) {
        std::istringstream row(line); std::string period,price;
        if (!std::getline(row,period,',') || !std::getline(row,price) || period.empty()) throw std::runtime_error("invalid CSV row");
        std::size_t used=0; double p=std::stod(price,&used);
        if (used!=price.size() || !std::isfinite(p)) throw std::runtime_error("invalid price");
        prices.push_back(p);
    }
    return prices;
}
int main(int argc,char** argv) {
    try {
        const auto prices=read_prices(argc>1?argv[1]:"data/forward_curve.csv");
        const std::filesystem::path out=argc>2?argv[2]:"results";
        std::filesystem::create_directories(out);
        std::ofstream storage(out/"storage.csv"), flows(out/"transport.csv");
        if (!storage || !flows) throw std::runtime_error("cannot write outputs");
        storage<<"scenario,period,price,change,inventory,cash,pv\n"<<std::fixed<<std::setprecision(2);
        flows<<"scenario,route,volume,margin,profit\n"<<std::fixed<<std::setprecision(2);
        const Facility f{100000,25000,25000,0.05,0.004};
        for (double shock:{0.0,-0.5}) {
            auto curve=prices; for (auto& p:curve) p+=shock;
            const std::string name=shock==0?"base":"price_down"; double total=0;
            const auto steps=dispatch(curve,f,3.1,4.0);
            for (std::size_t i=0;i<steps.size();++i) { const auto& s=steps[i]; total+=s.pv; storage<<name<<','<<i+1<<','<<s.price<<','<<s.change<<','<<s.inventory<<','<<s.cash<<','<<s.pv<<'\n'; }
            std::cout<<name<<" storage PV: "<<std::fixed<<std::setprecision(2)<<total<<'\n';
        }
        for (bool outage:{false,true}) {
            const std::string name=outage?"outage":"base"; double total=0, served=0;
            for (const auto& x:transport({{"A",2.5,0.35,outage?0.0:60000.0},{"B",3.0,0.25,80000}},4.5,100000)) {
                total+=x.profit; served+=x.volume; flows<<name<<','<<x.name<<','<<x.volume<<','<<x.margin<<','<<x.profit<<'\n';
            }
            std::cout<<name<<" transport profit: "<<total<<"; unserved demand: "<<100000-served<<'\n';
        }
    } catch(const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
}
