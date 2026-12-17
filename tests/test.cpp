#include "model.hpp"
#include <cmath>
#include <stdexcept>
#include <iostream>
void check(bool ok) { if(!ok) throw std::runtime_error("test failed"); }
int main(){
    auto s=dispatch({2,5},{10,10,10,0.1,0},3,4);
    check(s[0].inventory==10 && s[1].inventory==0);
    check(std::abs(s[0].pv+s[1].pv-28)<1e-9);
    s=dispatch({2,2,2,2},{100,25,10,0,0},3,4);
    double prev=0; for(auto x:s){check(x.inventory>=0 && x.inventory<=100 && x.change<=25 && x.change>=-10 && x.inventory==prev+x.change);prev=x.inventory;} check(prev==0);
    s=dispatch({2},{100,25,25,0,0},3,4);check(s[0].change==0);
    auto r=transport({{"B",3,.25,80},{"A",2.5,.35,60}},4.5,100);
    check(r[0].name=="A" && r[0].volume==60 && r[1].volume==40);
    check(std::abs(r[0].profit+r[1].profit-149)<1e-9);
    r=transport({{"A",2.5,.35,0},{"B",3,.25,80}},4.5,100);check(r[0].volume==0 && r[1].volume==80);
    check(std::abs(r[0].profit+r[1].profit-100)<1e-9);
    check(100-r[0].volume-r[1].volume==20);
    r=transport({{"A",5,1,60}},4.5,100);check(r[0].volume==0);
    bool rejected=false;try{dispatch({2},{-1,1,1,0,0},3,4);}catch(const std::invalid_argument&){rejected=true;}check(rejected);
    std::cout<<"All checks passed\n";
}
