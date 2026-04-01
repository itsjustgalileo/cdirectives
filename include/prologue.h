#ifdef PROLOGUE
#error "prologue.h included twice. Please remove extra instance."
#endif /* PROLOGUE */

#define PROLOGUE_H_

/* ============================================================
   Attribute detection
   ============================================================ */

#ifndef HAS_ATTRIBUTE
#ifdef __has_attribute
#define HAS_ATTRIBUTE(x) __has_attribute(x)
#else
#define HAS_ATTRIBUTE(x) 0
#endif /* __has_attribute */
#endif /* HAS_ATTRIBUTE */

/* ============================================================
   Allocation attributes
   ============================================================ */

#ifndef MALLOC
#if defined(_MSC_VER)
#define MALLOC __declspec(allocator)
#elif HAS_ATTRIBUTE(malloc)
#define MALLOC __attribute__((malloc))
#else
#define MALLOC
#endif /* defined(_MSC_VER) */
#endif /* !MALLOC */

#ifndef ALLOC_SIZE
#if HAS_ATTRIBUTE(alloc_size)
#define ALLOC_SIZE(x) __attribute__((alloc_size(x)))
#else
#define ALLOC_SIZE(x)
#endif /* HAS_ATTRIBUTE(alloc_size) */
#endif /* !ALLOC_SIZE */

#ifndef ALLOC_SIZE2
#if HAS_ATTRIBUTE(alloc_size)
#define ALLOC_SIZE2(x, y) __attribute__((alloc_size(x, y)))
#else
#define ALLOC_SIZE2(x, y)
#endif /* HAS_ATTRIBUTE(alloc_size) */
#endif /* !ALLOC_SIZE2 */

#ifndef ALLOC_ALIGN
#if HAS_ATTRIBUTE(alloc_align)
#define ALLOC_ALIGN(x) __attribute__((alloc_align(x)))
#else
#define ALLOC_ALIGN(x)
#endif /* HAS_ATTRIBUTE(alloc_align) */
#endif /* !ALLOC_ALIGN */

/* ============================================================
   Function hints
   ============================================================ */

#ifndef PURE
#if HAS_ATTRIBUTE(pure)
#define PURE __attribute__((pure))
#else
#define PURE
#endif /* HAS_ATTRIBUTE(pure) */
#endif /* !PURE */

#ifndef CONSTFN
#if HAS_ATTRIBUTE(const)
#define CONSTFN __attribute__((const))
#else
#define CONSTFN
#endif /* HAS_ATTRIBUTE(const) */
#endif /* !CONSTFN */

#ifndef UNUSED
#if HAS_ATTRIBUTE(unused)
#define UNUSED __attribute__((unused))
#else
#define UNUSED
#endif /* HAS_ATTRIBUTE(unused) */
#endif /* !UNUSED */

#ifndef NONNULL
#if HAS_ATTRIBUTE(nonnull)
#define NONNULL(...) __attribute__((nonnull(__VA_ARGS__)))
#else
#define NONNULL(...)
#endif /* HAS_ATTRIBUTE(nonnull) */
#endif /* !NONNULL */

#ifndef RETURNS_NONNULL
#if HAS_ATTRIBUTE(returns_nonnull)
#define RETURNS_NONNULL __attribute__((returns_nonnull))
#else
#define RETURNS_NONNULL
#endif /* HAS_ATTRIBUTE(returns_nonnull) */
#endif /* !RETURNS_NONNULL */

/* ============================================================
   Inlining
   ============================================================ */

#ifndef INLINE
#if defined(_MSC_VER)
#define INLINE __inline
#else
#define INLINE inline
#endif /* defined(_MSC_VER) */
#endif /* !INLINE */

#ifndef FORCEINLINE
#if defined(_MSC_VER)
#define FORCEINLINE static __forceinline
#elif HAS_ATTRIBUTE(always_inline)
#define FORCEINLINE static inline __attribute__((always_inline))
#else
#define FORCEINLINE static inline
#endif /* defined(_MSC_VER) */
#endif /* !FORCEINLINE */

#ifndef NOINLINE
#if defined(_MSC_VER)
#define NOINLINE __declspec(noinline)
#elif HAS_ATTRIBUTE(noinline)
#define NOINLINE __attribute__((noinline))
#else
#define NOINLINE
#endif /* defined(_MSC_VER) */
#endif /* !NOINLINE */

/* ============================================================
   Diagnostics
   ============================================================ */

#ifndef DEPRECATED
#if defined(_MSC_VER)
#define DEPRECATED __declspec(deprecated)
#elif HAS_ATTRIBUTE(deprecated)
#define DEPRECATED __attribute__((deprecated))
#else
#define DEPRECATED
#endif /* defined(_MSC_VER) */
#endif /* !DEPRECATED */

#ifndef DEPRECATEDM
#if defined(_MSC_VER)
#define DEPRECATEDM(msg) __declspec(deprecated(msg))
#elif HAS_ATTRIBUTE(deprecated)
#define DEPRECATEDM(msg) __attribute__((deprecated(msg)))
#else
#define DEPRECATEDM(msg)
#endif /* defined(_MSC_VER) */
#endif /* !DEPRECATEDM */

#ifndef NODISCARD
#if defined(__cplusplus) && (__cplusplus >= 201703L)
#define NODISCARD [[nodiscard]]
#elif HAS_ATTRIBUTE(warn_unused_result)
#define NODISCARD __attribute__((warn_unused_result))
#elif defined(_MSC_VER)
#define NODISCARD _Check_return_
#else
#define NODISCARD
#endif /* defined(__cplusplus) && (__cplusplus >= 201703L) */
#endif /* !NODISCARD */

