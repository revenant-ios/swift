// RUN: %empty-directory(%t)
// RUN: split-file %s %t

// RUN: %target-swift-frontend -typecheck -parse-stdlib \
// RUN:     -target armv7-apple-ios6.0 -availability-target-version 15.0 \
// RUN:     -I %t/Inputs -module-cache-path %t/ModuleCache \
// RUN:     -Rmodule-interface-rebuild \
// RUN:     -verify-ignore-unknown -verify %t/Client.swift

//--- Inputs/ArchLib.swiftmodule/arm64e-apple-ios.swiftinterface
// swift-interface-format-version: 1.0
// swift-compiler-version: Apple Swift version 6.4
// swift-module-flags: -target arm64e-apple-ios26.2 -enable-library-evolution -swift-version 5 -module-name ArchLib -parse-stdlib

@available(iOS 26.0, *)
public func newAPI() {}

@available(iOS 26.0, *)
public func callsNewAPI() {
  newAPI()
}

public func oldAPI() {}

//--- Client.swift
import ArchLib // expected-remark{{rebuilding module 'ArchLib' from interface}}

oldAPI()
newAPI() // expected-error{{'newAPI()' is only available in iOS 26.0 or newer}} expected-note{{add 'if #available' version check}}
