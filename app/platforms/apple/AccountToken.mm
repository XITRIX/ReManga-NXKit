#include "services/AccountToken.hpp"
#import <Foundation/Foundation.h>
#import <Security/Security.h>

namespace ReManga {
namespace {
NSDictionary *accountQuery() {
  return @{
    (__bridge id)kSecClass: (__bridge id)kSecClassGenericPassword,
    (__bridge id)kSecAttrService: @"ru.xitrix.remanga.nxkit",
    (__bridge id)kSecAttrAccount: @"ReAuthToken"
  };
}
}
std::string storedAccountToken() {
  @autoreleasepool {
    NSMutableDictionary *query = [accountQuery() mutableCopy];
    query[(__bridge id)kSecReturnData] = @YES;
    CFTypeRef result = nullptr;
    if (SecItemCopyMatching((__bridge CFDictionaryRef)query, &result) != errSecSuccess)
      return {};
    NSData *data = CFBridgingRelease(result);
    return data.length ? std::string(static_cast<const char *>(data.bytes), data.length)
                       : std::string{};
  }
}
bool storeAccountToken(const std::string &token) {
  @autoreleasepool {
    auto query = accountQuery();
    if (token.empty()) {
      const auto status = SecItemDelete((__bridge CFDictionaryRef)query);
      return status == errSecSuccess || status == errSecItemNotFound;
    }
    NSData *data = [NSData dataWithBytes:token.data() length:token.size()];
    NSDictionary *attributes = @{(__bridge id)kSecValueData: data};
    auto status = SecItemUpdate((__bridge CFDictionaryRef)query, (__bridge CFDictionaryRef)attributes);
    if (status == errSecItemNotFound) {
      NSMutableDictionary *item = [query mutableCopy];
      [item addEntriesFromDictionary:attributes];
#if TARGET_OS_IPHONE
      item[(__bridge id)kSecAttrAccessible] = (__bridge id)kSecAttrAccessibleWhenUnlockedThisDeviceOnly;
#endif
      status = SecItemAdd((__bridge CFDictionaryRef)item, nullptr);
    }
    return status == errSecSuccess;
  }
}
} // namespace ReManga