/* ============================================================
   Control flow hints
   ============================================================ */

#ifndef FALLTHROUGH
#if (defined(__cplusplus) && (__cplusplus >= 201703L))                         \
    || (defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 202311L))
#define FALLTHROUGH [[fallthrough]]
#elif HAS_ATTRIBUTE(fallthrough)
#define FALLTHROUGH __attribute__((fallthrough))
#else
#define FALLTHROUGH ((void)0)
#endif /* (defined(__cplusplus) && (__cplusplus >= 201703L))                   \
          || (defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 202311L)) */
#endif /* !FALLTHROUGH */

/* ============================================================
   Layout utilities
   ============================================================ */

#ifndef OFFSETOF
#ifdef offsetof
#define OFFSETOF(type, member) offsetof(type, member)
#else
#define OFFSETOF(type, member) ((size_t)&(((type *)0)->member))
#endif /* offsetof */
#endif /* OFFSETOF */

#ifndef ALIGNOF
#if defined(__cplusplus)
#define ALIGNOF(T) alignof(T)
#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)
#define ALIGNOF(T) _Alignof(T)
#elif defined(_MSC_VER)
#define ALIGNOF(T) __alignof(T)
#else
#define ALIGNOF(T)                                                             \
    OFFSETOF(                                                                  \
        struct {                                                               \
            char c;                                                            \
            T x;                                                               \
        },                                                                     \
        x)
#endif /* defined(__cplusplus) */
#endif /* !ALIGNOF */

#ifndef ALIGNAS
#if defined(__cplusplus) && (__cplusplus >= 201103L)
#define ALIGNAS(x) alignas(x)
#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)
#define ALIGNAS(x) _Alignas(x)
#elif defined(_MSC_VER)
#define ALIGNAS(x) __declspec(align(x))
#elif HAS_ATTRIBUTE(aligned)
#define ALIGNAS(x) __attribute__((aligned(x)))
#else
#error "ALIGNAS unsupported"
#endif /* defined(__cplusplus) && (__cplusplus >= 201103L) */
#endif /* !ALIGNAS */

/* ============================================================
   Flexible arrays
   ============================================================ */

#ifndef FLEXARRAY
#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#define FLEXARRAY []
#elif defined(__GNUC__)
#define FLEXARRAY [0]
#else
#define FLEXARRAY [1]
#endif /* defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L) */
#endif /* !FLEXARRAY */

/* ============================================================
   Format checking
   ============================================================ */

#ifndef PRINTF_FORMAT
#if defined(__GNUC__) || defined(__clang__)
#ifdef __MINGW_PRINTF_FORMAT
#define PRINTF_FORMAT(a, b) __attribute__((format(__MINGW_PRINTF_FORMAT, a, b)))
#else
#define PRINTF_FORMAT(a, b) __attribute__((format(printf, a, b)))
#endif /* __MINGW_PRINTF_FORMAT */
#else
#define PRINTF_FORMAT(a, b)
#endif /* defined(__GNUC__) || defined(__clang__) */
#endif /* !PRINTF_FORMAT */

#ifndef SCANF_FORMAT
#if defined(__GNUC__) || defined(__clang__)
#define SCANF_FORMAT(a, b) __attribute__((format(scanf, a, b)))
#else
#define SCANF_FORMAT(a, b)
#endif /* defined(__GNUC__) || defined(__clang__) */
#endif /* !SCANF_FORMAT */

/* ============================================================
   ABI / DLL visibility
   ============================================================ */

#ifndef CAPI
#if defined(DLL_EXPORT)
#ifdef _WIN32
#define CAPI __declspec(dllexport)
#elif HAS_ATTRIBUTE(visibility)
#define CAPI __attribute__((visibility("default")))
#else
#define CAPI
#endif /* _WIN32 */
#elif defined(DLL_IMPORT)
#ifdef _WIN32
#define CAPI __declspec(dllimport)
#else
#define CAPI
#endif /* _WIN32 */
#else
#define CAPI
#endif /* defined(DLL_EXPORT) */
#endif /* !CAPI */

/* ============================================================
   Calling conventions
   ============================================================ */

#ifndef CCALL
#if defined(_MSC_VER)
#define CCALL __cdecl
#else
#define CCALL
#endif /* !CCALL */
#endif /* defined(_MSC_VER) */

#ifndef CCALLBACK
#if defined(_MSC_VER)
#define CCALLBACK __stdcall
#else
#define CCALLBACK
#endif /* !CCALLBACK */
#endif /* defined(_MSC_VER) */

/* ============================================================
   Assumptions
   ============================================================ */
#ifndef ASSUME
#if (defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 202311L))               \
    || (defined(__cplusplus) && (__cplusplus >= 202302L))
#define ASSUME(x) [[assume(x)]]
#elif HAS_ATTRIBUTE(assume)
#define ASSUME(x) __attribute__((assume(x)))
#elif defined(_MSC_VER)
#define ASSUME(x) __assume(x)
#else
#define ASSUME(x)
#endif /* (defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 202311L))         \
          || (defined(__cplusplus) && (__cplusplus >= 202302L)) */
#endif /* !ASSUME */

/* ============================================================
   Structure packing
   ============================================================ */

#ifdef _MSC_VER
#if defined(_WIN64)
#pragma pack(push, 8)
#else
#pragma pack(push, 4)
#endif /* defined(_WIN64) */
#endif /* _MSC_VER */
