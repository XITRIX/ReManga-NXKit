#include "services/Http.hpp"
#import <Foundation/Foundation.h>
#include <memory>
#include <mutex>
#include <stdexcept>

@interface ReMangaProtectedRequestDelegate : NSObject <NSURLSessionTaskDelegate>
@end
@implementation ReMangaProtectedRequestDelegate
- (void)URLSession:(NSURLSession *)session task:(NSURLSessionTask *)task
    willPerformHTTPRedirection:(NSHTTPURLResponse *)response
                     newRequest:(NSURLRequest *)request
              completionHandler:(void (^)(NSURLRequest *))completionHandler {
  completionHandler(nil);
}
@end

namespace ReManga {
HTTPResponse requestHTTPS(const HTTPRequest &input) {
  @autoreleasepool {
    NSURL *address =
        [NSURL URLWithString:[NSString stringWithUTF8String:input.url.c_str()]];
    if (!address || ![address.scheme isEqualToString:@"https"])
      throw std::runtime_error("Некорректный URL");
    NSMutableURLRequest *request = [NSMutableURLRequest requestWithURL:address];
    request.timeoutInterval = 35;
    [request setValue:@"ReManga-NXKit/0.1" forHTTPHeaderField:@"User-Agent"];
    [request setValue:@"https://remanga.org/" forHTTPHeaderField:@"Referer"];
    if (input.method != HTTPMethod::get) {
      request.HTTPMethod = input.method == HTTPMethod::post ? @"POST" : @"DELETE";
      request.HTTPBody = [NSData dataWithBytes:input.body.data() length:input.body.size()];
      [request setValue:@"application/json; charset=utf-8" forHTTPHeaderField:@"Content-Type"];
    }
    if (!input.authorization.empty())
      [request setValue:[NSString stringWithUTF8String:input.authorization.c_str()] forHTTPHeaderField:@"Authorization"];
    const bool protectedRequest = !input.allowsRedirects();
    NSURLSession *session = protectedRequest
        ? [NSURLSession sessionWithConfiguration:NSURLSessionConfiguration.ephemeralSessionConfiguration
            delegate:[ReMangaProtectedRequestDelegate new] delegateQueue:nil]
        : NSURLSession.sharedSession;
    struct State {
      HTTPResponse result;
      std::string error;
      bool retryable = false;
      std::mutex mutex;
    };
    auto state = std::make_shared<State>();
    auto semaphore = dispatch_semaphore_create(0);
    NSURLSessionDataTask *task = [session
        dataTaskWithRequest:request
          completionHandler:^(NSData *data, NSURLResponse *response,
                              NSError *error) {
            {
              std::lock_guard lock(state->mutex);
              if (error) {
                state->error = error.localizedDescription.UTF8String;
                state->retryable =
                    error.code == NSURLErrorSecureConnectionFailed ||
                    error.code == NSURLErrorNetworkConnectionLost;
                if (!protectedRequest) {
                  NSError *underlying = error.userInfo[NSUnderlyingErrorKey];
                  NSLog(@"ReManga HTTPS transport error domain=%@ code=%ld "
                        @"underlying=%@", error.domain, (long)error.code, underlying);
                }
              } else if (data.length > 32 * 1024 * 1024)
                state->error = "Изображение слишком большое";
              else {
                if ([response isKindOfClass:NSHTTPURLResponse.class])
                  state->result.status =
                      ((NSHTTPURLResponse *)response).statusCode;
                const auto *start = static_cast<const std::byte *>(data.bytes);
                if (data.length)
                  state->result.bytes.assign(start, start + data.length);
                if (![response.URL.scheme isEqualToString:@"https"])
                  state->error = "Небезопасное перенаправление";
              }
            }
            dispatch_semaphore_signal(semaphore);
          }];
    [task resume];
    if (protectedRequest)
      [session finishTasksAndInvalidate];
    if (dispatch_semaphore_wait(
            semaphore, dispatch_time(DISPATCH_TIME_NOW, 40 * NSEC_PER_SEC)) !=
        0) {
      [task cancel];
      throw std::runtime_error("Время ожидания истекло");
    }
    std::lock_guard lock(state->mutex);
    if (!state->error.empty())
      throw HTTPTransportError(state->error, state->retryable);
    return std::move(state->result);
  }
}
} // namespace ReManga
