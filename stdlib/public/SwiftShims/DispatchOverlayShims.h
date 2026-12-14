//===--- DispatchOverlayShims.h - Compatibility decls -----------*- C++ -*-===//
//
// This source file is part of the Swift.org open source project
//
// Copyright (c) 2014 - 2018 Apple Inc. and the Swift project authors
// Licensed under Apache License v2.0 with Runtime Library Exception
//
// See https://swift.org/LICENSE.txt for license information
// See https://swift.org/CONTRIBUTORS.txt for the list of Swift project authors
//
//===----------------------------------------------------------------------===//
//
// Note that this file is used by both swift-corelibs-libdispatch and the
// Dispatch overlay for Darwin in swift/stdlib/public/Darwin/Dispatch/.
//
//===----------------------------------------------------------------------===//


#ifndef SWIFT_STDLIB_SHIMS_DISPATCHSHIMS_H
#define SWIFT_STDLIB_SHIMS_DISPATCHSHIMS_H

#include <dispatch/dispatch.h>
#if __APPLE__
#include <sys/event.h>
#endif

#ifdef __OBJC__
#define SWIFT_DISPATCH_RETURNS_RETAINED __attribute__((__ns_returns_retained__))
#else
#define SWIFT_DISPATCH_RETURNS_RETAINED
#endif

#define SWIFT_DISPATCH_NOESCAPE __attribute__((__noescape__))

#pragma clang assume_nonnull begin

#ifdef __cplusplus
extern "C" {
#endif

typedef void (^__swift_shims_dispatch_block_t)(void);

#ifdef __OBJC__
typedef id __swift_shims_dispatch_data_t;
#else
typedef void *__swift_shims_dispatch_data_t;
#endif


static inline dispatch_queue_attr_t
_swift_dispatch_queue_concurrent(void) {
  return DISPATCH_QUEUE_CONCURRENT;
}

/* The global queue of a class of service. dispatch_get_global_queue took a class in place of a priority from iOS 8;
   apple-compat's function hands a release before it the priority each class stands for, and is the call itself where
   the release has classes. */
dispatch_queue_t revenant_dispatch_get_global_queue(long identifier, unsigned long flags);

static inline dispatch_queue_t
_swift_dispatch_get_global_queue(long identifier, unsigned long flags) {
  return revenant_dispatch_get_global_queue(identifier, flags);
}

void revenant_dispatch_assert_queue(dispatch_queue_t queue) __asm("_dispatch_assert_queue$V2");
void revenant_assert_queue_barrier(dispatch_queue_t queue) __asm("_dispatch_assert_queue_barrier");
void revenant_assert_queue_not(dispatch_queue_t queue) __asm("_dispatch_assert_queue_not$V2");
dispatch_queue_attr_t _Nullable revenant_queue_attr_make_initially_inactive(dispatch_queue_attr_t _Nullable attr) __asm("_dispatch_queue_attr_make_initially_inactive");
dispatch_queue_attr_t _Nullable revenant_queue_attr_make_with_autorelease_frequency(dispatch_queue_attr_t _Nullable attr, dispatch_autorelease_frequency_t frequency) __asm("_dispatch_queue_attr_make_with_autorelease_frequency");
void revenant_dispatch_activate(dispatch_object_t object) __asm("_dispatch_activate");

static inline void
_swift_dispatch_assert_queue(dispatch_queue_t queue) {
  revenant_dispatch_assert_queue(queue);
}

static inline void
_swift_dispatch_assert_queue_barrier(dispatch_queue_t queue) {
  revenant_assert_queue_barrier(queue);
}

static inline void
_swift_dispatch_assert_queue_not(dispatch_queue_t queue) {
  revenant_assert_queue_not(queue);
}

static inline dispatch_queue_attr_t _Nullable
_swift_dispatch_queue_attr_make_initially_inactive(dispatch_queue_attr_t _Nullable attr) {
  return revenant_queue_attr_make_initially_inactive(attr);
}

static inline dispatch_queue_attr_t _Nullable
_swift_dispatch_queue_attr_make_with_autorelease_frequency(dispatch_queue_attr_t _Nullable attr, dispatch_autorelease_frequency_t frequency) {
  return revenant_queue_attr_make_with_autorelease_frequency(attr, frequency);
}

static inline void
_swift_dispatch_activate(dispatch_source_t source) {
  revenant_dispatch_activate(source);
}

static inline dispatch_queue_t
_swift_dispatch_get_main_queue(void) {
  return dispatch_get_main_queue();
}

static inline dispatch_data_t
_swift_dispatch_data_empty(void) {
  return dispatch_data_empty;
}

static inline __swift_shims_dispatch_block_t _Nullable
_swift_dispatch_data_destructor_default(void) {
  return DISPATCH_DATA_DESTRUCTOR_DEFAULT;
}

static inline __swift_shims_dispatch_block_t
_swift_dispatch_data_destructor_free(void) {
  return _dispatch_data_destructor_free;
}

/* NULL where the release has no munmap destructor (before iOS 7); the overlay then makes its own. */
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunguarded-availability-new"
static inline __swift_shims_dispatch_block_t _Nullable
_swift_dispatch_data_destructor_munmap(void) {
  if (&_dispatch_data_destructor_munmap == NULL) {
    return NULL;
  }
  return _dispatch_data_destructor_munmap;
}
#pragma clang diagnostic pop

#define SWIFT_DISPATCH_SOURCE_TYPE(t)                                          \
  static inline dispatch_source_type_t _swift_dispatch_source_type_##t(void) { \
    return DISPATCH_SOURCE_TYPE_##t;                                           \
  }

