#include "scoreboard.hpp"
#include <cmath>
#include <limits>
namespace scoreboard {
bool add(Variant& v, std::uint64_t n, std::uint64_t x) {
 if(n==0 || x>n || n>std::numeric_limits<std::uint64_t>::max()-v.visitors || x>std::numeric_limits<std::uint64_t>::max()-v.conversions) return false;
 v.visitors+=n; v.conversions+=x; return true;
}
Result summarize(const Variant& v, double z) {
 Result r; r.name=v.name; r.visitors=v.visitors; r.conversions=v.conversions;
 if(v.visitors==0 || v.conversions>v.visitors || !std::isfinite(z) || z<=0) return r;
 const double n=static_cast<double>(v.visitors), p=static_cast<double>(v.conversions)/n, z2=z*z;
 const double den=1+z2/n, center=(p+z2/(2*n))/den;
 const double half=z*std::sqrt((p*(1-p)+z2/(4*n))/n)/den;
 r.rate=p; r.low=std::max(0.0,center-half); r.high=std::min(1.0,center+half); return r;
}
}
