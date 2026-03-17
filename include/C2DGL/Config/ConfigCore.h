////////////////////////////////////////////////////////////////////////////////
///
/// @file Config.h
///
/// @brief Core configuration
///
///  This header provides:
/// - visibility macros for shared/static builds,
/// - basic utility macros and types used across the library.
///
/// @author Hugo Duda
///
/// @date 2025-12-03
///
/// @copyright MIT License
///
////////////////////////////////////////////////////////////////////////////////

#ifndef C2DGL_CONFIG_CORE_H
    #define C2DGL_CONFIG_CORE_H

    /**
     * @def NON_NULL
     * @brief Annotates pointers that must not be NULL.
     *
     * This is used in array subscript contexts to trigger compiler warnings
     * when a pointer known to be non-null is checked or dereferenced.
     *
     * Example:
     * @code              \
     *     ptr[NON_NULL]; \
     * @endcode
     */
    #define C2DGL_NonNull static 1

    /**
     * @def C2DGL_True
     * @brief Boolean true value for C2DGL.
     */
    #define C2DGL_True  1

    /**
     * @def C2DGL_False
     * @brief Boolean false value for C2DGL.
     */
    #define C2DGL_False 0

    typedef enum : uint8_t
    {
        C2DGL_STATUS_OK      = (1u << 0),
        C2DGL_STATUS_FATAL   = (1u << 1),
        C2DGL_STATUS_ERROR   = (1u << 2),
        C2DGL_STATUS_WARNING = (1u << 3),
        C2DGL_STATUS_LOG     = (1u << 4)
    } C2DGL_Status;

    #if defined(__GNUC__)
        __attribute__((access(read_only, 2), nonnull(2)))
    #endif
    void c2dgl_report(C2DGL_Status status, const char message[const restrict C2DGL_NonNull]);

    #define C2DGL_report(condition, status, message, return_val)    \
    if (condition) {                                                \
        c2dgl_report(status, message);                              \
        return return_val;                                          \
    }

    /**
     * @def NULLABLE
     * @brief Optional nullability annotation for Clang.
     *
     * Expands to `_Nullable` on supported Clang versions.
     * On other compilers, expands to nothing.
     */
    #if defined(__clang__) && __has_feature(nullability)
        #define NULLABLE _Nullable
    #else
        #define NULLABLE
    #endif

    /**
     * @def C2DGL_API
     * @brief Controls symbol visibility for shared/static builds.
     *
     * When building a shared library, public symbols should be exported
     * with default visibility. For static builds, this macro expands to
     * an empty definition.
     */
    #if defined(C2DGL_SHARED_BUILD)
        #define C2DGL_API __attribute__((visibility("default")))
    #else
        #define C2DGL_API
    #endif

#endif /* C2DGL_CONFIG_CORE_H */
