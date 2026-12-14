//===----------------------------------------------------------------------===//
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

@_exported import CoreData
import Foundation

extension NSManagedObjectContext {
  public func fetch<T>(_ request: NSFetchRequest<T>) throws -> [T] {
    // Today's SDK refines -executeFetchRequest:error: for Swift, so its name here is __execute; the fetch of the SDK the
    // overlay was written against is this method itself, and calling it would call this one again, without end.
    return try __execute(unsafeDowncast(request, to: NSFetchRequest<NSFetchRequestResult>.self)) as! [T]
  }

  public func count<T>(for request: NSFetchRequest<T>) throws -> Int {
    return try count(for: unsafeDowncast(request, to: NSFetchRequest<NSFetchRequestResult>.self))
  }
}
