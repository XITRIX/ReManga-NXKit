#pragma once
#include <string>

namespace ReManga {
#ifdef __APPLE__
std::string storedAccountToken();
bool storeAccountToken(const std::string &token);
#else
// The portable builds keep the bearer token for the current process.
inline std::string storedAccountToken() { return {}; }
inline bool storeAccountToken(const std::string &) { return true; }
#endif
} // namespace ReManga
