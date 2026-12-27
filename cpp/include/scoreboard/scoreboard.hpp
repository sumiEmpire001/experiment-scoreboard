#pragma once
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace scoreboard {
struct Counts { std::uint64_t visitors; std::uint64_t conversions; Counts():visitors(0),conversions(0){} };
struct Result { std::string variant; std::uint64_t visitors, conversions; double rate, lower, upper; };
inline std::uint64_t checked_add(std::uint64_t a, std::uint64_t b) {
  if (b > UINT64_MAX - a) throw std::overflow_error("count overflow");
  return a + b;
}
inline std::vector<Result> summarize(const std::vector<Result>& input) { return input; }
inline std::vector<Result> summarize(const std::vector<std::pair<std::string, Counts> >& groups) {
  if (groups.size() > 128) throw std::invalid_argument("too many variants");
  std::vector<Result> out;
  for (std::size_t i=0; i<groups.size(); ++i) {
    const std::string& name=groups[i].first;
    const Counts& c=groups[i].second;
    if (name.empty() || name.size()>64 || c.visitors==0 || c.conversions>c.visitors)
      throw std::invalid_argument("invalid variant counts");
    const double n=static_cast<double>(c.visitors);
    const double p=static_cast<double>(c.conversions)/n;
    const double z=1.96, z2=z*z;
    const double denominator=1.0+z2/n;
    const double center=(p+z2/(2.0*n))/denominator;
    const double half=z*std::sqrt((p*(1.0-p)/n)+(z2/(4.0*n*n)))/denominator;
    Result r={name,c.visitors,c.conversions,p,std::max(0.0,center-half),std::min(1.0,center+half)};
    out.push_back(r);
  }
  return out;
}
inline std::map<std::string, Counts> aggregate(const std::vector<std::pair<std::string, Counts> >& rows) {
  if (rows.size()>100000) throw std::invalid_argument("too many input rows");
  std::map<std::string, Counts> groups;
  for (std::size_t i=0;i<rows.size();++i) {
    const std::string& name=rows[i].first;
    const Counts& c=rows[i].second;
    if(name.empty() || name.size()>64 || c.visitors==0 || c.conversions>c.visitors)
      throw std::invalid_argument("invalid input row");
    if(groups.find(name)==groups.end() && groups.size()>=128)
      throw std::invalid_argument("too many variants");
    Counts& dst=groups[name];
    dst.visitors=checked_add(dst.visitors,c.visitors);
    dst.conversions=checked_add(dst.conversions,c.conversions);
    if(dst.conversions>dst.visitors) throw std::invalid_argument("invalid aggregated counts");
  }
  return groups;
}
inline std::string best_observed(const std::vector<Result>& results) {
  if(results.empty()) return std::string();
  const Result* best=&results[0];
  for(std::size_t i=1;i<results.size();++i)
    if(results[i].rate>best->rate) best=&results[i];
  return best->variant;
}
}
