//===----------------------------------------------------------------------===//
//
// This source file is part of the Swift.org open source project
//
// Copyright (c) 2023 Apple Inc. and the Swift project authors
// Licensed under Apache License v2.0 with Runtime Library Exception
//
// See https://swift.org/LICENSE.txt for license information
//
//===----------------------------------------------------------------------===//

// NOTE: this can't use Synchronization because it is deployed before that was
// introduced and availability wont let it be hidden behind an internal type.
// The Swift internal runtime locking cannot be used since that emits dependent
// symbols that are not provided by this library - so instead it has to re-implement
// all of this on its own... 

#if canImport(Darwin.os.lock)
import Darwin.os.lock
#elseif canImport(Glibc)
import Glibc
#elseif canImport(Musl)
import Musl
#elseif canImport(WinSDK)
import WinSDK
#elseif canImport(Android)
import Android
#elseif arch(wasm32)
#else
#error("Unsupported platform")
#endif

// os_unfair_lock arrived in iOS 10, macOS 10.12, tvOS 10 and watchOS 3, and the SDK's declaration carries those releases,
// so importing it holds this library to them. A runtime that ships with the program runs on older releases, where Revenant's
// libc++abi exports the same calls, one copy for the process; they are named here instead, and the lock is the single
// 32-bit word os_unfair_lock is (OS_UNFAIR_LOCK_INIT is a zero word).
#if canImport(Darwin.os.lock)
@_silgen_name("os_unfair_lock_lock")
internal func _os_unfair_lock_lock(_ lock: UnsafeMutablePointer<UInt32>)

@_silgen_name("os_unfair_lock_unlock")
internal func _os_unfair_lock_unlock(_ lock: UnsafeMutablePointer<UInt32>)
#endif

internal struct Lock {
  #if canImport(Darwin.os.lock)
  typealias Primitive = UInt32
  #elseif canImport(Glibc) || canImport(Musl) || canImport(Bionic)
  #if os(FreeBSD) || os(OpenBSD)
  // BSD libc does not annotate the nullability of pthread APIs.
  // We should replace this with the appropriate API note in the platform
  // overlay.
  // https://github.com/swiftlang/swift/issues/81407
  typealias Primitive = pthread_mutex_t?
  #else
  typealias Primitive = pthread_mutex_t
  #endif
  #elseif canImport(WinSDK)
  typealias Primitive = SRWLOCK
  #elseif arch(wasm32)
  typealias Primitive = Int
  #else
  #error("Unsupported platform")
  #endif

  typealias PlatformLock = UnsafeMutablePointer<Primitive>
  let platformLock: PlatformLock

  private init(_ platformLock: PlatformLock) {
    self.platformLock = platformLock
  }

  fileprivate static func initialize(_ platformLock: PlatformLock) {
    #if canImport(Darwin.os.lock)
    platformLock.initialize(to: 0)
    #elseif canImport(Glibc) || canImport(Musl) || canImport(Bionic)
    let result = pthread_mutex_init(platformLock, nil)
    precondition(result == 0, "pthread_mutex_init failed")
    #elseif canImport(WinSDK)
    InitializeSRWLock(platformLock)
    #elseif arch(wasm32)
    platformLock.initialize(to: 0)
    #else
    #error("Unsupported platform")
    #endif
  }

  fileprivate static func deinitialize(_ platformLock: PlatformLock) {
    #if canImport(Glibc) || canImport(Musl) || canImport(Bionic)
    let result = pthread_mutex_destroy(platformLock)
    precondition(result == 0, "pthread_mutex_destroy failed")
    #endif
    platformLock.deinitialize(count: 1)
  }

  fileprivate static func lock(_ platformLock: PlatformLock) {
    #if canImport(Darwin.os.lock)
    _os_unfair_lock_lock(platformLock)
    #elseif canImport(Glibc) || canImport(Musl) || canImport(Bionic)
    pthread_mutex_lock(platformLock)
    #elseif canImport(WinSDK)
    AcquireSRWLockExclusive(platformLock)
    #elseif arch(wasm32)
    #else
    #error("Unsupported platform")
    #endif
  }

  fileprivate static func unlock(_ platformLock: PlatformLock) {
    #if canImport(Darwin.os.lock)
    _os_unfair_lock_unlock(platformLock)
    #elseif canImport(Glibc) || canImport(Musl) || canImport(Bionic)
    let result = pthread_mutex_unlock(platformLock)
    precondition(result == 0, "pthread_mutex_unlock failed")
    #elseif canImport(WinSDK)
    ReleaseSRWLockExclusive(platformLock)
    #elseif arch(wasm32)
    #else
    #error("Unsupported platform")
    #endif
  }

  static func allocate() -> Lock {
    let platformLock = PlatformLock.allocate(capacity: 1)
    initialize(platformLock)
    return Lock(platformLock)
  }

  func deinitialize() {
    Lock.deinitialize(platformLock)
    platformLock.deallocate()
  }

  func lock() {
    Lock.lock(platformLock)
  }

  func unlock() {
    Lock.unlock(platformLock)
  }

  /// Acquire the lock for the duration of the given block.
  ///
  /// This convenience method should be preferred to `lock` and `unlock` in
  /// most situations, as it ensures that the lock will be released regardless
  /// of how `body` exits.
  ///
  /// - Parameter body: The block to execute while holding the lock.
  /// - Returns: The value returned by the block.
  func withLock<T>(_ body: () throws -> T) rethrows -> T {
    self.lock()
    defer {
      self.unlock()
    }
    return try body()
  }

  // specialise Void return (for performance)
  func withLockVoid(_ body: () throws -> Void) rethrows {
    try self.withLock(body)
  }
}

struct _ManagedCriticalState<State> {
  private final class LockedBuffer: ManagedBuffer<State, Lock.Primitive> {
    deinit {
      withUnsafeMutablePointerToElements { Lock.deinitialize($0) }
    }
  }

  private let buffer: ManagedBuffer<State, Lock.Primitive>

  init(_ initial: State) {
    buffer = LockedBuffer.create(minimumCapacity: 1) { buffer in
      buffer.withUnsafeMutablePointerToElements { Lock.initialize($0) }
      return initial
    }
  }

  func withCriticalRegion<R>(_ critical: (inout State) throws -> R) rethrows -> R {
    try buffer.withUnsafeMutablePointers { header, lock in
      Lock.lock(lock)
      defer { Lock.unlock(lock) }
      return try critical(&header.pointee)
    }
  }
}

extension _ManagedCriticalState: @unchecked Sendable where State: Sendable {}


@available(SwiftStdlib 5.9, *)
extension _ManagedCriticalState: Identifiable {
  internal var id: ObjectIdentifier {
    ObjectIdentifier(buffer)
  }
}