SWIFT_DISPATCH_SOURCE_TYPE(DATA_ADD)
SWIFT_DISPATCH_SOURCE_TYPE(DATA_OR)
SWIFT_DISPATCH_SOURCE_TYPE(READ)
SWIFT_DISPATCH_SOURCE_TYPE(SIGNAL)
SWIFT_DISPATCH_SOURCE_TYPE(TIMER)
SWIFT_DISPATCH_SOURCE_TYPE(WRITE)

/* A source type a later release brought: NULL where the release has not got its symbol, which is imported weakly. */
#define SWIFT_DISPATCH_WEAK_SOURCE_TYPE(t, symbol)                             \
  _Pragma("clang diagnostic push")                                             \
  _Pragma("clang diagnostic ignored \"-Wunguarded-availability-new\"")         \
  static inline dispatch_source_type_t _Nullable                               \
  _swift_dispatch_source_type_##t(void) {                                      \
    if (&symbol == NULL) {                                                     \
      return NULL;                                                             \
    }                                                                          \
    return DISPATCH_SOURCE_TYPE_##t;                                           \
  }                                                                            \
  _Pragma("clang diagnostic pop")

/* The source type that replaces its pending data, which iOS 11 brought. */
SWIFT_DISPATCH_WEAK_SOURCE_TYPE(DATA_REPLACE, _dispatch_source_type_data_replace)

#if __APPLE__
SWIFT_DISPATCH_SOURCE_TYPE(MACH_SEND)
SWIFT_DISPATCH_SOURCE_TYPE(MACH_RECV)

/* The memory pressure source type, which iOS 8 brought. */
SWIFT_DISPATCH_WEAK_SOURCE_TYPE(MEMORYPRESSURE, _dispatch_source_type_memorypressure)

/* What reported memory pressure before it: libdispatch has exported this source type since iOS 4.3 and the SDK no longer
   declares it, and the event is NOTE_VM_PRESSURE of <sys/event.h>. It is imported weakly and asked for only where the
   type above is NULL. */
extern const struct dispatch_source_type_s _dispatch_source_type_vm __attribute__((weak_import));

static inline dispatch_source_type_t
_swift_dispatch_source_type_VM(void) {
  return &_dispatch_source_type_vm;
}

static inline unsigned long
_swift_dispatch_vm_pressure(void) {
  return NOTE_VM_PRESSURE;
}
SWIFT_DISPATCH_SOURCE_TYPE(PROC)
SWIFT_DISPATCH_SOURCE_TYPE(VNODE)
#endif

extern void
_swift_dispatch_source_create_abort(void);

SWIFT_DISPATCH_RETURNS_RETAINED
static inline dispatch_source_t
_swift_dispatch_source_create(
    dispatch_source_type_t type,
	uintptr_t handle,
	unsigned long mask,
	dispatch_queue_t _Nullable queue)
{
  dispatch_source_t source = dispatch_source_create(type, handle, mask, queue);
  if (!source) {
    _swift_dispatch_source_create_abort();
  }
  return source;
}

static inline SWIFT_DISPATCH_RETURNS_RETAINED __swift_shims_dispatch_block_t
_swift_dispatch_block_create_with_qos_class(
    dispatch_block_flags_t flags, dispatch_qos_class_t qos,
    int relative_priority, __swift_shims_dispatch_block_t _Nonnull block) {
  return dispatch_block_create_with_qos_class(
      flags, qos, relative_priority, block);
}

static inline __swift_shims_dispatch_block_t
_swift_dispatch_block_create_noescape(
    dispatch_block_flags_t flags,
    __swift_shims_dispatch_block_t SWIFT_DISPATCH_NOESCAPE block) {
  return dispatch_block_create(flags, block);
}

static inline int _swift_dispatch_block_wait(
    __swift_shims_dispatch_block_t block,
    unsigned long long timeout) {
  return dispatch_block_wait(block, timeout);
}

static inline void _swift_dispatch_block_notify(
    __swift_shims_dispatch_block_t block,
    dispatch_queue_t queue,
    __swift_shims_dispatch_block_t notifier) {
  dispatch_block_notify(block, queue, notifier);
}

static inline void _swift_dispatch_block_cancel(
    __swift_shims_dispatch_block_t block) {
  dispatch_block_cancel(block);
}

