// Minimal test harness: no framework, just these macros and run_tests.c.
#pragma once

#include <stdio.h>
#include <string.h>
#include <math.h>

extern int test_failures;
extern const char *test_current;

#define CHECK(cond) do { \
    if (!(cond)) { \
        test_failures++; \
        printf("  FAIL %s (%s:%d): %s\n", test_current, __FILE__, __LINE__, #cond); \
    } } while (0)

#define CHECK_EQ_INT(a, b) do { \
    long long a_ = (long long)(a), b_ = (long long)(b); \
    if (a_ != b_) { \
        test_failures++; \
        printf("  FAIL %s (%s:%d): %s == %lld, expected %lld\n", \
               test_current, __FILE__, __LINE__, #a, a_, b_); \
    } } while (0)

#define CHECK_EQ_STR(a, b) do { \
    const char *a_ = (a), *b_ = (b); \
    if (strcmp(a_, b_) != 0) { \
        test_failures++; \
        printf("  FAIL %s (%s:%d): %s == \"%s\", expected \"%s\"\n", \
               test_current, __FILE__, __LINE__, #a, a_, b_); \
    } } while (0)

#define CHECK_NEAR(a, b, tol) do { \
    double a_ = (double)(a), b_ = (double)(b); \
    if (fabs(a_ - b_) > (tol)) { \
        test_failures++; \
        printf("  FAIL %s (%s:%d): %s == %g, expected %g\n", \
               test_current, __FILE__, __LINE__, #a, a_, b_); \
    } } while (0)

typedef void (*test_fn)(void);
typedef struct { const char *name; test_fn fn; } test_case;
