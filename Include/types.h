#pragma once

#include <cstdint>

#define NULL 0

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;

typedef float f32;
typedef double f64;

#ifdef __cplusplus

typedef std::uintptr_t uintptr_t;
typedef std::intptr_t intptr_t;

#endif

#if !defined(__cplusplus) || __cplusplus < 201103L
#ifndef static_assert
#define static_assert(COND, MSG) typedef int __static_assert_balls[(COND) ? 1 : -1]
#endif
#endif

#define split(S) __attribute__((section("i." #S))) S
