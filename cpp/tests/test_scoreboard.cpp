#include "scoreboard.hpp"
#include <cassert>
#include <cmath>
#include <limits>
int main(){
 scoreboard::Variant v{"A"};
 assert(scoreboard::add(v,100,20)); assert(scoreboard::add(v,50,10));
 auto r=scoreboard::summarize(v);
 assert(r.visitors==150 && r.conversions==30 && std::abs(r.rate-.2)<1e-12);
 assert(r.low>=0 && r.high<=1 && r.low<r.rate && r.high>r.rate);
 assert(!scoreboard::add(v,0,0)); assert(!scoreboard::add(v,2,3));
 scoreboard::Variant empty{"empty"}; assert(scoreboard::summarize(empty).visitors==0);
 assert(!scoreboard::add(v,std::numeric_limits<std::uint64_t>::max(),0));
}
