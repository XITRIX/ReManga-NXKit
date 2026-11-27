#pragma once
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>
namespace ReManga {
inline std::string kmbFormatted(double number) {
  double divisor = 1;
  const char *unit = "";
  int decimals = 1;
  if (std::abs(number) >= 1000000000) {
    divisor = 1000000000;
    unit = "B";
    decimals = 3;
  } else if (std::abs(number) >= 1000000) {
    divisor = 1000000;
    unit = "M";
    decimals = 2;
  } else if (std::abs(number) >= 1000) {
    divisor = 1000;
    unit = "K";
  }
  const auto factor = std::pow(10, decimals);
  auto value = std::trunc(number / divisor * factor) / factor;
  std::ostringstream output;
  output.imbue(std::locale::classic());
  output << std::fixed << std::setprecision(decimals) << value;
  auto result = output.str();
  while (!result.empty() && result.back() == '0')
    result.pop_back();
  if (!result.empty() && result.back() == '.')
    result.pop_back();
  return result + unit;
}
} // namespace ReManga
