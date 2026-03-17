////////////////////////////////////////////////////////////////////////////////
///
/// @file ConfigStruct.h
///
/// @brief Struct initialization interface for C2DGL.
///
///  This header provides:
/// - global initialization and termination entry points,
///
/// @author Hugo Duda
///
/// @date 2025-12-03
///
/// @copyright MIT License
///
////////////////////////////////////////////////////////////////////////////////

#ifndef C2DGL_CONFIG_STRUCT_H
    #define C2DGL_CONFIG_STRUCT_H

    /**
     * @typedef C2DGL_Bool
     * @brief Boolean type used throughout the C2DGL library.
     *
     * Values must be either ::C2DGL_True or ::C2DGL_False.
     */
    typedef uint8_t C2DGL_Bool;

    /**
     * @struct C2DGL_Config_s
     * @brief Structure holding function pointers to global initialization routines.
     *
     * This structure acts as a namespace for core setup and teardown functions.
     * It must be used before accessing any other part of the library.
     *
     * Typical usage:
     * @code \
     *     C2DGL_config.init(); \
     *     // ... use C2DGL subsystems ... \
     *     C2DGL_config.destroy();
     * @endcode
     */
    typedef struct C2DGL_Config
    {
        /**
         * @brief Initialize the C2DGL core systems.
         *
         * This function is expected to:
         * - initialize GLFW (`glfwInit()`),
         * - configure global error callbacks,
         * - prepare internal global state needed by other modules.
         *
         * Must be called before using ::C2DGL_window or any other subsystem.
         */
        void (*init)(void);

        /**
         * @brief Terminate the C2DGL core systems.
         *
         * This function is expected to:
         * - terminate GLFW (`glfwTerminate()`),
         * - release any resources allocated during initialization.
         *
         * Should be called once, after all C2DGL usage is complete.
         */
        void (*destroy)(void);

        void (*enableDebug)(void);

        C2DGL_Bool (*getDebug)(void);

    } C2DGL_Config;

    /**
     * @brief Global configuration namespace instance.
     *
     * Provides access to ::C2DGL_Config_s initialization and termination methods.
     */
    extern const C2DGL_Config C2DGL_config;

#endif /* C2DGL_CONFIG_STRUCT_H  */
