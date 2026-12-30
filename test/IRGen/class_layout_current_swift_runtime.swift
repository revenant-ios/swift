// The metadata update callback belongs to the Objective-C runtime of the
// system, so a class with a field of a resilient type keeps its layout for an
// older one, whatever Swift runtime the program brings.

// RUN: %empty-directory(%t)
// RUN: split-file %s %t

// RUN: %swift_frontend_plain -target armv7-apple-ios6.0 -parse-stdlib -enable-library-evolution \
// RUN:     -current-swift-runtime -emit-module -module-name Resilient \
// RUN:     -emit-module-path %t/Resilient.swiftmodule %t/Resilient.swift
// RUN: %swift_frontend_plain -target armv7-apple-ios6.0 -parse-stdlib -enable-objc-interop \
// RUN:     -current-swift-runtime -read-legacy-type-info-path=%t/layouts.yaml -I %t \
// RUN:     -emit-ir -module-name Client %t/Client.swift | %FileCheck %s

// CHECK: @_DATA__TtC6Client6Holder = {{.*}} { i32 {{[0-9]+}}, i32 8, i32 20,

//--- layouts.yaml
Name:            Resilient
Decls:
  - Name:            9Resilient5DatedV
    Size:            8
    Alignment:       8
    ExtraInhabitants: 0

//--- Resilient.swift
public struct Dated {
  var seconds: Builtin.Int64
}

//--- Client.swift
import Resilient

precedencegroup AssignmentPrecedence { assignment: true }

public final class Holder {
  var date: Dated
  var after: Builtin.Int32

  init(date: __owned Dated, after: Builtin.Int32) {
    self.date = date
    self.after = after
  }
}
