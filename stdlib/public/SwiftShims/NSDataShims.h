//===--- NSDataShims.h - Foundation declarations for Data overlay ---------===//
//
// This source file is part of the Swift.org open source project
//
// Copyright (c) 2014 - 2017 Apple Inc. and the Swift project authors
// Licensed under Apache License v2.0 with Runtime Library Exception
//
// See https://swift.org/LICENSE.txt for license information
// See https://swift.org/CONTRIBUTORS.txt for the list of Swift project authors
//
//===----------------------------------------------------------------------===//

#import "FoundationShimSupport.h"

NS_BEGIN_DECLS

typedef void (^NSDataDeallocator)(void * _Null_unspecified, NSUInteger);
/* Foundation exports these from iOS 7; 6.0 and 6.1.3 do not have them. */
FOUNDATION_EXPORT const NSDataDeallocator NSDataDeallocatorVM API_AVAILABLE(macos(10.9), ios(7.0));
FOUNDATION_EXPORT const NSDataDeallocator NSDataDeallocatorUnmap API_AVAILABLE(macos(10.9), ios(7.0));
FOUNDATION_EXPORT const NSDataDeallocator NSDataDeallocatorFree API_AVAILABLE(macos(10.9), ios(7.0));
FOUNDATION_EXPORT const NSDataDeallocator NSDataDeallocatorNone;

@interface NSData (FoundationSPI)
- (BOOL)_isCompact API_AVAILABLE(macos(10.10), ios(8.0), watchos(2.0), tvos(9.0));
@end

/* Base64 without line breaks on a release before iOS 7, through the calls iOS 4 brought for it (DataThunks.m). */
NSString * _Nonnull __NSDataBase64EncodingBeforeiOS7(NSData * _Nonnull data);
NSData * _Nullable __NSDataWithBase64EncodingBeforeiOS7(NSString * _Nonnull string);

BOOL __NSDataWriteToURL(NS_NON_BRIDGED(NSData *) _Nonnull data NS_RELEASES_ARGUMENT, NSURL * _Nonnull url NS_RELEASES_ARGUMENT, NSDataWritingOptions writingOptions, NSError **errorPtr);

NS_END_DECLS
