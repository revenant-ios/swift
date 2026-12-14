// RUN: %empty-directory(%t)
// RUN: split-file %s %t

// RUN: %target-swift-frontend -typecheck -parse-stdlib \
// RUN:     -target armv7-apple-ios6.0 -availability-target-version 17.0 \
// RUN:     -verify %t/Check.swift

// RUN: %target-swift-frontend -emit-ir -parse-stdlib \
// RUN:     -target armv7-apple-ios6.0 -availability-target-version 17.0 \
// RUN:     %t/IR.swift | %FileCheck %s

// CHECK: target triple = "thumbv7-apple-ios6.0.0"

//--- Check.swift
@available(iOS 17.0, *)
public func iOS17API() {}

@available(iOS 18.0, *)
public func iOS18API() {}

public func caller() { // expected-note{{add '@available' attribute to enclosing global function}}
  iOS17API()
  iOS18API() // expected-error{{'iOS18API()' is only available in iOS 18.0 or newer}} expected-note{{add 'if #available' version check}}
}

//--- IR.swift
@available(iOS 17.0, *)
public func iOS17API() {}

public func caller() {
  iOS17API()
}
