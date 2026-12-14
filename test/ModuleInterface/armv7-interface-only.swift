// RUN: %empty-directory(%t)
// RUN: split-file %s %t

// RUN: not %target-swift-frontend -typecheck -parse-stdlib \
// RUN:     -target armv7-apple-ios6.0 -I %t/Inputs %t/Client.swift 2>&1 | %FileCheck %s

// CHECK: could not find module 'BinLib' for target 'armv7-apple-ios'; found: arm64e-apple-ios

//--- Inputs/BinLib.swiftmodule/arm64e-apple-ios.swiftmodule
not a binary module of another architecture

//--- Client.swift
import BinLib
