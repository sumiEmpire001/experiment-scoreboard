#include "scoreboard/scoreboard.hpp"
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <vector>
#define CHECK(expr) do { if (!(expr)) { std::cerr << "CHECK failed: " #expr << " at " << __FILE__ << ":" << __LINE__ << "\\n"; return 1; } } while (0)
int main() {
  using namespace scoreboard;
  std::vector<std::pair<std::string,Counts> > rows;
  Counts a; a.visitors=100; a.conversions=20; rows.push_back(std::make_pair("A",a));
  Counts a2; a2.visitors=100; a2.conversions=30; rows.push_back(std::make_pair("A",a2));
  Counts b; b.visitors=100; b.conversions=60; rows.push_back(std::make_pair("B",b));
  const std::map<std::string,Counts> groups=aggregate(rows);
  CHECK(groups.size()==2 && groups.find("A")->second.visitors==200);
  std::vector<std::pair<std::string,Counts> > normalized(groups.begin(),groups.end());
  const std::vector<Result> results=summarize(normalized);
  CHECK(results.size()==2 && best_observed(results)=="B");
  CHECK(results[0].lower>=0.0 && results[0].upper<=1.0);
  bool rejected=false;
  try { Counts bad; bad.visitors=1; bad.conversions=2; std::vector<std::pair<std::string,Counts> > v(1,std::make_pair("bad",bad)); aggregate(v); }
  catch(const std::invalid_argument&) { rejected=true; }
  CHECK(rejected);
  rejected=false;
  try { Counts zero; std::vector<std::pair<std::string,Counts> > v(1,std::make_pair("zero",zero)); summarize(v); }
  catch(const std::invalid_argument&) { rejected=true; }
  CHECK(rejected);
  rejected=false;
  try { Counts huge; huge.visitors=UINT64_MAX; huge.conversions=1; std::vector<std::pair<std::string,Counts> > v; v.push_back(std::make_pair("A",huge)); v.push_back(std::make_pair("A",huge)); aggregate(v); }
  catch(const std::overflow_error&) { rejected=true; }
  CHECK(rejected);
  CHECK(best_observed(std::vector<Result>()).empty());
  return 0;
}
