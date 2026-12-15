// RUN: %empty-directory(%t)
// RUN: split-file %s %t

// RUN: %target-swift-frontend -typecheck -parse-stdlib \
// RUN:     -target armv7-apple-ios6.0 -availability-target-version 17.0 \
// RUN:     -verify %t/Check.swift

//--- Check.swift
@available(iOS 17.0, *)
public struct IOS17Type {}

@available(iOS 17.0, *)
public func iOS17API() {}

public func takesIOS17Type(_ value: IOS17Type) {}

@inlinable
public func inlinableCaller() {
  iOS17API()
}