static inline int _swift_dispatch_block_testcancel(
    __swift_shims_dispatch_block_t block) {
  return dispatch_block_testcancel(block);
}

/* A work item's block carries its flags, and a release before iOS 8 reads none of them: apple-compat's calls submit a
   block made with DISPATCH_BLOCK_BARRIER, or run a source's handler made so, as a barrier there, and are the calls
   themselves where the release has dispatch_block_create. */
void revenant_dispatch_async(dispatch_queue_t queue, __swift_shims_dispatch_block_t block);
void revenant_dispatch_sync(dispatch_queue_t queue, __swift_shims_dispatch_block_t block);
void revenant_dispatch_group_async(dispatch_group_t group, dispatch_queue_t queue, __swift_shims_dispatch_block_t block);
void revenant_dispatch_group_notify(dispatch_group_t group, dispatch_queue_t queue, __swift_shims_dispatch_block_t block);
void revenant_dispatch_after(dispatch_time_t when, dispatch_queue_t queue, __swift_shims_dispatch_block_t block);
void revenant_dispatch_source_set_event_handler(dispatch_source_t source, __swift_shims_dispatch_block_t _Nullable block);

static inline void _swift_dispatch_async(
    dispatch_queue_t queue,
    __swift_shims_dispatch_block_t block) {
  revenant_dispatch_async(queue, block);
}

static inline void _swift_dispatch_sync(
    dispatch_queue_t queue,
    __swift_shims_dispatch_block_t block) {
  revenant_dispatch_sync(queue, block);
}

static inline void _swift_dispatch_barrier_async(
    dispatch_queue_t queue,
    __swift_shims_dispatch_block_t block) {
  dispatch_barrier_async(queue, block);
}

static inline void _swift_dispatch_group_async(
    dispatch_group_t group,
    dispatch_queue_t queue,
    __swift_shims_dispatch_block_t block) {
  revenant_dispatch_group_async((dispatch_group_t)group, queue, block);
}

static inline void _swift_dispatch_group_notify(
    dispatch_group_t group,
    dispatch_queue_t queue,
    __swift_shims_dispatch_block_t block) {
  revenant_dispatch_group_notify(group, queue, block);
}

static inline void _swift_dispatch_after(
    dispatch_time_t when,
    dispatch_queue_t queue,
    __swift_shims_dispatch_block_t block) {
  revenant_dispatch_after(when, queue, block);
}


static inline void _swift_dispatch_apply_current(
    size_t iterations,
    void SWIFT_DISPATCH_NOESCAPE (^block)(intptr_t)) {
  /* No queue is DISPATCH_APPLY_AUTO, which iOS 11 brought; a release before it takes the queue for NULL. The default
     global queue is what the automatic choice stands for. */
  dispatch_apply(iterations, _swift_dispatch_get_global_queue(DISPATCH_QUEUE_PRIORITY_DEFAULT, 0), ^(size_t i){
    block((intptr_t)i);
  });
}

SWIFT_DISPATCH_RETURNS_RETAINED
static inline __swift_shims_dispatch_data_t
_swift_dispatch_data_create(
    const void *buffer,
    size_t size,
    dispatch_queue_t _Nullable queue,
    __swift_shims_dispatch_block_t _Nullable destructor) {
  return dispatch_data_create(buffer, size, queue, destructor);
}

typedef unsigned int (^__swift_shims_dispatch_data_applier)(__swift_shims_dispatch_data_t, size_t, const void *, size_t);

static inline unsigned int
_swift_dispatch_data_apply(
    __swift_shims_dispatch_data_t data,
    __swift_shims_dispatch_data_applier SWIFT_DISPATCH_NOESCAPE applier) {
  return dispatch_data_apply((dispatch_data_t)data, ^bool(dispatch_data_t data, size_t off, const void *loc, size_t size){
    return applier((__swift_shims_dispatch_data_t)data, off, loc, size);
  });
}

static inline void _swift_dispatch_source_set_event_handler(
    dispatch_source_t source,
    __swift_shims_dispatch_block_t _Nullable block) {
  revenant_dispatch_source_set_event_handler(source, block);
}

static inline void _swift_dispatch_source_set_cancel_handler(
    dispatch_source_t source,
    __swift_shims_dispatch_block_t _Nullable block) {
  dispatch_source_set_cancel_handler(source, block);
}

static inline void _swift_dispatch_source_set_registration_handler(
    dispatch_source_t source,
    __swift_shims_dispatch_block_t _Nullable block) {
  dispatch_source_set_registration_handler(source, block);
}

#if defined(__ANDROID__)
extern void _dispatch_install_thread_detach_callback(void (*cb)(void));
#endif

static inline void _swift_dispatch_retain(dispatch_object_t object) {
  dispatch_retain(object);
}

static inline void _swift_dispatch_release(dispatch_object_t object) {
  dispatch_release(object);
}

#ifdef __cplusplus
} // extern "C"
#endif

#pragma clang assume_nonnull end

#endif // SWIFT_STDLIB_SHIMS_DISPATCHSHIMS_H

