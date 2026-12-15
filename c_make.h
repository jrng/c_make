// c_make.h - MIT License
// See end of file for full license

/* To get started put this into a c_make.c(pp) file
   in your project's root directory:

#define C_MAKE_IMPLEMENTATION
#include "c_make.h"

C_MAKE_INFO(commands_info, configs_info)
{
    add_default_info(commands_info, configs_info);
}

C_MAKE_ENTRY(command, argument_count, arguments)
{
    if (strings_are_equal(command, COMMAND_BUILD))
    {
        // build commands
    }
    else
    {
        handle_default_commands(command, argument_count, arguments);
    }
}

*/

// TODO:
// - documentation
// - improve c_make_command_to_string()
// - improve c_make_command_append_command_line()

#ifndef __C_MAKE_INCLUDE__
#define __C_MAKE_INCLUDE__

#define C_MAKE_PLATFORM_ANDROID 0
#define C_MAKE_PLATFORM_FREEBSD 0
#define C_MAKE_PLATFORM_WINDOWS 0
#define C_MAKE_PLATFORM_LINUX   0
#define C_MAKE_PLATFORM_MACOS   0
#define C_MAKE_PLATFORM_WEB     0

#if defined(__ANDROID__)
#  undef C_MAKE_PLATFORM_ANDROID
#  define C_MAKE_PLATFORM_ANDROID 1
#elif defined(__FreeBSD__)
#  undef C_MAKE_PLATFORM_FREEBSD
#  define C_MAKE_PLATFORM_FREEBSD 1
#elif defined(_WIN32)
#  undef C_MAKE_PLATFORM_WINDOWS
#  define C_MAKE_PLATFORM_WINDOWS 1
#elif defined(__linux__)
#  undef C_MAKE_PLATFORM_LINUX
#  define C_MAKE_PLATFORM_LINUX 1
#elif defined(__APPLE__) && defined(__MACH__)
#  undef C_MAKE_PLATFORM_MACOS
#  define C_MAKE_PLATFORM_MACOS 1
#elif defined(__wasm__)
#  undef C_MAKE_PLATFORM_WEB
#  define C_MAKE_PLATFORM_WEB 1
#endif

#define C_MAKE_ARCHITECTURE_AMD64   0
#define C_MAKE_ARCHITECTURE_AARCH64 0
#define C_MAKE_ARCHITECTURE_RISCV64 0
#define C_MAKE_ARCHITECTURE_WASM32  0
#define C_MAKE_ARCHITECTURE_WASM64  0

#if C_MAKE_PLATFORM_WINDOWS
#  if defined(__MINGW32__)
#    if defined(__x86_64__)
#      undef C_MAKE_ARCHITECTURE_AMD64
#      define C_MAKE_ARCHITECTURE_AMD64 1
#    elif defined(__aarch64__)
#      undef C_MAKE_ARCHITECTURE_AARCH64
#      define C_MAKE_ARCHITECTURE_AARCH64 1
#    elif defined(__riscv) && (__riscv_xlen == 64)
#      undef C_MAKE_ARCHITECTURE_RISCV64
#      define C_MAKE_ARCHITECTURE_RISCV64 1
#    endif
#  else
#    if defined(_M_ARM64)
#      undef C_MAKE_ARCHITECTURE_AARCH64
#      define C_MAKE_ARCHITECTURE_AARCH64 1
#    elif defined(_M_AMD64)
#      undef C_MAKE_ARCHITECTURE_AMD64
#      define C_MAKE_ARCHITECTURE_AMD64 1
#    endif
#  endif
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
#  if defined(__x86_64__)
#    undef C_MAKE_ARCHITECTURE_AMD64
#    define C_MAKE_ARCHITECTURE_AMD64 1
#  elif defined(__aarch64__)
#    undef C_MAKE_ARCHITECTURE_AARCH64
#    define C_MAKE_ARCHITECTURE_AARCH64 1
#  elif defined(__riscv) && (__riscv_xlen == 64)
#    undef C_MAKE_ARCHITECTURE_RISCV64
#    define C_MAKE_ARCHITECTURE_RISCV64 1
#  endif
#elif C_MAKE_PLATFORM_WEB
#  if defined(__wasm32__)
#    undef C_MAKE_ARCHITECTURE_WASM32
#    define C_MAKE_ARCHITECTURE_WASM32 1
#  elif defined(__wasm64__)
#    undef C_MAKE_ARCHITECTURE_WASM64
#    define C_MAKE_ARCHITECTURE_WASM64 1
#  endif
#endif

#if defined(__clang__)
#  define CMakePrintfFormat(format_string_index, argument_start_index) __attribute__ ((format (printf, format_string_index, argument_start_index)))
#elif defined(__GNUC__)
#  define CMakePrintfFormat(format_string_index, argument_start_index) __attribute__ ((format (gnu_printf, format_string_index, argument_start_index)))
#else
#  define CMakePrintfFormat(format_string_index, argument_start_index)
#endif

#ifdef __cplusplus
#  define CMakeCLiteral(type) type
#else
#  define CMakeCLiteral(type) (type)
#endif

#define _CMakeStr(str) #str
#define CMakeStr(str) _CMakeStr(str)

#define CMakeArrayCount(array) (sizeof(array)/sizeof((array)[0]))

#define CMakeNArgs(...) __CMakeNArgs(_CMakeNArgs(__VA_ARGS__, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0))
#define __CMakeNArgs(x) x
#define _CMakeNArgs(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, n, ...) n

#define CMakeStringEmpty (CMakeCLiteral(CMakeString) { 0, 0 })
#define CMakeStringMake(data, count) (CMakeCLiteral(CMakeString) { (count), (data) })
#define CMakeStringConstant(str) { sizeof(str) - 1, (char *) (str) }
#define CMakeStringLiteral(str) (CMakeCLiteral(CMakeString) { sizeof(str) - 1, (char *) (str) })
#define CMakeCString(str) (CMakeCLiteral(CMakeString) { c_make_get_c_string_length(str), (char *) (str) })

#define CMakeCommandInit CMakeCLiteral(CMakeCommand) { 0, 0, 0 }

#define CMakeVersionMake(major, minor, patch, build) CMakeCLiteral(CMakeVersion) { (major), (minor), (patch), (build) }

#define c_make_string_formated(format, ...) c_make_string_formated_with_memory(&_c_make_context.public_memory, format, __VA_ARGS__)
#define c_make_c_string_formated(format, ...) c_make_c_string_formated_with_memory(&_c_make_context.public_memory, format, __VA_ARGS__)

#define c_make_string_replace_all(str, pattern, replace) c_make_string_replace_all_with_memory(&_c_make_context.public_memory, str, pattern, replace)
#define c_make_string_to_c_string(str) c_make_string_to_c_string_with_memory(&_c_make_context.public_memory, str)

#define c_make_find_program(program_name) c_make_find_program_with_memory(&_c_make_context.public_memory, program_name)

#define c_make_string_concat(...) c_make_string_concat_va(&_c_make_context.public_memory, CMakeNArgs(__VA_ARGS__), __VA_ARGS__)
#define c_make_string_path_concat(...) c_make_string_path_concat_va(&_c_make_context.public_memory, CMakeNArgs(__VA_ARGS__), __VA_ARGS__)
#define c_make_string_concat_with_memory(memory, ...) c_make_string_concat_va(memory, CMakeNArgs(__VA_ARGS__), __VA_ARGS__)
#define c_make_string_path_concat_with_memory(memory, ...) c_make_string_path_concat_va(memory, CMakeNArgs(__VA_ARGS__), __VA_ARGS__)

#define c_make_c_string_concat(...) c_make_c_string_concat_va(&_c_make_context.public_memory, CMakeNArgs(__VA_ARGS__), __VA_ARGS__)
#define c_make_c_string_path_concat(...) c_make_c_string_path_concat_va(&_c_make_context.public_memory, CMakeNArgs(__VA_ARGS__), __VA_ARGS__)
#define c_make_c_string_concat_with_memory(memory, ...) c_make_c_string_concat_va(memory, CMakeNArgs(__VA_ARGS__), __VA_ARGS__)
#define c_make_c_string_path_concat_with_memory(memory, ...) c_make_c_string_path_concat_va(memory, CMakeNArgs(__VA_ARGS__), __VA_ARGS__)

#define c_make_command_append(command, ...) c_make_command_append_va(command, CMakeNArgs(__VA_ARGS__), __VA_ARGS__ )
#define c_make_command_run(command, ...) c_make_command_run_with_options(command, CMakeCLiteral(CMakeRunOptions) { __VA_ARGS__ })

#if defined(C_MAKE_STATIC)
#  define C_MAKE_DEF static
#else
#  define C_MAKE_DEF extern
#endif

#if C_MAKE_PLATFORM_WINDOWS

#  define UNICODE
#  define _UNICODE
#  define NOMINMAX
#  include <windows.h>

#  define CMakeNewLine "\r\n"
#  define CMakeIfWindows(expr) expr

typedef HANDLE CMakeProcessId;

#  define CMakeInvalidProcessId INVALID_HANDLE_VALUE

#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS

#  include <dirent.h>
#  include <sys/wait.h>

#  define CMakeNewLine "\n"
#  define CMakeIfWindows(expr)

typedef pid_t CMakeProcessId;

#  define CMakeInvalidProcessId (-1)

#endif

#if C_MAKE_PLATFORM_FREEBSD
#  include <sys/sysctl.h>
#elif C_MAKE_PLATFORM_MACOS
#  include <libproc.h>
#endif

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#else
#  include <stdbool.h>
#endif

#define C_MAKE_COMMAND_SETUP CMakeStringLiteral("setup")
#define C_MAKE_COMMAND_BUILD CMakeStringLiteral("build")

typedef enum CMakeProgramState
{
    CMakeProgramStateIdle    = 0,
    CMakeProgramStateWorking = 1,
    CMakeProgramStateDone    = 2,
    CMakeProgramStateBlocked = 3,
    CMakeProgramStateError   = 4,
    CMakeProgramStateClear   = 5,
} CMakeProgramState;

typedef enum CMakeLogLevel
{
    CMakeLogLevelRaw     = 0,
    CMakeLogLevelInfo    = 1,
    CMakeLogLevelWarning = 2,
    CMakeLogLevelError   = 3,
} CMakeLogLevel;

typedef enum CMakePlatform
{
    CMakePlatformAndroid = 0,
    CMakePlatformFreeBsd = 1,
    CMakePlatformWindows = 2,
    CMakePlatformLinux   = 3,
    CMakePlatformMacOs   = 4,
    CMakePlatformWeb     = 5,
} CMakePlatform;

typedef enum CMakeArchitecture
{
    CMakeArchitectureUnknown = 0,
    CMakeArchitectureAmd64   = 1,
    CMakeArchitectureAarch64 = 2,
    CMakeArchitectureRiscv64 = 3,
    CMakeArchitectureWasm32  = 4,
    CMakeArchitectureWasm64  = 5,
} CMakeArchitecture;

typedef enum CMakeBuildType
{
    CMakeBuildTypeDebug    = 0,
    CMakeBuildTypeRelDebug = 1,
    CMakeBuildTypeRelease  = 2,
} CMakeBuildType;

typedef struct CMakeMemory
{
    size_t used;
    size_t allocated;
    void *base;
} CMakeMemory;

typedef struct CMakeTemporaryMemory
{
    CMakeMemory *memory;
    size_t used;
} CMakeTemporaryMemory;

typedef struct CMakeString
{
    size_t count;
    char *data;
} CMakeString;

#define CMakeStringFmt ".*s"
#define CMakeStringArg(str) (int) (str).count, (str).data

typedef struct CMakeInfo
{
    CMakeString name;
    CMakeString desc;
} CMakeInfo;

typedef struct CMakeInfoArray
{
    size_t count;
    size_t allocated;
    CMakeInfo *items;
    CMakeMemory *memory;
} CMakeInfoArray;

typedef struct CMakeStringArray
{
    size_t count;
    size_t allocated;
    CMakeString *items;
    CMakeMemory *memory;
} CMakeStringArray;

typedef struct CMakeCommand
{
    size_t count;
    size_t allocated;
    const char **items;
} CMakeCommand;

typedef struct CMakeRunOptions
{
    bool no_reset;
    const char *working_directory;
    CMakeString *stdout_str;
    CMakeString *stderr_str;
    CMakeMemory *memory;
} CMakeRunOptions;

typedef struct CMakeConfigValue
{
    bool is_valid;
    const char *val;
} CMakeConfigValue;

typedef struct CMakeConfigEntry
{
    CMakeString key;
    CMakeString value;
} CMakeConfigEntry;

typedef struct CMakeConfig
{
    size_t count;
    size_t allocated;
    CMakeConfigEntry *items;
} CMakeConfig;

typedef struct CMakeProcess
{
    CMakeProcessId id;
    bool exited;
    bool succeeded;
} CMakeProcess;

typedef enum CMakeFileType
{
    CMakeFileTypeDirectory = 0,
    CMakeFileTypeRegular   = 1,
    CMakeFileTypeOther     = 2,
} CMakeFileType;

typedef struct CMakeDirectoryEntry
{
    CMakeFileType type;
    CMakeString name;
} CMakeDirectoryEntry;

typedef struct CMakeDirectory
{
    CMakeDirectoryEntry entry;
    const char *path;

#if C_MAKE_PLATFORM_WINDOWS
    bool first_read;
    HANDLE handle;
    WIN32_FIND_DATA find_data;
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
    DIR *handle;
#endif
} CMakeDirectory;

typedef struct CMakeProcessGroup
{
    size_t count;
    size_t allocated;
    CMakeProcess *items;
} CMakeProcessGroup;

typedef struct CMakeContext
{
    bool verbose;
    bool did_fail;
    bool sequential;

    CMakePlatform target_platform;
    CMakeArchitecture target_architecture;
    CMakeBuildType build_type;

    const char *program_name;

    const char *build_path;
    const char *source_path;

    CMakeConfig config;
    CMakeMemory permanent_memory;
    CMakeMemory public_memory;
    CMakeMemory temporary_memories[2];

    CMakeProcessGroup process_group;

    bool shell_initialized;

    const char *reset;
    const char *color_black;
    const char *color_red;
    const char *color_green;
    const char *color_yellow;
    const char *color_blue;
    const char *color_magenta;
    const char *color_cyan;
    const char *color_white;
    const char *color_bright_black;
    const char *color_bright_red;
    const char *color_bright_green;
    const char *color_bright_yellow;
    const char *color_bright_blue;
    const char *color_bright_magenta;
    const char *color_bright_cyan;
    const char *color_bright_white;
} CMakeContext;

typedef struct CMakeVersion
{
    unsigned int major;
    unsigned int minor;
    unsigned int patch;
    unsigned int build;
} CMakeVersion;

typedef struct CMakeSoftwarePackage
{
    const char *root_path;
    CMakeVersion version;
} CMakeSoftwarePackage;

typedef struct CMakeAndroidSdk
{
    CMakeSoftwarePackage ndk;
    CMakeSoftwarePackage platforms;
    CMakeSoftwarePackage build_tools;
} CMakeAndroidSdk;

#if !defined(C_MAKE_NO_ENTRY_POINT)

#  define C_MAKE_INFO(__commands_info_name__, __configs_info_name__) \
        void _c_make_info_(CMakeInfoArray *__commands_info_name__, CMakeInfoArray *__configs_info_name__)
#  define C_MAKE_ENTRY(__command_name__, __argument_count_name__, __arguments_name__) \
        void _c_make_entry_(CMakeString __command_name__, size_t __argument_count_name__, CMakeString *__arguments_name__)

C_MAKE_INFO(commands_info, configs_info);
C_MAKE_ENTRY(command, argument_count, arguments);

#  define C_MAKE_INFO_DEFAULT() C_MAKE_INFO(commands_info, configs_info) { (void) commands_info; (void) configs_info; }

#endif // !defined(C_MAKE_NO_ENTRY_POINT)

static inline size_t
c_make_get_c_string_length(const char *str)
{
    size_t length = 0;
    if (str)
    {
        while (*str++) length += 1;
    }
    return length;
}

static inline CMakePlatform
c_make_get_host_platform(void)
{
#if C_MAKE_PLATFORM_ANDROID
    return CMakePlatformAndroid;
#elif C_MAKE_PLATFORM_FREEBSD
    return CMakePlatformFreeBsd;
#elif C_MAKE_PLATFORM_WINDOWS
    return CMakePlatformWindows;
#elif C_MAKE_PLATFORM_LINUX
    return CMakePlatformLinux;
#elif C_MAKE_PLATFORM_MACOS
    return CMakePlatformMacOs;
#elif C_MAKE_PLATFORM_WEB
    return CMakePlatformWeb;
#endif
}

static inline CMakeArchitecture
c_make_get_host_architecture(void)
{
#if C_MAKE_ARCHITECTURE_AMD64
    return CMakeArchitectureAmd64;
#elif C_MAKE_ARCHITECTURE_AARCH64
    return CMakeArchitectureAarch64;
#elif C_MAKE_ARCHITECTURE_RISCV64
    return CMakeArchitectureRiscv64;
#elif C_MAKE_ARCHITECTURE_WASM32
    return CMakeArchitectureWasm32;
#elif C_MAKE_ARCHITECTURE_WASM64
    return CMakeArchitectureWasm64;
#else
    return CMakeArchitectureUnknown;
#endif
}

static inline const char *
c_make_get_platform_name(CMakePlatform platform)
{
    const char *name = "";

    switch (platform)
    {
        case CMakePlatformAndroid: name = "android"; break;
        case CMakePlatformFreeBsd: name = "freebsd"; break;
        case CMakePlatformWindows: name = "windows"; break;
        case CMakePlatformLinux:   name = "linux";   break;
        case CMakePlatformMacOs:   name = "macos";   break;
        case CMakePlatformWeb:     name = "web";     break;
    }

    return name;
}

static inline const char *
c_make_get_architecture_name(CMakeArchitecture architecture)
{
    const char *name = "";

    switch (architecture)
    {
        case CMakeArchitectureUnknown: name = "unknown"; break;
        case CMakeArchitectureAmd64:   name = "amd64";   break;
        case CMakeArchitectureAarch64: name = "aarch64"; break;
        case CMakeArchitectureRiscv64: name = "riscv64"; break;
        case CMakeArchitectureWasm32:  name = "wasm32";  break;
        case CMakeArchitectureWasm64:  name = "wasm64";  break;
    }

    return name;
}

C_MAKE_DEF void c_make_set_failed(bool failed);
C_MAKE_DEF bool c_make_get_failed(void);
C_MAKE_DEF void c_make_set_program_status(CMakeProgramState state);
C_MAKE_DEF void c_make_log(CMakeLogLevel log_level, const char *format, ...) CMakePrintfFormat(2, 3);

C_MAKE_DEF CMakeString c_make_string_formated_with_memory(CMakeMemory *memory, const char *format, ...) CMakePrintfFormat(2, 3);
C_MAKE_DEF const char *c_make_c_string_formated_with_memory(CMakeMemory *memory, const char *format, ...) CMakePrintfFormat(2, 3);

C_MAKE_DEF void *c_make_memory_allocate(CMakeMemory *memory, size_t size);
C_MAKE_DEF void *c_make_memory_reallocate(CMakeMemory *memory, void *old_ptr, size_t old_size, size_t new_size);
C_MAKE_DEF size_t c_make_memory_get_used(CMakeMemory *memory);
C_MAKE_DEF void c_make_memory_set_used(CMakeMemory *memory, size_t used);

C_MAKE_DEF void *c_make_allocate(size_t size);
C_MAKE_DEF size_t c_make_memory_save(void);
C_MAKE_DEF void c_make_memory_restore(size_t saved);

C_MAKE_DEF CMakeTemporaryMemory c_make_begin_temporary_memory(size_t conflict_count, CMakeMemory **conflicts);
C_MAKE_DEF void c_make_end_temporary_memory(CMakeTemporaryMemory temp_memory);

C_MAKE_DEF void c_make_add_info(CMakeInfoArray *info_array, CMakeString name, CMakeString desc);

C_MAKE_DEF void c_make_command_append_va(CMakeCommand *command, size_t count, ...);
C_MAKE_DEF void c_make_command_append_slice(CMakeCommand *command, size_t count, const char **items);
C_MAKE_DEF void c_make_command_append_command_line(CMakeCommand *command, const char *str);
C_MAKE_DEF void c_make_command_append_output_object(CMakeCommand *command, const char *output_path, CMakePlatform platform);
C_MAKE_DEF void c_make_command_append_output_executable(CMakeCommand *command, const char *output_path, CMakePlatform platform);
C_MAKE_DEF void c_make_command_append_output_shared_library(CMakeCommand *command, const char *output_path, CMakePlatform platform);
C_MAKE_DEF void c_make_command_append_input_static_library(CMakeCommand *command, const char *input_path, CMakePlatform platform);
C_MAKE_DEF void c_make_command_append_default_compiler_flags(CMakeCommand *command, CMakeBuildType build_type);
C_MAKE_DEF void c_make_command_append_default_linker_flags(CMakeCommand *command, CMakeArchitecture architecture);
C_MAKE_DEF CMakeString c_make_command_to_string(CMakeMemory *memory, CMakeCommand command);

C_MAKE_DEF bool c_make_strings_are_equal(CMakeString a, CMakeString b);
C_MAKE_DEF void c_make_string_advance(CMakeString *str, size_t count);
C_MAKE_DEF bool c_make_string_ends_with(CMakeString str, CMakeString suffix);
C_MAKE_DEF bool c_make_string_starts_with(CMakeString str, CMakeString prefix);
C_MAKE_DEF CMakeString c_make_copy_string(CMakeMemory *memory, CMakeString str);
C_MAKE_DEF CMakeString c_make_string_split_left(CMakeString *str, char c);
C_MAKE_DEF CMakeString c_make_string_split_right(CMakeString *str, char c);
C_MAKE_DEF CMakeString c_make_string_split_right_path_separator(CMakeString *str);
C_MAKE_DEF CMakeString c_make_string_trim(CMakeString str);
C_MAKE_DEF CMakeString c_make_string_trim_characters(CMakeString str, CMakeString chars);
C_MAKE_DEF size_t c_make_string_find(CMakeString str, CMakeString pattern);
C_MAKE_DEF CMakeString c_make_string_replace_all_with_memory(CMakeMemory *memory, CMakeString str, CMakeString pattern, CMakeString replace);
C_MAKE_DEF char *c_make_string_to_c_string_with_memory(CMakeMemory *memory, CMakeString str);

C_MAKE_DEF bool c_make_parse_integer(CMakeString *str, int *value);
C_MAKE_DEF bool c_make_parse_version(CMakeString *str, CMakeVersion *version);
C_MAKE_DEF bool c_make_version_is_equal(CMakeVersion a, CMakeVersion b);
C_MAKE_DEF bool c_make_version_is_greater(CMakeVersion a, CMakeVersion b);
C_MAKE_DEF bool c_make_version_is_greater_or_equal(CMakeVersion a, CMakeVersion b);

C_MAKE_DEF CMakePlatform c_make_get_target_platform(void);
C_MAKE_DEF CMakeArchitecture c_make_get_target_architecture(void);
C_MAKE_DEF CMakeBuildType c_make_get_build_type(void);
C_MAKE_DEF const char *c_make_get_build_path(void);
C_MAKE_DEF const char *c_make_get_source_path(void);
C_MAKE_DEF const char *c_make_get_install_prefix(void);

C_MAKE_DEF const char *c_make_get_host_ar(void);
C_MAKE_DEF const char *c_make_get_target_ar(void);
C_MAKE_DEF const char *c_make_get_host_c_compiler(void);
C_MAKE_DEF const char *c_make_get_target_c_compiler(void);
C_MAKE_DEF const char *c_make_get_target_c_flags(void);
C_MAKE_DEF const char *c_make_get_host_cpp_compiler(void);
C_MAKE_DEF const char *c_make_get_target_cpp_compiler(void);
C_MAKE_DEF const char *c_make_get_target_cpp_flags(void);

C_MAKE_DEF const char *c_make_get_pkg_config(void);
C_MAKE_DEF bool c_make_pkg_config_find_package(const char *name);

C_MAKE_DEF bool c_make_find_package(const char *name, const char *directory, CMakeString prefix, CMakeSoftwarePackage *software_package);
C_MAKE_DEF bool c_make_get_package(const char *name, CMakeSoftwarePackage *software_package);

C_MAKE_DEF bool c_make_find_visual_studio(CMakeSoftwarePackage *visual_studio_install);
C_MAKE_DEF bool c_make_find_windows_sdk(CMakeSoftwarePackage *windows_sdk);
C_MAKE_DEF bool c_make_get_visual_studio(CMakeSoftwarePackage *visual_studio_install);
C_MAKE_DEF bool c_make_get_windows_sdk(CMakeSoftwarePackage *windows_sdk);
C_MAKE_DEF const char *c_make_get_msvc_library_manager(CMakeArchitecture target_architecture);
C_MAKE_DEF const char *c_make_get_msvc_compiler(CMakeArchitecture target_architecture);
C_MAKE_DEF void c_make_command_append_msvc_compiler_flags(CMakeCommand *command);
C_MAKE_DEF void c_make_command_append_msvc_linker_flags(CMakeCommand *command, CMakeArchitecture target_architecture);

C_MAKE_DEF bool c_make_find_android_ndk(CMakeSoftwarePackage *android_ndk);
C_MAKE_DEF bool c_make_find_android_sdk(CMakeAndroidSdk *android_sdk);
C_MAKE_DEF bool c_make_get_android_ndk(CMakeSoftwarePackage *android_ndk);
C_MAKE_DEF bool c_make_get_android_sdk(CMakeAndroidSdk *android_sdk);

C_MAKE_DEF const char *c_make_get_android_aapt(void);
C_MAKE_DEF const char *c_make_get_android_apksigner(void);
C_MAKE_DEF const char *c_make_get_android_d8(void);
C_MAKE_DEF const char *c_make_get_android_platform_jar(void);
C_MAKE_DEF const char *c_make_get_android_zipalign(void);

C_MAKE_DEF bool c_make_setup_android(bool logging);

C_MAKE_DEF const char *c_make_get_java_jar(void);
C_MAKE_DEF const char *c_make_get_java_jarsigner(void);
C_MAKE_DEF const char *c_make_get_java_javac(void);
C_MAKE_DEF const char *c_make_get_java_keytool(void);

C_MAKE_DEF bool c_make_setup_java(bool logging);

C_MAKE_DEF void c_make_config_set(const char *key, const char *value);
C_MAKE_DEF CMakeConfigValue c_make_config_get(const char *key);
C_MAKE_DEF void c_make_print_config(void);

C_MAKE_DEF bool c_make_needs_rebuild(const char *output_file, size_t input_file_count, const char **input_files);
C_MAKE_DEF bool c_make_needs_rebuild_single_source(const char *output_file, const char *input_file);

C_MAKE_DEF CMakeDirectory *c_make_directory_open(CMakeMemory *memory, const char *directory_name);
C_MAKE_DEF CMakeDirectoryEntry *c_make_directory_get_next_entry(CMakeMemory *memory, CMakeDirectory *directory);
C_MAKE_DEF void c_make_directory_close(CMakeDirectory *directory);

C_MAKE_DEF CMakeFileType c_make_get_file_type(const char *file_name);
C_MAKE_DEF bool c_make_file_exists(const char *file_name);
C_MAKE_DEF bool c_make_directory_exists(const char *directory_name);
C_MAKE_DEF bool c_make_create_directory(const char *directory_name);
C_MAKE_DEF bool c_make_create_directory_recursively(const char *directory_name);
C_MAKE_DEF bool c_make_read_entire_file(const char *file_name, CMakeString *content);
C_MAKE_DEF bool c_make_write_entire_file(const char *file_name, CMakeString content);
C_MAKE_DEF bool c_make_copy_file(const char *src_file, const char *dst_file);
C_MAKE_DEF bool c_make_rename_file(const char *old_file_name, const char *new_file_name);
C_MAKE_DEF bool c_make_delete_file(const char *file_name);
C_MAKE_DEF bool c_make_delete_directory(const char *directory_name);
C_MAKE_DEF bool c_make_delete_directory_recursively(const char *directory_name);

C_MAKE_DEF bool c_make_download_file(const char *target_file_name, const char *url);
C_MAKE_DEF bool c_make_extract_archive(const char *target_directory, const char *archive);
C_MAKE_DEF bool c_make_download_and_extract_archive(const char *target_directory, const char *archive, const char *url);

C_MAKE_DEF bool c_make_string_path_is_absolute(CMakeString path);
C_MAKE_DEF bool c_make_c_string_path_is_absolute(const char *path);
C_MAKE_DEF bool c_make_has_slash_or_backslash(const char *path);
C_MAKE_DEF CMakeString c_make_get_environment_variable(CMakeMemory *memory, const char *variable_name);
C_MAKE_DEF CMakeString c_make_get_current_working_directory(CMakeMemory *memory);
C_MAKE_DEF CMakeString c_make_get_real_path(CMakeMemory *memory, CMakeString path);
C_MAKE_DEF const char *c_make_find_program_with_memory(CMakeMemory *memory, const char *program_name);
C_MAKE_DEF const char *c_make_get_executable(const char *config_name, const char *fallback_executable);

C_MAKE_DEF CMakeString c_make_string_concat_va(CMakeMemory *memory, size_t count, ...);
C_MAKE_DEF CMakeString c_make_string_path_concat_va(CMakeMemory *memory, size_t count, ...);

C_MAKE_DEF char *c_make_c_string_concat_va(CMakeMemory *memory, size_t count, ...);
C_MAKE_DEF char *c_make_c_string_path_concat_va(CMakeMemory *memory, size_t count, ...);

C_MAKE_DEF CMakeProcessId c_make_command_run_with_options(CMakeCommand *command, CMakeRunOptions options);
C_MAKE_DEF bool c_make_process_wait(CMakeProcessId process_id);
C_MAKE_DEF bool c_make_process_wait_for_all(void);

C_MAKE_DEF void c_make_add_default_info(CMakeInfoArray *commands_info, CMakeInfoArray *configs_info);
C_MAKE_DEF void c_make_handle_default_commands(CMakeString command, size_t argument_count, CMakeString *arguments);

static inline bool
c_make_is_msvc_library_manager(const char *cmd)
{
    if (cmd)
    {
        CMakeString cmd_path = CMakeCString(cmd);
        CMakeString cmd_name = c_make_string_split_right_path_separator(&cmd_path);

        return c_make_strings_are_equal(cmd_name, CMakeStringLiteral("lib.exe"));
    }

    return false;
}

static inline bool
c_make_compiler_is_msvc(const char *compiler)
{
    if (compiler)
    {
        CMakeString compiler_path = CMakeCString(compiler);
        CMakeString compiler_name = c_make_string_split_right_path_separator(&compiler_path);

        return c_make_strings_are_equal(compiler_name, CMakeStringLiteral("cl.exe"));
    }

    return false;
}

static inline void
c_make_config_set_if_not_exists(const char *key, const char *value)
{
    if (!c_make_config_get(key).is_valid)
    {
        c_make_config_set(key, value);
    }
}

static inline bool
c_make_config_is_enabled(const char *key, bool fallback)
{
    bool result = fallback;
    CMakeConfigValue config_value = c_make_config_get(key);

    if (config_value.is_valid)
    {
        if (c_make_strings_are_equal(CMakeCString(config_value.val), CMakeStringLiteral("on")))
        {
            result = true;
        }
        else
        {
            result = false;
        }
    }

    return result;
}

#ifdef __cplusplus
}
#endif

#endif // __C_MAKE_INCLUDE__

#if defined(C_MAKE_IMPLEMENTATION)

static CMakeContext _c_make_context;

#include <stdio.h>
#include <assert.h>
#include <stdarg.h>
#include <stdlib.h>

#if C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS

#  include <time.h>
#  include <errno.h>
#  include <fcntl.h>
#  include <string.h>
#  include <unistd.h>
#  include <sys/stat.h>

#endif

#if !defined(c_make_malloc)
#  define c_make_malloc(a) malloc(a)
#endif

#if C_MAKE_PLATFORM_WINDOWS

#  if !defined(__MINGW32__)
#    pragma comment(lib, "ole32")
#    pragma comment(lib, "oleaut32")
#    pragma comment(lib, "advapi32")
#  endif

#  undef INTERFACE
#  define INTERFACE ISetupInstance

DECLARE_INTERFACE_(ISetupInstance, IUnknown)
{
    BEGIN_INTERFACE

    // IUnknown
    STDMETHOD  (QueryInterface)               (THIS_ REFIID, void **) PURE;
    STDMETHOD_ (ULONG, AddRef)                (THIS) PURE;
    STDMETHOD_ (ULONG, Release)               (THIS) PURE;

    // ISetupInstance
    STDMETHOD  (GetInstanceId)                (THIS_ BSTR *) PURE;
    STDMETHOD  (GetInstallDate)               (THIS_ LPFILETIME) PURE;
    STDMETHOD  (GetInstallationName)          (THIS_ BSTR *) PURE;
    STDMETHOD  (GetInstallationPath)          (THIS_ BSTR *) PURE;
    STDMETHOD  (GetInstallationVersion)       (THIS_ BSTR *) PURE;
    STDMETHOD  (GetDisplayName)               (THIS_ LCID, BSTR *) PURE;
    STDMETHOD  (GetDescription)               (THIS_ LCID, BSTR *) PURE;
    STDMETHOD  (ResolvePath)                  (THIS_ LPCOLESTR, BSTR *) PURE;

    END_INTERFACE
};

#  undef INTERFACE
#  define INTERFACE IEnumSetupInstances

DECLARE_INTERFACE_(IEnumSetupInstances, IUnknown)
{
    BEGIN_INTERFACE

    // IUnknown
    STDMETHOD  (QueryInterface)               (THIS_ REFIID, void **) PURE;
    STDMETHOD_ (ULONG, AddRef)                (THIS) PURE;
    STDMETHOD_ (ULONG, Release)               (THIS) PURE;

    // IEnumSetupInstances
    STDMETHOD  (Next)                         (THIS_ ULONG, ISetupInstance **, ULONG *) PURE;
    STDMETHOD  (Skip)                         (THIS_ ULONG) PURE;
    STDMETHOD  (Reset)                        (THIS) PURE;
    STDMETHOD  (Clone)                        (THIS_ IEnumSetupInstances **) PURE;

    END_INTERFACE
};

#  undef INTERFACE
#  define INTERFACE ISetupConfiguration

DECLARE_INTERFACE_(ISetupConfiguration, IUnknown)
{
    BEGIN_INTERFACE

    // IUnknown
    STDMETHOD  (QueryInterface)               (THIS_ REFIID, void **) PURE;
    STDMETHOD_ (ULONG, AddRef)                (THIS) PURE;
    STDMETHOD_ (ULONG, Release)               (THIS) PURE;

    // ISetupConfiguration
    STDMETHOD  (EnumInstances)                (THIS_ IEnumSetupInstances **) PURE;
    STDMETHOD  (GetInstanceForCurrentProcess) (THIS_ ISetupInstance **) PURE;
    STDMETHOD  (GetInstanceForPath)           (THIS_ LPCWSTR, ISetupInstance **) PURE;

    END_INTERFACE
};

static inline LPWSTR
c_make_c_string_utf8_to_utf16(CMakeMemory *memory, const char *utf8_str)
{
    size_t utf8_length = c_make_get_c_string_length(utf8_str);
    size_t utf16_size = 2 * (utf8_length + 1);
    LPWSTR utf16_str = (LPWSTR) c_make_memory_allocate(memory, utf16_size);
    MultiByteToWideChar(CP_UTF8, 0, utf8_str, -1, utf16_str, utf16_size);
    return utf16_str;
}

static inline const char *
c_make_c_string_utf16_to_utf8(CMakeMemory *memory, const wchar_t *utf16_string_data, DWORD utf16_string_char_count)
{
    char *utf8_string_data = 0;

    if (utf16_string_char_count > 0)
    {
        size_t utf8_string_count = 4 * utf16_string_char_count + 1;
        utf8_string_data = (char *) c_make_memory_allocate(memory, utf8_string_count);
        utf8_string_count = WideCharToMultiByte(CP_UTF8, 0, utf16_string_data, utf16_string_char_count,
                                                utf8_string_data, utf8_string_count, 0, 0);
        utf8_string_data[utf8_string_count] = 0;
    }

    return utf8_string_data;
}

static inline CMakeString
c_make_string_utf16_to_utf8(CMakeMemory *memory, const wchar_t *utf16_string_data, DWORD utf16_string_char_count)
{
    CMakeString utf8_string = CMakeStringEmpty;

    if (utf16_string_char_count > 0)
    {
        utf8_string.count = 4 * utf16_string_char_count;
        utf8_string.data  = (char *) c_make_memory_allocate(memory, utf8_string.count);
        utf8_string.count = WideCharToMultiByte(CP_UTF8, 0, utf16_string_data, utf16_string_char_count,
                                                utf8_string.data, utf8_string.count, 0, 0);
    }

    return utf8_string;
}

#endif

static inline CMakeString
c_make_path_concat(CMakeMemory *memory, size_t count, CMakeString *items)
{
    CMakeString result = CMakeStringEmpty;

    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(1, &memory);

    CMakeString *strings = (CMakeString *) c_make_memory_allocate(temp_memory.memory, count * sizeof(*strings));

    for (size_t i = 0; i < count; i += 1)
    {
        CMakeString str = items[i];

        if ((str.count > 0) && ((str.data[str.count - 1] == '\\') || (str.data[str.count - 1] == '/')))
        {
            str.count -= 1;
        }

        if (i > 0)
        {
            if ((str.count > 0) && ((str.data[0] == '\\') || (str.data[0] == '/')))
            {
                str.data += 1;
                str.count -= 1;
            }

            result.count += str.count + 1;
        }
        else
        {
            result.count += str.count;
        }

        strings[i] = str;
    }

    result.data = (char *) c_make_memory_allocate(memory, result.count + 1);
    char *dst = result.data;

    for (size_t i = 0; i < count; i += 1)
    {
        CMakeString str = strings[i];

        for (size_t j = 0; j < str.count; j += 1)
        {
            *dst++ = str.data[j];
        }

#if C_MAKE_PLATFORM_WINDOWS
        *dst++ = '\\';
#else
        *dst++ = '/';
#endif
    }

    result.data[result.count] = 0;

    c_make_end_temporary_memory(temp_memory);

    return result;
}

C_MAKE_DEF void
c_make_set_failed(bool failed)
{
    _c_make_context.did_fail = failed;
}

C_MAKE_DEF bool
c_make_get_failed(void)
{
    return _c_make_context.did_fail;
}

C_MAKE_DEF void
c_make_set_program_status(CMakeProgramState state)
{
#if C_MAKE_PLATFORM_WINDOWS
    (void) state;
#else
#  if C_MAKE_PLATFORM_LINUX
    int fileno(FILE *);
#  endif

    if (isatty(fileno(stderr)))
    {
        switch (state)
        {
            case CMakeProgramStateIdle:    fprintf(stderr, "\x1b]7501;state=idle:app=c_make\x1b\\");    break;
            case CMakeProgramStateWorking: fprintf(stderr, "\x1b]7501;state=working:app=c_make\x1b\\"); break;
            case CMakeProgramStateDone:    fprintf(stderr, "\x1b]7501;state=done:app=c_make\x1b\\");    break;
            case CMakeProgramStateBlocked: fprintf(stderr, "\x1b]7501;state=blocked:kind=question:app=c_make\x1b\\"); break;
            case CMakeProgramStateError:   fprintf(stderr, "\x1b]7501;state=error:app=c_make\x1b\\");   break;
            case CMakeProgramStateClear:   fprintf(stderr, "\x1b]7501;state=clear:app=c_make\x1b\\");   break;
        }

        fflush(stderr);
    }
#endif
}

C_MAKE_DEF void
c_make_log(CMakeLogLevel log_level, const char *format, ...)
{
    if (!_c_make_context.shell_initialized)
    {
#if C_MAKE_PLATFORM_WINDOWS
        SetConsoleOutputCP(CP_UTF8);

        HANDLE std_error = GetStdHandle(STD_ERROR_HANDLE);
        DWORD mode = 0;

        if (GetConsoleMode(std_error, &mode) && SetConsoleMode(std_error, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING ))
#else
#  if C_MAKE_PLATFORM_LINUX
        int fileno(FILE *);
#  endif

        if (isatty(fileno(stderr)))
#endif
        {
            _c_make_context.reset                = "\x1b[0m";
            _c_make_context.color_black          = "\x1b[30m";
            _c_make_context.color_red            = "\x1b[31m";
            _c_make_context.color_green          = "\x1b[32m";
            _c_make_context.color_yellow         = "\x1b[33m";
            _c_make_context.color_blue           = "\x1b[34m";
            _c_make_context.color_magenta        = "\x1b[35m";
            _c_make_context.color_cyan           = "\x1b[36m";
            _c_make_context.color_white          = "\x1b[37m";
            _c_make_context.color_bright_black   = "\x1b[1;30m";
            _c_make_context.color_bright_red     = "\x1b[1;31m";
            _c_make_context.color_bright_green   = "\x1b[1;32m";
            _c_make_context.color_bright_yellow  = "\x1b[1;33m";
            _c_make_context.color_bright_blue    = "\x1b[1;34m";
            _c_make_context.color_bright_magenta = "\x1b[1;35m";
            _c_make_context.color_bright_cyan    = "\x1b[1;36m";
            _c_make_context.color_bright_white   = "\x1b[1;37m";
        }
        else
        {
            _c_make_context.reset                = "";
            _c_make_context.color_black          = "";
            _c_make_context.color_red            = "";
            _c_make_context.color_green          = "";
            _c_make_context.color_yellow         = "";
            _c_make_context.color_blue           = "";
            _c_make_context.color_magenta        = "";
            _c_make_context.color_cyan           = "";
            _c_make_context.color_white          = "";
            _c_make_context.color_bright_black   = "";
            _c_make_context.color_bright_red     = "";
            _c_make_context.color_bright_green   = "";
            _c_make_context.color_bright_yellow  = "";
            _c_make_context.color_bright_blue    = "";
            _c_make_context.color_bright_magenta = "";
            _c_make_context.color_bright_cyan    = "";
            _c_make_context.color_bright_white   = "";
        }

        _c_make_context.shell_initialized = true;
    }

    switch (log_level)
    {
        case CMakeLogLevelRaw:
        {
        } break;

        case CMakeLogLevelInfo:
        {
            fprintf(stderr, "%s-- ", _c_make_context.color_bright_white);
        } break;

        case CMakeLogLevelWarning:
        {
            fprintf(stderr, "%s-- %swarning: ",
                    _c_make_context.color_bright_white,
                    _c_make_context.color_bright_yellow);
        } break;

        case CMakeLogLevelError:
        {
            fprintf(stderr, "%s-- %serror: ",
                    _c_make_context.color_bright_white,
                    _c_make_context.color_bright_red);
        } break;
    }

    va_list args;
    va_start(args, format);
    vfprintf(stderr, format, args);
    fprintf(stderr, "%s", _c_make_context.reset);
    fflush(stderr);
    va_end(args);
}

C_MAKE_DEF CMakeString
c_make_string_formated_with_memory(CMakeMemory *memory, const char *format, ...)
{
    va_list args;
    va_start(args, format);

    int ret = vsnprintf(0, 0, format, args);

    va_end(args);

    assert(ret >= 0);

    CMakeString result;
    result.count = ret;
    result.data = (char *) c_make_memory_allocate(memory, result.count + 1);

    va_start(args, format);

    vsnprintf(result.data, result.count + 1, format, args);

    va_end(args);

    return result;
}

C_MAKE_DEF const char *
c_make_c_string_formated_with_memory(CMakeMemory *memory, const char *format, ...)
{
    va_list args;
    va_start(args, format);

    int ret = vsnprintf(0, 0, format, args);

    va_end(args);

    assert(ret >= 0);

    char *result = (char *) c_make_memory_allocate(memory, ret + 1);

    va_start(args, format);

    vsnprintf(result, ret + 1, format, args);

    va_end(args);

    return result;
}

C_MAKE_DEF void *
c_make_memory_allocate(CMakeMemory *memory, size_t size)
{
    size = (size + 15) & ~15;

    if (memory->allocated == 0)
    {
        memory->used = 0;
        memory->allocated = 16 * 1024 * 1024;
        memory->base = c_make_malloc(memory->allocated);
    }

    void *result = 0;

    if ((memory->used + size) <= memory->allocated)
    {
        result = (unsigned char *) memory->base + memory->used;
        memory->used += size;
    }

    return result;
}

C_MAKE_DEF void *
c_make_memory_reallocate(CMakeMemory *memory, void *old_ptr, size_t old_size, size_t new_size)
{
    assert(new_size > old_size);

    old_size = (old_size + 15) & ~15;
    new_size = (new_size + 15) & ~15;

    void *end_ptr  = (unsigned char *) old_ptr + old_size;
    void *next_ptr = (unsigned char *) memory->base + memory->used;

    void *result = 0;

    if (!old_ptr || (end_ptr != next_ptr))
    {
        result = c_make_memory_allocate(memory, new_size);

        if (old_ptr && result)
        {
            // TODO: take advantage of the fact that old_size is a multiple of 16
            unsigned char *src = (unsigned char *) old_ptr;
            unsigned char *dst = (unsigned char *) result;

            while (old_size--)
            {
                *dst++ = *src++;
            }
        }
    }
    else
    {
        size_t size = new_size - old_size;

        if ((memory->used + size) <= memory->allocated)
        {
            result = old_ptr;
            memory->used += size;
        }
    }

    return result;
}

C_MAKE_DEF size_t
c_make_memory_get_used(CMakeMemory *memory)
{
    return memory->used;
}

C_MAKE_DEF void
c_make_memory_set_used(CMakeMemory *memory, size_t used)
{
    assert(used <= memory->used);
    assert(!(used & 15));

    memory->used = used;
}

C_MAKE_DEF void *
c_make_allocate(size_t size)
{
    return c_make_memory_allocate(&_c_make_context.public_memory, size);
}

C_MAKE_DEF size_t
c_make_memory_save(void)
{
    return c_make_memory_get_used(&_c_make_context.public_memory);
}

C_MAKE_DEF void
c_make_memory_restore(size_t saved)
{
    c_make_memory_set_used(&_c_make_context.public_memory, saved);
}

C_MAKE_DEF CMakeTemporaryMemory
c_make_begin_temporary_memory(size_t conflict_count, CMakeMemory **conflicts)
{
    CMakeTemporaryMemory result = { 0, 0 };
    CMakeMemory *temp_memory = 0;

    for (size_t i = 0; i < CMakeArrayCount(_c_make_context.temporary_memories); i += 1)
    {
        CMakeMemory *memory = _c_make_context.temporary_memories + i;
        bool has_conflict = false;

        for (size_t j = 0; j < conflict_count; j += 1)
        {
            if (memory == conflicts[j])
            {
                has_conflict = true;
                break;
            }
        }

        if (!has_conflict)
        {
            temp_memory = memory;
            break;
        }
    }

    if (temp_memory)
    {
        result.memory = temp_memory;
        result.used = c_make_memory_get_used(temp_memory);
    }

    return result;
}

C_MAKE_DEF void
c_make_end_temporary_memory(CMakeTemporaryMemory temp_memory)
{
    assert(temp_memory.memory);

    c_make_memory_set_used(temp_memory.memory, temp_memory.used);
}

static void
__c_make_string_array_append(CMakeStringArray *array, CMakeString str)
{
    if (array->count == array->allocated)
    {
        size_t old_count = array->allocated;
        array->allocated += 8;
        array->items =
            (CMakeString *) c_make_memory_reallocate(array->memory, array->items,
                                                     old_count * sizeof(*array->items),
                                                     array->allocated * sizeof(*array->items));
    }

    array->items[array->count] = str;
    array->count += 1;
}

C_MAKE_DEF void
c_make_add_info(CMakeInfoArray *info_array, CMakeString name, CMakeString desc)
{
    if (info_array->count == info_array->allocated)
    {
        size_t old_count = info_array->allocated;
        info_array->allocated += 8;
        info_array->items =
            (CMakeInfo *) c_make_memory_reallocate(info_array->memory, info_array->items,
                                                   old_count * sizeof(*info_array->items),
                                                   info_array->allocated * sizeof(*info_array->items));
    }

    CMakeInfo *info = info_array->items + info_array->count;
    info_array->count += 1;

    info->name = name;
    info->desc = desc;
}

C_MAKE_DEF void
c_make_command_append_va(CMakeCommand *command, size_t count, ...)
{
    if ((command->count + count) > command->allocated)
    {
        size_t grow = 16;

        if (count > grow)
        {
            grow = count;
        }

        size_t old_count = command->allocated;
        command->allocated += grow;
        command->items = (const char **) c_make_memory_reallocate(&_c_make_context.public_memory,
                                                                  (void *) command->items,
                                                                  old_count * sizeof(const char *),
                                                                  command->allocated * sizeof(const char *));
    }

    va_list args;
    va_start(args, count);

    for (size_t i = 0; i < count; i += 1)
    {
        command->items[command->count] = va_arg(args, const char *);
        command->count += 1;
    }

    va_end(args);
}

C_MAKE_DEF void
c_make_command_append_slice(CMakeCommand *command, size_t count, const char **items)
{
    if ((command->count + count) > command->allocated)
    {
        size_t grow = 16;

        if (count > grow)
        {
            grow = count;
        }

        size_t old_count = command->allocated;
        command->allocated += grow;
        command->items = (const char **) c_make_memory_reallocate(&_c_make_context.public_memory,
                                                                  (void *) command->items,
                                                                  old_count * sizeof(const char *),
                                                                  command->allocated * sizeof(const char *));
    }

    for (size_t i = 0; i < count; i += 1)
    {
        command->items[command->count] = items[i];
        command->count += 1;
    }
}

C_MAKE_DEF void
c_make_command_append_command_line(CMakeCommand *command, const char *str)
{
    if (str)
    {
        while (*str)
        {
            while (*str == ' ') str += 1;

            const char *start = str;
            while (*str && (*str != ' ')) str += 1;
            size_t length = str - start;

            if (length)
            {
                char *c_str = (char *) c_make_memory_allocate(&_c_make_context.public_memory, length + 1);
                char *dst = c_str;
                const char *src = start;

                for (size_t i = 0; i < length; i += 1)
                {
                    *dst++ = *src++;
                }

                *dst = 0;

                c_make_command_append_slice(command, 1, (const char **) &c_str);
            }
        }
    }
}

C_MAKE_DEF void
c_make_command_append_output_object(CMakeCommand *command, const char *output_path, CMakePlatform platform)
{
    if ((command->count > 0) && command->items[0])
    {
        const char *compiler = command->items[0];

        if (c_make_compiler_is_msvc(compiler))
        {
            c_make_command_append(command, c_make_c_string_concat("-Fo", output_path, ".obj"));
        }
        else
        {
            if (platform == CMakePlatformWindows)
            {
                c_make_command_append(command, "-o", c_make_c_string_concat(output_path, ".obj"));
            }
            else
            {
                c_make_command_append(command, "-o", c_make_c_string_concat(output_path, ".o"));
            }
        }
    }
    else
    {
        c_make_log(CMakeLogLevelWarning, "%s: you need to append a c/c++ compiler command as the first argument\n", __func__);
    }
}

C_MAKE_DEF void
c_make_command_append_output_executable(CMakeCommand *command, const char *output_path, CMakePlatform platform)
{
    if ((command->count > 0) && command->items[0])
    {
        const char *compiler = command->items[0];

        const char *arguments[2];

        if (c_make_compiler_is_msvc(compiler))
        {
            arguments[0] = c_make_c_string_concat("-Fe", output_path, ".exe");
            arguments[1] = c_make_c_string_concat("-Fo", output_path, ".obj");
        }
        else
        {
            arguments[0] = "-o";
            arguments[1] = output_path;

            if (platform == CMakePlatformWindows)
            {
                arguments[1] = c_make_c_string_concat(output_path, ".exe");
            }
            else if (platform == CMakePlatformWeb)
            {
                arguments[1] = c_make_c_string_concat(output_path, ".wasm");
            }
        }

        c_make_command_append_slice(command, CMakeArrayCount(arguments), arguments);
    }
    else
    {
        c_make_log(CMakeLogLevelWarning, "%s: you need to append a c/c++ compiler command as the first argument\n", __func__);
    }
}

C_MAKE_DEF void
c_make_command_append_output_shared_library(CMakeCommand *command, const char *output_path, CMakePlatform platform)
{
    if ((command->count > 0) && command->items[0])
    {
        const char *compiler = command->items[0];

        const char *arguments[2];

        if (c_make_compiler_is_msvc(compiler))
        {
            arguments[0] = c_make_c_string_concat("-Fe", output_path, ".dll");
            arguments[1] = c_make_c_string_concat("-Fo", output_path, ".obj");
        }
        else
        {
            arguments[0] = "-o";

            if (platform == CMakePlatformWindows)
            {
                arguments[1] = c_make_c_string_concat(output_path, ".dll");
            }
            else
            {
                CMakeString path = CMakeCString(output_path);
                CMakeString filename = c_make_string_split_right_path_separator(&path);

                CMakeString full_path = c_make_string_path_concat(path, c_make_string_concat(CMakeStringLiteral("lib"), filename, CMakeStringLiteral(".so")));

                arguments[1] = full_path.data;
            }
        }

        c_make_command_append_slice(command, CMakeArrayCount(arguments), arguments);
    }
    else
    {
        c_make_log(CMakeLogLevelWarning, "%s: you need to append a c/c++ compiler command as the first argument\n", __func__);
    }
}

C_MAKE_DEF void
c_make_command_append_input_static_library(CMakeCommand *command, const char *input_path, CMakePlatform platform)
{
    if ((command->count > 0) && command->items[0])
    {
        CMakeString path = CMakeCString(input_path);
        CMakeString name = c_make_string_split_right_path_separator(&path);

        const char *full_path;

        if (platform == CMakePlatformWindows)
        {
            full_path = c_make_string_path_concat(path, c_make_string_concat(name, CMakeStringLiteral(".lib"))).data;
        }
        else
        {
            full_path = c_make_string_path_concat(path, c_make_string_concat(CMakeStringLiteral("lib"), name, CMakeStringLiteral(".a"))).data;
        }

        c_make_command_append(command, full_path);
    }
    else
    {
        c_make_log(CMakeLogLevelWarning, "%s: you need to append a c/c++ compiler command as the first argument\n", __func__);
    }
}

C_MAKE_DEF void
c_make_command_append_default_compiler_flags(CMakeCommand *command, CMakeBuildType build_type)
{
    if ((command->count > 0) && command->items[0])
    {
        const char *compiler = command->items[0];

        if (c_make_compiler_is_msvc(compiler))
        {
            c_make_command_append_msvc_compiler_flags(command);
            c_make_command_append(command, "-nologo");

            switch (build_type)
            {
                case CMakeBuildTypeDebug:
                {
                    c_make_command_append(command, "-Od", "-Z7");
                } break;

                case CMakeBuildTypeRelDebug:
                {
                    c_make_command_append(command, "-O2", "-Z7");
                } break;

                case CMakeBuildTypeRelease:
                {
                    c_make_command_append(command, "-O2", "-DNDEBUG");
                } break;
            }
        }
        else
        {
            switch (build_type)
            {
                case CMakeBuildTypeDebug:
                {
                    c_make_command_append(command, "-g");
                } break;

                case CMakeBuildTypeRelDebug:
                {
                    c_make_command_append(command, "-O2", "-g");
                } break;

                case CMakeBuildTypeRelease:
                {
                    c_make_command_append(command, "-O2", "-DNDEBUG");
                } break;
            }
        }
    }
    else
    {
        c_make_log(CMakeLogLevelWarning, "%s: you need to append a c/c++ compiler command as the first argument\n", __func__);
    }
}

C_MAKE_DEF void
c_make_command_append_default_linker_flags(CMakeCommand *command, CMakeArchitecture architecture)
{
    if ((command->count > 0) && command->items[0])
    {
        const char *compiler = command->items[0];

        if (c_make_compiler_is_msvc(compiler))
        {
            c_make_command_append(command, "-link");
            c_make_command_append_msvc_linker_flags(command, architecture);
        }
    }
    else
    {
        c_make_log(CMakeLogLevelWarning, "%s: you need to append a c/c++ compiler command as the first argument\n", __func__);
    }
}

C_MAKE_DEF CMakeString
c_make_command_to_string(CMakeMemory *memory, CMakeCommand command)
{
    CMakeString result = CMakeStringEmpty;

    for (size_t i = 0; i < command.count; i += 1)
    {
        const char *str = command.items[i];
        if (str)
        {
            result.count += c_make_get_c_string_length(str) + 3;
        }
        else
        {
            result.count += sizeof("(nil)");
        }
    }

    if (result.count > 0)
    {
        result.data = (char *) c_make_memory_allocate(memory, result.count);
        char *dst = result.data;

        for (size_t i = 0; i < command.count; i += 1)
        {
            bool needs_escaping = false;
            const char *str = command.items[i];

            if (str)
            {
                while (*str)
                {
#if C_MAKE_PLATFORM_WINDOWS
                    if ((*str == ',') || (*str == ';') || (*str == '=') || (*str == ' ') || (*str == '\t'))
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
                    if ((*str == ' ') || (*str == '\t') || (*str == '\n'))
#endif
                    {
                        needs_escaping = true;
                        break;
                    }

                    str += 1;
                }

                if (needs_escaping)
                {
                    *dst++ = '"';

                    const char *src = command.items[i];
                    while (*src) *dst++ = *src++;

                    *dst++ = '"';
                }
                else
                {
                    const char *src = command.items[i];
                    while (*src) *dst++ = *src++;

                    result.count -= 2;
                }
            }
            else
            {
                const char *src = "(nil)";
                while (*src) *dst++ = *src++;
            }

            *dst++ = ' ';
        }

        result.count -= 1;
    }

    return result;
}

C_MAKE_DEF bool
c_make_strings_are_equal(CMakeString a, CMakeString b)
{
    if (a.count != b.count)
    {
        return false;
    }

    for (size_t i = 0; i < a.count; i += 1)
    {
        if (a.data[i] != b.data[i])
        {
            return false;
        }
    }

    return true;
}

C_MAKE_DEF void
c_make_string_advance(CMakeString *str, size_t count)
{
    if (count > str->count)
    {
        count = str->count;
    }

    str->count -= count;
    str->data  += count;
}

C_MAKE_DEF bool
c_make_string_ends_with(CMakeString str, CMakeString suffix)
{
    if (str.count < suffix.count)
    {
        return false;
    }

    return c_make_strings_are_equal(CMakeStringMake(str.data + (str.count - suffix.count), suffix.count), suffix);
}

C_MAKE_DEF bool
c_make_string_starts_with(CMakeString str, CMakeString prefix)
{
    if (str.count < prefix.count)
    {
        return false;
    }

    return c_make_strings_are_equal(CMakeStringMake(str.data, prefix.count), prefix);
}

C_MAKE_DEF CMakeString
c_make_copy_string(CMakeMemory *memory, CMakeString str)
{
    CMakeString result;
    result.count = str.count;
    result.data = (char *) c_make_memory_allocate(memory, str.count + 1);

    for (size_t i = 0; i < str.count; i += 1)
    {
        result.data[i] = str.data[i];
    }

    result.data[result.count] = 0;

    return result;
}

C_MAKE_DEF CMakeString
c_make_string_split_left(CMakeString *str, char c)
{
    CMakeString result = *str;

    while (str->count)
    {
        if (str->data[0] == c)
        {
            break;
        }

        str->count -= 1;
        str->data += 1;
    }

    if (str->count)
    {
        result.count = str->data - result.data;
        str->count -= 1;
        str->data += 1;
    }

    return result;
}

C_MAKE_DEF CMakeString
c_make_string_split_right(CMakeString *str, char c)
{
    CMakeString result = *str;

    while (str->count)
    {
        if (str->data[str->count - 1] == c)
        {
            break;
        }

        str->count -= 1;
    }

    if (str->count)
    {
        result.count -= str->count;
        result.data += str->count;
        str->count -= 1;
    }

    return result;
}

C_MAKE_DEF CMakeString
c_make_string_split_right_path_separator(CMakeString *str)
{
    CMakeString result = *str;

    while (str->count)
    {
        if ((str->data[str->count - 1] == '/') ||
            (str->data[str->count - 1] == '\\'))
        {
            break;
        }

        str->count -= 1;
    }

    if (str->count)
    {
        result.count -= str->count;
        result.data += str->count;
        str->count -= 1;
    }

    return result;
}

C_MAKE_DEF CMakeString
c_make_string_trim(CMakeString str)
{
    return c_make_string_trim_characters(str, CMakeStringLiteral(" \t\r\n"));
}

static bool
__c_make_string_contains_character(CMakeString str, char c)
{
    for (size_t i = 0; i < str.count; i += 1)
    {
        if (str.data[i] == c)
        {
            return true;
        }
    }

    return false;
}

C_MAKE_DEF CMakeString
c_make_string_trim_characters(CMakeString str, CMakeString chars)
{
    while (str.count && __c_make_string_contains_character(chars, str.data[str.count - 1]))
    {
        str.count -= 1;
    }

    while (str.count && __c_make_string_contains_character(chars, str.data[0]))
    {
        str.count -= 1;
        str.data += 1;
    }

    return str;
}

C_MAKE_DEF size_t
c_make_string_find(CMakeString str, CMakeString pattern)
{
    if (pattern.count > str.count)
    {
        return str.count;
    }

    size_t count = str.count - pattern.count;

    CMakeString slice;
    slice.count = pattern.count;

    for (size_t index = 0; index < count; index += 1)
    {
        slice.data = str.data + index;

        if (c_make_strings_are_equal(slice, pattern))
        {
            return index;
        }
    }

    return str.count;
}

C_MAKE_DEF CMakeString
c_make_string_replace_all_with_memory(CMakeMemory *memory, CMakeString str, CMakeString pattern, CMakeString replace)
{
    CMakeString result = CMakeStringEmpty;

    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(1, &memory);

    CMakeStringArray parts = { 0, 0, 0, temp_memory.memory };

    size_t index = c_make_string_find(str, pattern);

    while (index < str.count)
    {
        __c_make_string_array_append(&parts, CMakeStringMake(str.data, index));

        size_t tail_start = index + pattern.count;

        str.data  += tail_start;
        str.count -= tail_start;

        result.count += index + replace.count;

        index = c_make_string_find(str, pattern);
    }

    result.count += str.count;
    result.data = (char *) c_make_memory_allocate(memory, result.count);
    char *dst = result.data;

    for (size_t i = 0; i < parts.count; i += 1)
    {
        for (size_t j = 0; j < parts.items[i].count; j += 1)
        {
            *dst++ = parts.items[i].data[j];
        }

        for (size_t j = 0; j < replace.count; j += 1)
        {
            *dst++ = replace.data[j];
        }
    }

    for (size_t j = 0; j < str.count; j += 1)
    {
        *dst++ = str.data[j];
    }

    c_make_end_temporary_memory(temp_memory);

    return result;
}

C_MAKE_DEF char *
c_make_string_to_c_string_with_memory(CMakeMemory *memory, CMakeString str)
{
    char *result = (char *) c_make_memory_allocate(memory, str.count + 1);

    for (size_t i = 0; i < str.count; i += 1)
    {
        result[i] = str.data[i];
    }

    result[str.count] = 0;

    return result;
}

C_MAKE_DEF bool
c_make_parse_integer(CMakeString *str, int *value)
{
    int val = 0;
    size_t index = 0;
    bool has_sign = false;

    if ((index < str->count) && (str->data[index] == '-'))
    {
        has_sign = true;
        index += 1;
    }

    if ((index >= str->count) || (str->data[index] < '0') || (str->data[index] > '9'))
    {
        return false;
    }

    while ((index < str->count) && (str->data[index] >= '0') && (str->data[index] <= '9'))
    {
        int digit = str->data[index] - '0';
        val = 10 * val + digit;
        index += 1;
    }

    if (has_sign)
    {
        val = -val;
    }

    *value = val;
    str->count -= index;
    str->data += index;

    return true;
}

C_MAKE_DEF bool
c_make_parse_version(CMakeString *str, CMakeVersion *version)
{
    CMakeString at = *str;

    version->major = 0;
    version->minor = 0;
    version->patch = 0;
    version->build = 0;

    int major, minor, patch, build;

    if (!c_make_parse_integer(&at, &major) || (major < 0))
    {
        return false;
    }

    version->major = (unsigned int) major;

    if (c_make_string_starts_with(at, CMakeStringLiteral(".")))
    {
        at.count -= 1;
        at.data  += 1;

        if (!c_make_parse_integer(&at, &minor) || (minor < 0))
        {
            return false;
        }

        version->minor = (unsigned int) minor;

        if (c_make_string_starts_with(at, CMakeStringLiteral(".")))
        {
            at.count -= 1;
            at.data  += 1;

            if (!c_make_parse_integer(&at, &patch) || (patch < 0))
            {
                return false;
            }

            version->patch = (unsigned int) patch;

            if (c_make_string_starts_with(at, CMakeStringLiteral(".")))
            {
                at.count -= 1;
                at.data  += 1;

                if (!c_make_parse_integer(&at, &build) || (build < 0))
                {
                    return false;
                }

                version->build = (unsigned int) build;
            }
        }
    }

    *str = at;

    return true;
}

C_MAKE_DEF bool
c_make_version_is_equal(CMakeVersion a, CMakeVersion b)
{
    return ((a.major == b.major) &&
            (a.minor == b.minor) &&
            (a.patch == b.patch) &&
            (a.build == b.build));
}

C_MAKE_DEF bool
c_make_version_is_greater(CMakeVersion a, CMakeVersion b)
{
    return ((a.major > b.major) ||
            ((a.major == b.major) && ((a.minor > b.minor) ||
                                      ((a.minor == b.minor) && ((a.patch > b.patch) ||
                                                                ((a.patch == b.patch) && (a.build > b.build)))))));
}

C_MAKE_DEF bool
c_make_version_is_greater_or_equal(CMakeVersion a, CMakeVersion b)
{
    return ((a.major >= b.major) &&
            (a.minor >= b.minor) &&
            (a.patch >= b.patch) &&
            (a.build >= b.build));
}

C_MAKE_DEF CMakePlatform
c_make_get_target_platform(void)
{
    return _c_make_context.target_platform;
}

C_MAKE_DEF CMakeArchitecture
c_make_get_target_architecture(void)
{
    return _c_make_context.target_architecture;
}

C_MAKE_DEF CMakeBuildType
c_make_get_build_type(void)
{
    return _c_make_context.build_type;
}

C_MAKE_DEF const char *
c_make_get_build_path(void)
{
    return _c_make_context.build_path;
}

C_MAKE_DEF const char *
c_make_get_source_path(void)
{
    return _c_make_context.source_path;
}

C_MAKE_DEF const char *
c_make_get_install_prefix(void)
{
    const char *result = 0;

    CMakeConfigValue value = c_make_config_get("install_prefix");

    if (value.is_valid)
    {
        result = value.val;
    }
    else
    {
        // TODO: something else for windows
        result = "/usr/local";
    }

    return result;
}

C_MAKE_DEF const char *
c_make_get_host_ar(void)
{
    const char *result = 0;
    CMakeConfigValue value = c_make_config_get("host_ar");

    if (value.is_valid)
    {
        result = value.val;
    }
    else
    {
#if C_MAKE_PLATFORM_WINDOWS
        result = "lib.exe";
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_LINUX
        result = "ar";
#elif C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_MACOS
        result = "ar";
#elif C_MAKE_PLATFORM_WEB
        result = "ar";
#endif
    }

    if (!c_make_has_slash_or_backslash(result))
    {
        result = c_make_find_program(result);
    }

    return result;
}

C_MAKE_DEF const char *
c_make_get_target_ar(void)
{
    const char *result = 0;
    CMakeConfigValue value = c_make_config_get("target_ar");

    if (value.is_valid)
    {
        result = value.val;

        if (!c_make_has_slash_or_backslash(result))
        {
            result = c_make_find_program(result);
        }
    }
    else
    {
        result = c_make_get_host_ar();
    }

    return result;
}

C_MAKE_DEF const char *
c_make_get_host_c_compiler(void)
{
    const char *result = 0;
    CMakeConfigValue value = c_make_config_get("host_c_compiler");

    if (value.is_valid)
    {
        result = value.val;
    }
    else
    {
#if C_MAKE_PLATFORM_WINDOWS
        result = "cl.exe";
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_LINUX
        result = "cc";
#elif C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_MACOS
        result = "clang";
#elif C_MAKE_PLATFORM_WEB
        result = "clang";
#endif
    }

    if (!c_make_has_slash_or_backslash(result))
    {
        result = c_make_find_program(result);
    }

    return result;
}

C_MAKE_DEF const char *
c_make_get_target_c_compiler(void)
{
    const char *result = 0;
    CMakeConfigValue value = c_make_config_get("target_c_compiler");

    if (value.is_valid)
    {
        result = value.val;

        if (!c_make_has_slash_or_backslash(result))
        {
            result = c_make_find_program(result);
        }
    }
    else
    {
        result = c_make_get_host_c_compiler();
    }

    return result;
}

C_MAKE_DEF const char *
c_make_get_target_c_flags(void)
{
    const char *result = 0;
    CMakeConfigValue value = c_make_config_get("target_c_flags");

    if (value.is_valid)
    {
        result = value.val;
    }

    return result;
}

C_MAKE_DEF const char *
c_make_get_host_cpp_compiler(void)
{
    const char *result = 0;
    CMakeConfigValue value = c_make_config_get("host_cpp_compiler");

    if (value.is_valid)
    {
        result = value.val;
    }
    else
    {
#if C_MAKE_PLATFORM_WINDOWS
        result = "cl.exe";
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_LINUX
        result = "c++";
#elif C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_MACOS
        result = "clang++";
#elif C_MAKE_PLATFORM_WEB
        result = "clang++";
#endif
    }

    if (!c_make_has_slash_or_backslash(result))
    {
        result = c_make_find_program(result);
    }

    return result;
}

C_MAKE_DEF const char *
c_make_get_target_cpp_compiler(void)
{
    const char *result = 0;
    CMakeConfigValue value = c_make_config_get("target_cpp_compiler");

    if (value.is_valid)
    {
        result = value.val;

        if (!c_make_has_slash_or_backslash(result))
        {
            result = c_make_find_program(result);
        }
    }
    else
    {
        result = c_make_get_host_cpp_compiler();
    }

    return result;
}

C_MAKE_DEF const char *
c_make_get_target_cpp_flags(void)
{
    const char *result = 0;
    CMakeConfigValue value = c_make_config_get("target_cpp_flags");

    if (value.is_valid)
    {
        result = value.val;
    }

    return result;
}

C_MAKE_DEF const char *
c_make_get_pkg_config(void)
{
#if C_MAKE_PLATFORM_LINUX
    return c_make_get_executable("pkg_config_executable", "pkg-config");
#else
    c_make_log(CMakeLogLevelWarning, "[get_pkg_config] pkg-config is not a thing on this platform\n");
    return 0;
#endif
}

C_MAKE_DEF bool
c_make_pkg_config_find_package(const char *name)
{
    if (!name)
    {
        return false;
    }

    const char *pkg_config = c_make_get_pkg_config();

    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    const char *key_found = c_make_c_string_concat_with_memory(temp_memory.memory, name, "_found");
    const char *key_compiler_flags = c_make_c_string_concat_with_memory(temp_memory.memory, name, "_compiler_flags");
    const char *key_linker_flags = c_make_c_string_concat_with_memory(temp_memory.memory, name, "_linker_flags");

    bool result = false;

    if (pkg_config && !c_make_config_is_enabled(key_found, false))
    {
        CMakeString pkg_config_stdout;

        bool did_fail = _c_make_context.did_fail;

        CMakeCommand command = CMakeCommandInit;
        c_make_command_append(&command, pkg_config, "--cflags", name);

        if (c_make_process_wait(c_make_command_run(&command, false, 0, &pkg_config_stdout, 0, temp_memory.memory)))
        {
            CMakeString compiler_flags = c_make_string_trim(c_make_string_split_left(&pkg_config_stdout, '\n'));
            c_make_config_set(key_compiler_flags, c_make_string_to_c_string_with_memory(temp_memory.memory, compiler_flags));
            result = true;
        }

        c_make_command_append(&command, pkg_config, "--libs", name);

        if (c_make_process_wait(c_make_command_run(&command, false, 0, &pkg_config_stdout, 0, temp_memory.memory)))
        {
            CMakeString linker_flags = c_make_string_trim(c_make_string_split_left(&pkg_config_stdout, '\n'));
            c_make_config_set(key_linker_flags, c_make_string_to_c_string_with_memory(temp_memory.memory, linker_flags));
            result = true;
        }

        _c_make_context.did_fail = did_fail;

        if (result)
        {
            c_make_config_set(key_found, "on");
        }
    }

    c_make_config_set_if_not_exists(key_found, "off");
    c_make_config_set_if_not_exists(key_compiler_flags, "");
    c_make_config_set_if_not_exists(key_linker_flags, "");

    c_make_end_temporary_memory(temp_memory);

    return result;
}

C_MAKE_DEF bool
c_make_find_package(const char *name, const char *directory, CMakeString prefix, CMakeSoftwarePackage *software_package)
{
    if (c_make_get_package(name, software_package))
    {
        return true;
    }

    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    const char *best_version_str = 0;
    const char *best_directory_name = 0;
    CMakeVersion best_version = { 0, 0, 0, 0 };

    CMakeDirectory *dir = c_make_directory_open(temp_memory.memory, directory);

    if (dir)
    {
        CMakeDirectoryEntry *entry;

        while ((entry = c_make_directory_get_next_entry(temp_memory.memory, dir)))
        {
            CMakeString name = entry->name;

            if (!c_make_string_starts_with(name, prefix))
            {
                continue;
            }

            name.count -= prefix.count;
            name.data  += prefix.count;

            CMakeString version_str = name;

            CMakeVersion version;

            if (c_make_parse_version(&name, &version) && (name.count == 0) &&
                c_make_version_is_greater(version, best_version))
            {
                best_version = version;
                best_version_str = c_make_string_to_c_string_with_memory(temp_memory.memory, version_str);
                best_directory_name = c_make_string_to_c_string_with_memory(temp_memory.memory, entry->name);
            }
        }

        c_make_directory_close(dir);
    }

    if (!best_directory_name)
    {
        c_make_end_temporary_memory(temp_memory);
        return false;
    }

    software_package->root_path = c_make_c_string_path_concat_with_memory(&_c_make_context.public_memory, directory, best_directory_name);
    software_package->version = best_version;

    const char *key_root_path = c_make_c_string_concat_with_memory(temp_memory.memory, name, "_root_path");
    const char *key_version = c_make_c_string_concat_with_memory(temp_memory.memory, name, "_version");

    c_make_config_set(key_root_path, software_package->root_path);
    c_make_config_set(key_version, best_version_str);

    c_make_end_temporary_memory(temp_memory);

    return true;
}

C_MAKE_DEF bool
c_make_get_package(const char *name, CMakeSoftwarePackage *software_package)
{
    CMakeString name_str = CMakeCString(name);

    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    CMakeString key_root_path = c_make_string_concat_with_memory(temp_memory.memory, name_str, CMakeStringLiteral("_root_path"));
    CMakeString key_version = c_make_string_concat_with_memory(temp_memory.memory, name_str, CMakeStringLiteral("_version"));

    CMakeString *value_root_path = 0;
    CMakeString *value_version = 0;

    for (size_t i = 0; i < _c_make_context.config.count; i += 1)
    {
        CMakeConfigEntry *config_entry = _c_make_context.config.items + i;

        if (c_make_strings_are_equal(config_entry->key, key_root_path))
        {
            value_root_path = &config_entry->value;
            if (value_version)  break;
        }
        else if (c_make_strings_are_equal(config_entry->key, key_version))
        {
            value_version = &config_entry->value;
            if (value_root_path)  break;
        }
    }

    c_make_end_temporary_memory(temp_memory);

    if (!value_root_path || !value_version)
    {
        return false;
    }

    CMakeString root_path_str = *value_root_path;
    CMakeString version_str = *value_version;
    CMakeVersion version;

    if ((root_path_str.count == 0) || !c_make_parse_version(&version_str, &version) || (version_str.count != 0))
    {
        return false;
    }

    software_package->root_path = value_root_path->data;
    software_package->version = version;

    return true;
}

C_MAKE_DEF bool
c_make_find_visual_studio(CMakeSoftwarePackage *visual_studio_install)
{
    bool found = c_make_get_package("visual_studio", visual_studio_install);

#if C_MAKE_PLATFORM_WINDOWS

    if (!found)
    {
        CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

        CMakeString VCToolsVersion = c_make_string_trim(c_make_get_environment_variable(temp_memory.memory, "VCToolsVersion"));
        CMakeString VCToolsInstallDir = c_make_string_trim(c_make_get_environment_variable(temp_memory.memory, "VCToolsInstallDir"));

        while (VCToolsInstallDir.count)
        {
            CMakeString directory = c_make_string_split_right_path_separator(&VCToolsInstallDir);

            if (c_make_strings_are_equal(directory, CMakeStringLiteral("VC")))
            {
                break;
            }
        }

        CMakeString version_str = VCToolsVersion;
        CMakeVersion version;

        if ((VCToolsInstallDir.count != 0) && c_make_parse_version(&version_str, &version) && (version_str.count == 0))
        {
            visual_studio_install->root_path = c_make_string_to_c_string_with_memory(&_c_make_context.public_memory, VCToolsInstallDir);
            visual_studio_install->version = version;

            c_make_config_set("visual_studio_root_path", visual_studio_install->root_path);
            c_make_config_set("visual_studio_version", c_make_string_to_c_string_with_memory(temp_memory.memory, VCToolsVersion));

            found = true;
        }

        c_make_end_temporary_memory(temp_memory);
    }

    if (!found)
    {

#  ifdef __cplusplus
#    define CALL0(obj, method) obj->method()
#    define CALL1(obj, method, ...) obj->method(__VA_ARGS__)
#  else
#    define CALL0(obj, method) obj->lpVtbl->method(obj)
#    define CALL1(obj, method, ...) obj->lpVtbl->method(obj, __VA_ARGS__)
#  endif

        CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

        for (;;)
        {
            CoInitializeEx(0, COINIT_MULTITHREADED);

            const GUID CLSID_SetupConfiguration = { 0x177F0C4A, 0x1CD3, 0x4DE7, { 0xA3, 0x2C, 0x71, 0xDB, 0xBB, 0x9F, 0xA3, 0x6D } };
            const GUID IID_ISetupConfiguration  = { 0x42843719, 0xDB4C, 0x46C2, { 0x8E, 0x7C, 0x64, 0xF1, 0x81, 0x6E, 0xFD, 0x5B } };

            ISetupConfiguration *setup_configuration = 0;
#  ifdef __cplusplus
            HRESULT res = CoCreateInstance(CLSID_SetupConfiguration, 0, CLSCTX_INPROC_SERVER, IID_ISetupConfiguration, (void **) &setup_configuration);
#  else
            HRESULT res = CoCreateInstance(&CLSID_SetupConfiguration, 0, CLSCTX_INPROC_SERVER, &IID_ISetupConfiguration, (void **) &setup_configuration);
#  endif

            if (res != S_OK)
            {
                break;
            }

            IEnumSetupInstances *enum_setup_instances = 0;
            res = CALL1(setup_configuration, EnumInstances, &enum_setup_instances);

            if ((res != S_OK) || !enum_setup_instances)
            {
                CALL0(setup_configuration, Release);
                break;
            }

            for (;;)
            {
                ULONG count = 0;
                ISetupInstance *setup_instance = 0;
                res = CALL1(enum_setup_instances, Next, 1, &setup_instance, &count);

                if (res != S_OK)
                {
                    break;
                }

                BSTR installation_path_bstr;
                res = CALL1(setup_instance, GetInstallationPath, &installation_path_bstr);

                if (res != S_OK)
                {
                    CALL0(setup_instance, Release);
                    continue;
                }

                size_t installation_path_size = *((DWORD *) installation_path_bstr - 1);
                char *installation_path = (char *) c_make_memory_allocate(temp_memory.memory, 2 * (installation_path_size + 1));
                int ret = WideCharToMultiByte(CP_UTF8, 0, installation_path_bstr, installation_path_size, installation_path, 2 * (installation_path_size + 1), 0, 0);
                installation_path[ret] = 0;
                SysFreeString(installation_path_bstr);

                CMakeString installation_path_str = CMakeStringMake(installation_path, (size_t) ret);

                CALL0(setup_instance, Release);

                const char *version_file_path = c_make_c_string_path_concat_with_memory(temp_memory.memory, installation_path, "VC", "Auxiliary", "Build", "Microsoft.VCToolsVersion.default.txt");

                size_t public_used = c_make_memory_get_used(&_c_make_context.public_memory);

                CMakeString version_file_content;
                bool success = c_make_read_entire_file(version_file_path, &version_file_content);

                CMakeString version_str = CMakeStringEmpty;

                if (success)
                {
                    version_str = c_make_copy_string(temp_memory.memory, c_make_string_trim(c_make_string_split_left(&version_file_content, '\n')));
                }

                c_make_memory_set_used(&_c_make_context.public_memory, public_used);

                CMakeString at = version_str;
                CMakeVersion version;

                if (!success || !c_make_parse_version(&at, &version) || (at.count != 0))
                {
                    continue;
                }

                visual_studio_install->root_path = c_make_string_to_c_string_with_memory(&_c_make_context.public_memory, installation_path_str);
                visual_studio_install->version = version;

                c_make_config_set("visual_studio_root_path", installation_path);
                c_make_config_set("visual_studio_version", version_str.data);

                found = true;
                break;
            }

            CALL0(enum_setup_instances, Release);
            CALL0(setup_configuration, Release);
            break;
        }

        c_make_end_temporary_memory(temp_memory);

#  undef CALL0
#  undef CALL1

    }

#endif

    if (found)
    {
        char version_str[32];
        snprintf(version_str, sizeof(version_str), "%u.%u.%u", visual_studio_install->version.major,
                 visual_studio_install->version.minor, visual_studio_install->version.patch);

        const char *target_arch = "x64";

        if (c_make_get_target_architecture() == CMakeArchitectureAarch64)
        {
            target_arch = "arm64";
        }

        CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

#if C_MAKE_ARCHITECTURE_AMD64
        c_make_config_set_if_not_exists("host_ar",
                                        c_make_c_string_path_concat_with_memory(temp_memory.memory, visual_studio_install->root_path, "VC", "Tools", "MSVC",
                                                                                version_str, "bin", "Hostx64", "x64", "lib.exe"));
        c_make_config_set_if_not_exists("target_ar",
                                        c_make_c_string_path_concat_with_memory(temp_memory.memory, visual_studio_install->root_path, "VC", "Tools", "MSVC",
                                                                                version_str, "bin", "Hostx64", target_arch, "lib.exe"));

        const char *host_compiler =
            c_make_c_string_path_concat_with_memory(temp_memory.memory, visual_studio_install->root_path, "VC", "Tools", "MSVC", version_str, "bin", "Hostx64", "x64", "cl.exe");
        const char *target_compiler =
            c_make_c_string_path_concat_with_memory(temp_memory.memory, visual_studio_install->root_path, "VC", "Tools", "MSVC", version_str, "bin", "Hostx64", target_arch, "cl.exe");

        c_make_config_set_if_not_exists("host_c_compiler", host_compiler);
        c_make_config_set_if_not_exists("target_c_compiler", target_compiler);
        c_make_config_set_if_not_exists("host_cpp_compiler", host_compiler);
        c_make_config_set_if_not_exists("target_cpp_compiler", target_compiler);
#elif C_MAKE_ARCHITECTURE_AARCH64
        c_make_config_set_if_not_exists("host_ar",
                                        c_make_c_string_path_concat_with_memory(temp_memory.memory, visual_studio_install->root_path, "VC", "Tools", "MSVC",
                                                                                version_str, "bin", "Hostarm64", "arm64", "lib.exe"));
        c_make_config_set_if_not_exists("target_ar",
                                        c_make_c_string_path_concat_with_memory(temp_memory.memory, visual_studio_install->root_path, "VC", "Tools", "MSVC",
                                                                                version_str, "bin", "Hostarm64", target_arch, "lib.exe"));

        const char *host_compiler =
            c_make_c_string_path_concat_with_memory(temp_memory.memory, visual_studio_install->root_path, "VC", "Tools", "MSVC", version_str, "bin", "Hostarm64", "arm64", "cl.exe");
        const char *target_compiler =
            c_make_c_string_path_concat_with_memory(temp_memory.memory, visual_studio_install->root_path, "VC", "Tools", "MSVC", version_str, "bin", "Hostarm64", target_arch, "cl.exe");

        c_make_config_set_if_not_exists("host_c_compiler", host_compiler);
        c_make_config_set_if_not_exists("target_c_compiler", target_compiler);
        c_make_config_set_if_not_exists("host_cpp_compiler", host_compiler);
        c_make_config_set_if_not_exists("target_cpp_compiler", target_compiler);
#endif

        c_make_end_temporary_memory(temp_memory);
    }

    return found;
}

C_MAKE_DEF bool
c_make_find_windows_sdk(CMakeSoftwarePackage *windows_sdk)
{
    bool found = c_make_get_package("windows_sdk", windows_sdk);

#if C_MAKE_PLATFORM_WINDOWS

    if (!found)
    {
        CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

        CMakeString WindowsSDKVersion = c_make_string_trim(c_make_get_environment_variable(temp_memory.memory, "WindowsSDKVersion"));
        CMakeString WindowsSdkBinPath = c_make_string_trim(c_make_get_environment_variable(temp_memory.memory, "WindowsSdkBinPath"));

        if (WindowsSDKVersion.count && (WindowsSDKVersion.data[WindowsSDKVersion.count - 1] == '\\'))
        {
            WindowsSDKVersion.count -= 1;
        }

        while (WindowsSdkBinPath.count)
        {
            CMakeString directory = c_make_string_split_right_path_separator(&WindowsSdkBinPath);

            if (c_make_strings_are_equal(directory, CMakeStringLiteral("bin")))
            {
                break;
            }
        }

        CMakeString version_str = WindowsSDKVersion;
        CMakeVersion version;

        if ((WindowsSdkBinPath.count != 0) && c_make_parse_version(&version_str, &version) && (version_str.count == 0))
        {
            windows_sdk->root_path = c_make_string_to_c_string_with_memory(&_c_make_context.public_memory, WindowsSdkBinPath);
            windows_sdk->version = version;

            c_make_config_set("windows_sdk_root_path", windows_sdk->root_path);
            c_make_config_set("windows_sdk_version", c_make_string_to_c_string_with_memory(temp_memory.memory, WindowsSDKVersion));

            found = true;
        }

        c_make_end_temporary_memory(temp_memory);
    }

    if (!found)
    {
        for (;;)
        {
            HKEY installed_roots_key;

            LSTATUS res = RegOpenKeyEx(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Windows Kits\\Installed Roots", 0,
                                       KEY_QUERY_VALUE | KEY_WOW64_32KEY | KEY_ENUMERATE_SUB_KEYS, &installed_roots_key);

            if (res != ERROR_SUCCESS)
            {
                break;
            }

            DWORD root_length;
            res = RegGetValue(installed_roots_key, 0, L"KitsRoot10", RRF_RT_REG_SZ, 0, 0, &root_length);

            if (res != ERROR_SUCCESS)
            {
                RegCloseKey(installed_roots_key);
                break;
            }

            CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

            wchar_t *windows_sdk_root_path = (wchar_t *) c_make_memory_allocate(temp_memory.memory, root_length);

            res = RegGetValue(installed_roots_key, 0, L"KitsRoot10", RRF_RT_REG_SZ, 0, windows_sdk_root_path, &root_length);

            if (res != ERROR_SUCCESS)
            {
                c_make_end_temporary_memory(temp_memory);
                RegCloseKey(installed_roots_key);
                break;
            }

            size_t include_length = sizeof(L"Include\\*") - 2;
            wchar_t *include_path = (wchar_t *) c_make_memory_allocate(temp_memory.memory, root_length + include_length);

            char *dst = (char *) include_path;
            char *src = (char *) windows_sdk_root_path;

            for (size_t i = 0; i < (root_length - 2); i += 1)
            {
                *dst++ = *src++;
            }

            src = (char *) L"Include\\*";

            for (size_t i = 0; i < include_length; i += 1)
            {
                *dst++ = *src++;
            }

            *dst++ = 0;
            *dst++ = 0;

            size_t public_used = c_make_memory_get_used(&_c_make_context.public_memory);

            CMakeVersion best_version = { 0, 0, 0, 0 };

            WIN32_FIND_DATA entry = { 0 };
            HANDLE directory = FindFirstFile(include_path, &entry);

            if (directory != INVALID_HANDLE_VALUE)
            {
                for (;;)
                {
                    if ((entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && (entry.cFileName[0] != '.'))
                    {
                        CMakeVersion version;
                        int ret = swscanf_s(entry.cFileName, L"%u.%u.%u.%u", &version.major, &version.minor, &version.patch, &version.build);

                        if ((ret == 4) && c_make_version_is_greater(version, best_version))
                        {
                            c_make_memory_set_used(&_c_make_context.public_memory, public_used);
                            best_version = version;
                            found = true;
                        }
                    }

                    if (!FindNextFile(directory, &entry))
                    {
                        FindClose(directory);
                        break;
                    }
                }
            }

            RegCloseKey(installed_roots_key);
            c_make_end_temporary_memory(temp_memory);

            if (found)
            {
                windows_sdk->root_path = c_make_c_string_utf16_to_utf8(&_c_make_context.public_memory, windows_sdk_root_path, (root_length - 1) / 2);
                windows_sdk->version = best_version;

                char version_str[48];
                snprintf(version_str, sizeof(version_str), "%u.%u.%u.%u", windows_sdk->version.major,
                         windows_sdk->version.minor, windows_sdk->version.patch, windows_sdk->version.build);

                c_make_config_set("windows_sdk_root_path", windows_sdk->root_path);
                c_make_config_set("windows_sdk_version", version_str);
            }

            break;
        }
    }

#endif

    if (found)
    {
        char version_str[48];
        snprintf(version_str, sizeof(version_str), "%u.%u.%u.%u", windows_sdk->version.major,
                 windows_sdk->version.minor, windows_sdk->version.patch, windows_sdk->version.build);

        CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

#if C_MAKE_ARCHITECTURE_AMD64
        c_make_config_set_if_not_exists("windows_sdk_rc_executable",
                                        c_make_c_string_path_concat_with_memory(temp_memory.memory, windows_sdk->root_path, "bin", version_str, "x64", "rc.exe"));
#elif C_MAKE_ARCHITECTURE_AARCH64
        c_make_config_set_if_not_exists("windows_sdk_rc_executable",
                                        c_make_c_string_path_concat_with_memory(temp_memory.memory, windows_sdk->root_path, "bin", version_str, "arm64", "rc.exe"));
#endif

        c_make_end_temporary_memory(temp_memory);
    }

    return found;
}

C_MAKE_DEF bool
c_make_get_visual_studio(CMakeSoftwarePackage *visual_studio_install)
{
    return c_make_get_package("visual_studio", visual_studio_install);
}

C_MAKE_DEF bool
c_make_get_windows_sdk(CMakeSoftwarePackage *windows_sdk)
{
    return c_make_get_package("windows_sdk", windows_sdk);
}

C_MAKE_DEF const char *
c_make_get_msvc_library_manager(CMakeArchitecture target_architecture)
{
    const char *result = 0;
    CMakeSoftwarePackage visual_studio_install;

    if (c_make_get_package("visual_studio", &visual_studio_install))
    {
        const char *arch = "x64";

        if (target_architecture == CMakeArchitectureAarch64)
        {
            arch = "arm64";
        }

        char version_str[32];
        snprintf(version_str, sizeof(version_str), "%u.%u.%u", visual_studio_install.version.major,
                 visual_studio_install.version.minor, visual_studio_install.version.patch);

#if C_MAKE_ARCHITECTURE_AARCH64
        result = c_make_c_string_path_concat(visual_studio_install.root_path, "VC", "Tools", "MSVC",
                                             version_str, "bin", "Hostarm64", arch, "lib.exe");
#else
        result = c_make_c_string_path_concat(visual_studio_install.root_path, "VC", "Tools", "MSVC",
                                             version_str, "bin", "Hostx64", arch, "lib.exe");
#endif
    }

    return result;
}

C_MAKE_DEF const char *
c_make_get_msvc_compiler(CMakeArchitecture target_architecture)
{
    const char *result = 0;
    CMakeSoftwarePackage visual_studio_install;

    if (c_make_get_package("visual_studio", &visual_studio_install))
    {
        const char *arch = "x64";

        if (target_architecture == CMakeArchitectureAarch64)
        {
            arch = "arm64";
        }

        char version_str[32];
        snprintf(version_str, sizeof(version_str), "%u.%u.%u", visual_studio_install.version.major,
                 visual_studio_install.version.minor, visual_studio_install.version.patch);

#if C_MAKE_ARCHITECTURE_AARCH64
        result = c_make_c_string_path_concat(visual_studio_install.root_path, "VC", "Tools", "MSVC",
                                             version_str, "bin", "Hostarm64", arch, "cl.exe");
#else
        result = c_make_c_string_path_concat(visual_studio_install.root_path, "VC", "Tools", "MSVC",
                                             version_str, "bin", "Hostx64", arch, "cl.exe");
#endif
    }

    return result;
}

C_MAKE_DEF void
c_make_command_append_msvc_compiler_flags(CMakeCommand *command)
{
    CMakeSoftwarePackage visual_studio_install;

    if (c_make_get_package("visual_studio", &visual_studio_install))
    {
        char version_str[32];
        snprintf(version_str, sizeof(version_str), "%u.%u.%u", visual_studio_install.version.major,
                 visual_studio_install.version.minor, visual_studio_install.version.patch);

        c_make_command_append(command,
            c_make_c_string_concat("-I",
                c_make_c_string_path_concat(visual_studio_install.root_path, "VC", "Tools", "MSVC", version_str, "include")));
    }

    CMakeSoftwarePackage windows_sdk;

    if (c_make_get_package("windows_sdk", &windows_sdk))
    {
        char version_str[48];
        snprintf(version_str, sizeof(version_str), "%u.%u.%u.%u", windows_sdk.version.major,
                 windows_sdk.version.minor, windows_sdk.version.patch, windows_sdk.version.build);

        c_make_command_append(command,
            c_make_c_string_concat("-I",
                c_make_c_string_path_concat(windows_sdk.root_path, "Include", version_str, "ucrt")));
        c_make_command_append(command,
            c_make_c_string_concat("-I",
                c_make_c_string_path_concat(windows_sdk.root_path, "Include", version_str, "shared")));
        c_make_command_append(command,
            c_make_c_string_concat("-I",
                c_make_c_string_path_concat(windows_sdk.root_path, "Include", version_str, "um")));
        c_make_command_append(command,
            c_make_c_string_concat("-I",
                c_make_c_string_path_concat(windows_sdk.root_path, "Include", version_str, "winrt")));
        c_make_command_append(command,
            c_make_c_string_concat("-I",
                c_make_c_string_path_concat(windows_sdk.root_path, "Include", version_str, "cppwinrt")));
    }
}

C_MAKE_DEF void
c_make_command_append_msvc_linker_flags(CMakeCommand *command, CMakeArchitecture target_architecture)
{
    const char *arch = "x64";

    if (target_architecture == CMakeArchitectureAarch64)
    {
        arch = "arm64";
    }

    CMakeSoftwarePackage visual_studio_install;

    if (c_make_get_package("visual_studio", &visual_studio_install))
    {
        char version_str[32];
        snprintf(version_str, sizeof(version_str), "%u.%u.%u", visual_studio_install.version.major,
                 visual_studio_install.version.minor, visual_studio_install.version.patch);

        c_make_command_append(command,
            c_make_c_string_concat("-libpath:",
                c_make_c_string_path_concat(visual_studio_install.root_path, "VC", "Tools", "MSVC", version_str, "lib", arch)));
    }

    CMakeSoftwarePackage windows_sdk;

    if (c_make_get_package("windows_sdk", &windows_sdk))
    {
        char version_str[48];
        snprintf(version_str, sizeof(version_str), "%u.%u.%u.%u", windows_sdk.version.major,
                 windows_sdk.version.minor, windows_sdk.version.patch, windows_sdk.version.build);

        c_make_command_append(command,
            c_make_c_string_concat("-libpath:",
                c_make_c_string_path_concat(windows_sdk.root_path, "Lib", version_str, "ucrt", arch)));
        c_make_command_append(command,
            c_make_c_string_concat("-libpath:",
                c_make_c_string_path_concat(windows_sdk.root_path, "Lib", version_str, "um", arch)));
    }
}

C_MAKE_DEF bool
c_make_find_android_ndk(CMakeSoftwarePackage *android_ndk)
{
    bool found = c_make_get_package("android_ndk", android_ndk);

    if (!found)
    {
        CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

        CMakeString ndk_root_path = c_make_string_trim(c_make_get_environment_variable(temp_memory.memory, "ANDROID_NDK"));

        if (!ndk_root_path.count)
        {
            ndk_root_path = c_make_string_trim(c_make_get_environment_variable(temp_memory.memory, "ANDROID_NDK_HOME"));
        }

        if (!ndk_root_path.count)
        {
            ndk_root_path = c_make_string_trim(c_make_get_environment_variable(temp_memory.memory, "ANDROID_NDK_ROOT"));
        }

        if (ndk_root_path.count)
        {
            const char *root_path = c_make_string_to_c_string_with_memory(&_c_make_context.public_memory, ndk_root_path);

            CMakeString version_str = c_make_string_split_right_path_separator(&ndk_root_path);

            const char *version = c_make_string_to_c_string_with_memory(temp_memory.memory, version_str);

            CMakeVersion ndk_version;

            if (c_make_parse_version(&version_str, &ndk_version) && (version_str.count == 0))
            {
                android_ndk->root_path = root_path;
                android_ndk->version = ndk_version;

                c_make_config_set("android_ndk_root_path", root_path);
                c_make_config_set("android_ndk_version", version);

                found = true;
            }
        }
        else
        {
            CMakeString sdk_root_path = c_make_string_trim(c_make_get_environment_variable(temp_memory.memory, "ANDROID_HOME"));

            if (!sdk_root_path.count)
            {
                sdk_root_path = c_make_string_trim(c_make_get_environment_variable(temp_memory.memory, "ANDROID_SDK_ROOT"));
            }

            if (sdk_root_path.count)
            {
                const char *sdk_root_path_c = c_make_string_to_c_string_with_memory(temp_memory.memory, sdk_root_path);
                found = c_make_find_package("android_ndk", c_make_c_string_path_concat_with_memory(temp_memory.memory, sdk_root_path_c, "ndk"), CMakeStringLiteral(""), android_ndk);
            }
        }

        c_make_end_temporary_memory(temp_memory);
    }

    if (found)
    {
        CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

#if C_MAKE_PLATFORM_WINDOWS
#  if C_MAKE_ARCHITECTURE_AMD64 || C_MAKE_ARCHITECTURE_AARCH64
        c_make_config_set_if_not_exists("target_ar",
                                        c_make_c_string_path_concat_with_memory(temp_memory.memory, android_ndk->root_path, "toolchains", "llvm", "prebuilt", "windows-x86_64", "bin", "llvm-ar.exe"));
        c_make_config_set_if_not_exists("target_c_compiler",
                                        c_make_c_string_path_concat_with_memory(temp_memory.memory, android_ndk->root_path, "toolchains", "llvm", "prebuilt", "windows-x86_64", "bin", "clang.exe"));
        c_make_config_set_if_not_exists("target_cpp_compiler",
                                        c_make_c_string_path_concat_with_memory(temp_memory.memory, android_ndk->root_path, "toolchains", "llvm", "prebuilt", "windows-x86_64", "bin", "clang++.exe"));
#  endif
#elif C_MAKE_PLATFORM_LINUX
#  if C_MAKE_ARCHITECTURE_AMD64
        c_make_config_set_if_not_exists("target_ar",
                                        c_make_c_string_path_concat_with_memory(temp_memory.memory, android_ndk->root_path, "toolchains", "llvm", "prebuilt", "linux-x86_64", "bin", "llvm-ar"));
        c_make_config_set_if_not_exists("target_c_compiler",
                                        c_make_c_string_path_concat_with_memory(temp_memory.memory, android_ndk->root_path, "toolchains", "llvm", "prebuilt", "linux-x86_64", "bin", "clang"));
        c_make_config_set_if_not_exists("target_cpp_compiler",
                                        c_make_c_string_path_concat_with_memory(temp_memory.memory, android_ndk->root_path, "toolchains", "llvm", "prebuilt", "linux-x86_64", "bin", "clang++"));
#  elif C_MAKE_ARCHITECTURE_AARCH64
        c_make_config_set_if_not_exists("target_ar",
                                        c_make_c_string_path_concat_with_memory(temp_memory.memory, android_ndk->root_path, "toolchains", "llvm", "prebuilt", "linux-arm64", "bin", "llvm-ar"));
        c_make_config_set_if_not_exists("target_c_compiler",
                                        c_make_c_string_path_concat_with_memory(temp_memory.memory, android_ndk->root_path, "toolchains", "llvm", "prebuilt", "linux-arm64", "bin", "clang"));
        c_make_config_set_if_not_exists("target_cpp_compiler",
                                        c_make_c_string_path_concat_with_memory(temp_memory.memory, android_ndk->root_path, "toolchains", "llvm", "prebuilt", "linux-arm64", "bin", "clang++"));
#  endif
#elif C_MAKE_PLATFORM_MACOS
#  if C_MAKE_ARCHITECTURE_AMD64 || C_MAKE_ARCHITECTURE_AARCH64
        c_make_config_set_if_not_exists("target_ar",
                                        c_make_c_string_path_concat_with_memory(temp_memory.memory, android_ndk->root_path, "toolchains", "llvm", "prebuilt", "darwin-x86_64", "bin", "llvm-ar"));
        c_make_config_set_if_not_exists("target_c_compiler",
                                        c_make_c_string_path_concat_with_memory(temp_memory.memory, android_ndk->root_path, "toolchains", "llvm", "prebuilt", "darwin-x86_64", "bin", "clang"));
        c_make_config_set_if_not_exists("target_cpp_compiler",
                                        c_make_c_string_path_concat_with_memory(temp_memory.memory, android_ndk->root_path, "toolchains", "llvm", "prebuilt", "darwin-x86_64", "bin", "clang++"));
#  endif
#endif

        c_make_end_temporary_memory(temp_memory);
    }
    else
    {
        c_make_log(CMakeLogLevelError, "could not find android ndk; try setting ANDROID_NDK to its path\n");
    }

    return found;
}

C_MAKE_DEF bool
c_make_find_android_sdk(CMakeAndroidSdk *android_sdk)
{
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    CMakeString sdk_root_path = c_make_string_trim(c_make_get_environment_variable(temp_memory.memory, "ANDROID_HOME"));

    if (!sdk_root_path.count)
    {
        sdk_root_path = c_make_string_trim(c_make_get_environment_variable(temp_memory.memory, "ANDROID_SDK_ROOT"));
    }

    if (!sdk_root_path.count)
    {
        c_make_end_temporary_memory(temp_memory);
        c_make_log(CMakeLogLevelError, "could not find android sdk; try setting ANDROID_HOME to its path\n");
        return false;
    }

    const char *sdk_root_path_c = c_make_string_to_c_string_with_memory(temp_memory.memory, sdk_root_path);

    if (!c_make_find_package("android_platforms", c_make_c_string_path_concat_with_memory(temp_memory.memory, sdk_root_path_c, "platforms"), CMakeStringLiteral("android-"), &android_sdk->platforms))
    {
        c_make_end_temporary_memory(temp_memory);
        c_make_log(CMakeLogLevelError, "could not find a version of platforms in the android sdk path\n");
        return false;
    }

    if (!c_make_find_package("android_build_tools", c_make_c_string_path_concat_with_memory(temp_memory.memory, sdk_root_path_c, "build-tools"), CMakeStringLiteral(""), &android_sdk->build_tools))
    {
        c_make_end_temporary_memory(temp_memory);
        c_make_log(CMakeLogLevelError, "could not find a version of build-tools in the android sdk path\n");
        return false;
    }

    if (!c_make_find_android_ndk(&android_sdk->ndk))
    {
        c_make_end_temporary_memory(temp_memory);
        return false;
    }

    c_make_end_temporary_memory(temp_memory);

    return true;
}

C_MAKE_DEF bool
c_make_get_android_ndk(CMakeSoftwarePackage *android_ndk)
{
    return c_make_get_package("android_ndk", android_ndk);
}

C_MAKE_DEF bool
c_make_get_android_sdk(CMakeAndroidSdk *android_sdk)
{
    return c_make_get_package("android_platforms", &android_sdk->platforms) &&
           c_make_get_package("android_build_tools", &android_sdk->build_tools) &&
           c_make_get_package("android_ndk", &android_sdk->ndk);
}

C_MAKE_DEF const char *
c_make_get_android_aapt(void)
{
    return c_make_get_executable("android_aapt_executable", "aapt" CMakeIfWindows(".exe"));
}

C_MAKE_DEF const char *
c_make_get_android_apksigner(void)
{
    return c_make_get_executable("android_apksigner_executable", "apksigner" CMakeIfWindows(".bat"));
}

C_MAKE_DEF const char *
c_make_get_android_d8(void)
{
    return c_make_get_executable("android_d8_executable", "d8" CMakeIfWindows(".exe"));
}

C_MAKE_DEF const char *
c_make_get_android_platform_jar(void)
{
    const char *result = 0;

    CMakeConfigValue value = c_make_config_get("android_platform_jar");

    if (value.is_valid)
    {
        result = value.val;
    }

    return result;
}

C_MAKE_DEF const char *
c_make_get_android_zipalign(void)
{
    return c_make_get_executable("android_zipalign_executable", "zipalign" CMakeIfWindows(".exe"));
}

C_MAKE_DEF bool
c_make_setup_android(bool logging)
{
    if (logging)
    {
        c_make_log(CMakeLogLevelInfo, "setup android\n");
    }

    CMakeAndroidSdk android_sdk;

    if (!c_make_find_android_sdk(&android_sdk))
    {
        return false;
    }

    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    const char *android_aapt_executable      = c_make_c_string_path_concat_with_memory(temp_memory.memory, android_sdk.build_tools.root_path, "aapt" CMakeIfWindows(".exe"));
    // 'apksigner' got introduced with build-tools >= 24.0.3
    const char *android_apksigner_executable = c_make_c_string_path_concat_with_memory(temp_memory.memory, android_sdk.build_tools.root_path, "apksigner" CMakeIfWindows(".bat"));
    // 'd8' got introduced with build-tools >= 28.0.1
    const char *android_d8_executable        = c_make_c_string_path_concat_with_memory(temp_memory.memory, android_sdk.build_tools.root_path, "d8" CMakeIfWindows(".exe"));
    const char *android_zipalign_executable  = c_make_c_string_path_concat_with_memory(temp_memory.memory, android_sdk.build_tools.root_path, "zipalign" CMakeIfWindows(".exe"));
    const char *android_platform_jar         = c_make_c_string_path_concat_with_memory(temp_memory.memory, android_sdk.platforms.root_path, "android.jar");

    c_make_config_set("android_aapt_executable", android_aapt_executable);
    c_make_config_set("android_apksigner_executable", android_apksigner_executable);
    c_make_config_set("android_d8_executable", android_d8_executable);
    c_make_config_set("android_zipalign_executable", android_zipalign_executable);
    c_make_config_set("android_platform_jar", android_platform_jar);

    c_make_end_temporary_memory(temp_memory);

    return true;
}

C_MAKE_DEF const char *
c_make_get_java_jar(void)
{
    return c_make_get_executable("java_jar_executable", "jar" CMakeIfWindows(".exe"));
}

C_MAKE_DEF const char *
c_make_get_java_jarsigner(void)
{
    return c_make_get_executable("java_jarsigner_executable", "jarsigner" CMakeIfWindows(".exe"));
}

C_MAKE_DEF const char *
c_make_get_java_javac(void)
{
    return c_make_get_executable("java_javac_executable", "javac" CMakeIfWindows(".exe"));
}

C_MAKE_DEF const char *
c_make_get_java_keytool(void)
{
    return c_make_get_executable("java_keytool_executable", "keytool" CMakeIfWindows(".exe"));
}

C_MAKE_DEF bool
c_make_setup_java(bool logging)
{
    if (logging)
    {
        c_make_log(CMakeLogLevelInfo, "setup java\n");
    }

    const char *java_root_path = 0;

    size_t public_used = c_make_memory_get_used(&_c_make_context.public_memory);

    CMakeString JAVA_HOME = c_make_get_environment_variable(&_c_make_context.public_memory, "JAVA_HOME");

    if (JAVA_HOME.count)
    {
        const char *java_home = c_make_string_to_c_string_with_memory(&_c_make_context.public_memory, JAVA_HOME);

        if (java_home)
        {
            java_root_path = java_home;
        }
    }

    if (!java_root_path)
    {
        CMakeString JAVA_HOME_25_X64 = c_make_get_environment_variable(&_c_make_context.public_memory, "JAVA_HOME_25_X64");

        if (JAVA_HOME_25_X64.count)
        {
            const char *java_home_25_x64 = c_make_string_to_c_string_with_memory(&_c_make_context.public_memory, JAVA_HOME_25_X64);

            if (java_home_25_x64)
            {
                java_root_path = java_home_25_x64;
            }
        }
    }

    if (!java_root_path)
    {
        CMakeString JAVA_HOME_21_X64 = c_make_get_environment_variable(&_c_make_context.public_memory, "JAVA_HOME_21_X64");

        if (JAVA_HOME_21_X64.count)
        {
            const char *java_home_21_x64 = c_make_string_to_c_string_with_memory(&_c_make_context.public_memory, JAVA_HOME_21_X64);

            if (java_home_21_x64)
            {
                java_root_path = java_home_21_x64;
            }
        }
    }

    if (!java_root_path)
    {
        CMakeString JAVA_HOME_17_X64 = c_make_get_environment_variable(&_c_make_context.public_memory, "JAVA_HOME_17_X64");

        if (JAVA_HOME_17_X64.count)
        {
            const char *java_home_17_x64 = c_make_string_to_c_string_with_memory(&_c_make_context.public_memory, JAVA_HOME_17_X64);

            if (java_home_17_x64)
            {
                java_root_path = java_home_17_x64;
            }
        }
    }

    if (!java_root_path)
    {
        CMakeString JAVA_HOME_11_X64 = c_make_get_environment_variable(&_c_make_context.public_memory, "JAVA_HOME_11_X64");

        if (JAVA_HOME_11_X64.count)
        {
            const char *java_home_11_x64 = c_make_string_to_c_string_with_memory(&_c_make_context.public_memory, JAVA_HOME_11_X64);

            if (java_home_11_x64)
            {
                java_root_path = java_home_11_x64;
            }
        }
    }

    if (!java_root_path)
    {
        CMakeString JAVA_HOME_8_X64 = c_make_get_environment_variable(&_c_make_context.public_memory, "JAVA_HOME_8_X64");

        if (JAVA_HOME_8_X64.count)
        {
            const char *java_home_8_x64 = c_make_string_to_c_string_with_memory(&_c_make_context.public_memory, JAVA_HOME_8_X64);

            if (java_home_8_x64)
            {
                java_root_path = java_home_8_x64;
            }
        }
    }

    const char *java_jar_executable, *java_jarsigner_executable, *java_javac_executable, *java_keytool_executable;

    if (java_root_path)
    {
        java_jar_executable       = c_make_c_string_path_concat(java_root_path, "bin", "jar" CMakeIfWindows(".exe"));
        java_jarsigner_executable = c_make_c_string_path_concat(java_root_path, "bin", "jarsigner" CMakeIfWindows(".exe"));
        java_javac_executable     = c_make_c_string_path_concat(java_root_path, "bin", "javac" CMakeIfWindows(".exe"));
        java_keytool_executable   = c_make_c_string_path_concat(java_root_path, "bin", "keytool" CMakeIfWindows(".exe"));
    }
    else
    {
        java_jar_executable       = c_make_find_program("jar" CMakeIfWindows(".exe"));
        java_jarsigner_executable = c_make_find_program("jarsigner" CMakeIfWindows(".exe"));
        java_javac_executable     = c_make_find_program("javac" CMakeIfWindows(".exe"));
        java_keytool_executable   = c_make_find_program("keytool" CMakeIfWindows(".exe"));
    }

    if(!java_jar_executable || !java_jarsigner_executable ||
       !java_javac_executable || !java_keytool_executable)
    {
        c_make_memory_set_used(&_c_make_context.public_memory, public_used);

        if (logging)
        {
            c_make_log(CMakeLogLevelError, "could not find java development kit; try setting JAVA_HOME to its path\n");
        }

        return false;
    }

    c_make_config_set("java_jar_executable", java_jar_executable);
    c_make_config_set("java_jarsigner_executable", java_jarsigner_executable);
    c_make_config_set("java_javac_executable", java_javac_executable);
    c_make_config_set("java_keytool_executable", java_keytool_executable);

    c_make_memory_set_used(&_c_make_context.public_memory, public_used);

    return true;
}

C_MAKE_DEF void
c_make_config_set(const char *_key, const char *value)
{
    CMakeConfigEntry *entry = 0;
    CMakeString key = CMakeCString(_key);

    for (size_t i = 0; i < _c_make_context.config.count; i += 1)
    {
        CMakeConfigEntry *config_entry = _c_make_context.config.items + i;

        if (c_make_strings_are_equal(config_entry->key, key))
        {
            entry = config_entry;
            break;
        }
    }

    if (!entry)
    {
        if (_c_make_context.config.count == _c_make_context.config.allocated)
        {
            size_t old_count = _c_make_context.config.allocated;
            _c_make_context.config.allocated += 16;
            _c_make_context.config.items =
                (CMakeConfigEntry *) c_make_memory_reallocate(&_c_make_context.permanent_memory,
                                                              _c_make_context.config.items,
                                                              old_count * sizeof(*_c_make_context.config.items),
                                                              _c_make_context.config.allocated * sizeof(*_c_make_context.config.items));
        }

        entry = _c_make_context.config.items + _c_make_context.config.count;
        _c_make_context.config.count += 1;

        entry->key = c_make_copy_string(&_c_make_context.permanent_memory, key);
    }

    entry->value = c_make_copy_string(&_c_make_context.permanent_memory, CMakeCString(value));

    if (c_make_strings_are_equal(entry->key, CMakeStringLiteral("target_platform")))
    {
        if (c_make_strings_are_equal(entry->value, CMakeStringLiteral("android")))
        {
            _c_make_context.target_platform = CMakePlatformAndroid;
        }
        else if (c_make_strings_are_equal(entry->value, CMakeStringLiteral("freebsd")))
        {
            _c_make_context.target_platform = CMakePlatformFreeBsd;
        }
        else if (c_make_strings_are_equal(entry->value, CMakeStringLiteral("windows")))
        {
            _c_make_context.target_platform = CMakePlatformWindows;
        }
        else if (c_make_strings_are_equal(entry->value, CMakeStringLiteral("linux")))
        {
            _c_make_context.target_platform = CMakePlatformLinux;
        }
        else if (c_make_strings_are_equal(entry->value, CMakeStringLiteral("macos")))
        {
            _c_make_context.target_platform = CMakePlatformMacOs;
        }
        else if (c_make_strings_are_equal(entry->value, CMakeStringLiteral("web")))
        {
            _c_make_context.target_platform = CMakePlatformWeb;
        }
        else
        {
            c_make_log(CMakeLogLevelWarning, "unknown target_platform '%" CMakeStringFmt "'\n", CMakeStringArg(entry->value));
        }
    }
    else if (c_make_strings_are_equal(entry->key, CMakeStringLiteral("target_architecture")))
    {
        if (c_make_strings_are_equal(entry->value, CMakeStringLiteral("amd64")))
        {
            _c_make_context.target_architecture = CMakeArchitectureAmd64;
        }
        else if (c_make_strings_are_equal(entry->value, CMakeStringLiteral("aarch64")))
        {
            _c_make_context.target_architecture = CMakeArchitectureAarch64;
        }
        else if (c_make_strings_are_equal(entry->value, CMakeStringLiteral("riscv64")))
        {
            _c_make_context.target_architecture = CMakeArchitectureRiscv64;
        }
        else if (c_make_strings_are_equal(entry->value, CMakeStringLiteral("wasm32")))
        {
            _c_make_context.target_architecture = CMakeArchitectureWasm32;
        }
        else if (c_make_strings_are_equal(entry->value, CMakeStringLiteral("wasm64")))
        {
            _c_make_context.target_architecture = CMakeArchitectureWasm64;
        }
        else
        {
            c_make_log(CMakeLogLevelWarning, "unknown target_architecture '%" CMakeStringFmt "'\n", CMakeStringArg(entry->value));
            _c_make_context.target_architecture = CMakeArchitectureUnknown;
        }
    }
    else if (c_make_strings_are_equal(entry->key, CMakeStringLiteral("build_type")))
    {
        if (c_make_strings_are_equal(entry->value, CMakeStringLiteral("debug")))
        {
            _c_make_context.build_type = CMakeBuildTypeDebug;
        }
        else if (c_make_strings_are_equal(entry->value, CMakeStringLiteral("reldebug")))
        {
            _c_make_context.build_type = CMakeBuildTypeRelDebug;
        }
        else if (c_make_strings_are_equal(entry->value, CMakeStringLiteral("release")))
        {
            _c_make_context.build_type = CMakeBuildTypeRelease;
        }
        else
        {
            c_make_log(CMakeLogLevelWarning, "unknown build_type '%" CMakeStringFmt "'; valid values are 'debug', 'reldebug' or 'release'\n", CMakeStringArg(entry->value));
        }
    }
}

C_MAKE_DEF CMakeConfigValue
c_make_config_get(const char *_key)
{
    CMakeConfigValue result = { false, 0 };
    CMakeString key = CMakeCString(_key);

    for (size_t i = 0; i < _c_make_context.config.count; i += 1)
    {
        CMakeConfigEntry *config_entry = _c_make_context.config.items + i;

        if (c_make_strings_are_equal(config_entry->key, key))
        {
            result.is_valid = true;
            result.val = config_entry->value.data;
            break;
        }
    }

    return result;
}

C_MAKE_DEF void
c_make_print_config(void)
{
    for (size_t i = 0; i < _c_make_context.config.count; i += 1)
    {
        CMakeConfigEntry *entry = _c_make_context.config.items + i;
        c_make_log(CMakeLogLevelRaw, "  + %" CMakeStringFmt " = \"%" CMakeStringFmt "\"\n",
                   CMakeStringArg(entry->key), CMakeStringArg(entry->value));
    }
}

C_MAKE_DEF bool
c_make_needs_rebuild(const char *output_file, size_t input_file_count, const char **input_files)
{
#if C_MAKE_PLATFORM_WINDOWS
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    LPWSTR utf16_file_name = c_make_c_string_utf8_to_utf16(temp_memory.memory, output_file);
    HANDLE file = CreateFile(utf16_file_name, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);

    c_make_end_temporary_memory(temp_memory);

    if (file == INVALID_HANDLE_VALUE)
    {
        if (GetLastError() == ERROR_FILE_NOT_FOUND)
        {
            return true;
        }

        return false;
    }

    FILETIME output_file_last_write_time;

    if (!GetFileTime(file, 0, 0, &output_file_last_write_time))
    {
        CloseHandle(file);
        return true;
    }

    CloseHandle(file);

    for (size_t i = 0; i < input_file_count; i += 1)
    {
        CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

        utf16_file_name = c_make_c_string_utf8_to_utf16(temp_memory.memory, input_files[i]);
        file = CreateFile(utf16_file_name, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);

        c_make_end_temporary_memory(temp_memory);

        if (file == INVALID_HANDLE_VALUE)
        {
            return false;
        }

        FILETIME input_file_last_write_time;

        if (!GetFileTime(file, 0, 0, &input_file_last_write_time))
        {
            CloseHandle(file);
            return true;
        }

        CloseHandle(file);

        if (CompareFileTime(&output_file_last_write_time, &input_file_last_write_time) < 0)
        {
            return true;
        }
    }

    return false;
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
    struct stat stats;

    if (stat(output_file, &stats))
    {
        if (errno == ENOENT)
        {
            return true;
        }

        return false;
    }

    time_t output_file_last_write_time = stats.st_mtime;

    for (size_t i = 0; i < input_file_count; i += 1)
    {
        const char *input_file = input_files[i];

        if (!stat(input_file, &stats))
        {
            time_t input_file_last_write_time = stats.st_mtime;

            if (input_file_last_write_time > output_file_last_write_time)
            {
                return true;
            }
        }
    }

    return false;
#endif
}

C_MAKE_DEF bool
c_make_needs_rebuild_single_source(const char *output_file, const char *input_file)
{
    return c_make_needs_rebuild(output_file, 1, &input_file);
}

C_MAKE_DEF CMakeDirectory *
c_make_directory_open(CMakeMemory *memory, const char *directory_name)
{
    CMakeDirectory *directory = 0;

#if C_MAKE_PLATFORM_WINDOWS
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    directory_name = c_make_c_string_concat_with_memory(temp_memory.memory, directory_name, "\\*");
    LPWSTR utf16_directory_name = c_make_c_string_utf8_to_utf16(temp_memory.memory, directory_name);

    WIN32_FIND_DATA find_data = { 0 };
    HANDLE handle = FindFirstFile(utf16_directory_name, &find_data);

    c_make_end_temporary_memory(temp_memory);

    if (handle != INVALID_HANDLE_VALUE)
    {
        directory = (CMakeDirectory *) c_make_memory_allocate(memory, sizeof(*directory));
        directory->path = directory_name;
        directory->first_read = true;
        directory->handle = handle;
        directory->find_data = find_data;
    }
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
    DIR *dir = opendir(directory_name);

    if (dir)
    {
        directory = (CMakeDirectory *) c_make_memory_allocate(memory, sizeof(*directory));
        directory->path = directory_name;
        directory->handle = dir;
    }
#endif

    return directory;
}

C_MAKE_DEF CMakeDirectoryEntry *
c_make_directory_get_next_entry(CMakeMemory *memory, CMakeDirectory *directory)
{
    CMakeDirectoryEntry *result = 0;

#if C_MAKE_PLATFORM_WINDOWS
    if (directory->first_read)
    {
        directory->first_read = false;
    }
    else
    {
        if (!FindNextFile(directory->handle, &directory->find_data))
        {
            return 0;
        }
    }

    const char *entry_name = c_make_c_string_utf16_to_utf8(memory, directory->find_data.cFileName, wcslen(directory->find_data.cFileName));

    result = &directory->entry;
    result->name = CMakeCString(entry_name);

    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);
    result->type = c_make_get_file_type(c_make_c_string_path_concat_with_memory(temp_memory.memory, directory->path, entry_name));
    c_make_end_temporary_memory(temp_memory);
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
    struct dirent *entry = readdir(directory->handle);

    if (entry)
    {
        result = &directory->entry;
        result->name = c_make_copy_string(memory, CMakeCString(entry->d_name));

        CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);
        result->type = c_make_get_file_type(c_make_c_string_path_concat_with_memory(temp_memory.memory, directory->path, entry->d_name));
        c_make_end_temporary_memory(temp_memory);
    }
#endif

    return result;
}

C_MAKE_DEF void
c_make_directory_close(CMakeDirectory *directory)
{
#if C_MAKE_PLATFORM_WINDOWS
    FindClose(directory->handle);
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
    closedir(directory->handle);
#endif
}

C_MAKE_DEF CMakeFileType
c_make_get_file_type(const char *file_name)
{
    CMakeFileType result = CMakeFileTypeOther;

#if C_MAKE_PLATFORM_WINDOWS
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    LPWSTR utf16_file_name = c_make_c_string_utf8_to_utf16(temp_memory.memory, file_name);
    DWORD file_attributes = GetFileAttributes(utf16_file_name);

    c_make_end_temporary_memory(temp_memory);

    if (file_attributes != INVALID_FILE_ATTRIBUTES)
    {
        if (file_attributes & FILE_ATTRIBUTE_DIRECTORY)
        {
            result = CMakeFileTypeDirectory;
        }
        else
        {
            result = CMakeFileTypeRegular;
        }
    }
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
    struct stat stats;

    if (!stat(file_name, &stats))
    {
        if (S_ISREG(stats.st_mode))
        {
            result = CMakeFileTypeRegular;
        }
        else if (S_ISDIR(stats.st_mode))
        {
            result = CMakeFileTypeDirectory;
        }
    }
#endif

    return result;
}

C_MAKE_DEF bool
c_make_file_exists(const char *file_name)
{
#if C_MAKE_PLATFORM_WINDOWS
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    LPWSTR utf16_file_name = c_make_c_string_utf8_to_utf16(temp_memory.memory, file_name);
    DWORD file_attributes = GetFileAttributes(utf16_file_name);

    c_make_end_temporary_memory(temp_memory);

    return ((file_attributes != INVALID_FILE_ATTRIBUTES) && !(file_attributes & FILE_ATTRIBUTE_DIRECTORY)) ? true : false;
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
    bool result = false;
    struct stat stats;

    if (!stat(file_name, &stats))
    {
        result = S_ISREG(stats.st_mode) ? true : false;
    }

    return result;
#endif
}

C_MAKE_DEF bool
c_make_directory_exists(const char *directory_name)
{
#if C_MAKE_PLATFORM_WINDOWS
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    LPWSTR utf16_directory_name = c_make_c_string_utf8_to_utf16(temp_memory.memory, directory_name);
    DWORD file_attributes = GetFileAttributes(utf16_directory_name);

    c_make_end_temporary_memory(temp_memory);

    return ((file_attributes != INVALID_FILE_ATTRIBUTES) && (file_attributes & FILE_ATTRIBUTE_DIRECTORY)) ? true : false;
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
    bool result = false;
    struct stat stats;

    if (!stat(directory_name, &stats))
    {
        result = S_ISDIR(stats.st_mode) ? true : false;
    }

    return result;
#endif
}

C_MAKE_DEF bool
c_make_create_directory(const char *directory_name)
{
#if C_MAKE_PLATFORM_WINDOWS
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    LPWSTR utf16_directory_name = c_make_c_string_utf8_to_utf16(temp_memory.memory, directory_name);

    if (!CreateDirectory(utf16_directory_name, 0))
    {
        c_make_end_temporary_memory(temp_memory);

        if (GetLastError() == ERROR_ALREADY_EXISTS)
        {
            return true;
        }

        return false;
    }

    c_make_end_temporary_memory(temp_memory);

    return true;
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
    if (!mkdir(directory_name, 0775))
    {
        return true;
    }

    if (errno == EEXIST)
    {
        return true;
    }

    return false;
#endif
}

C_MAKE_DEF bool
c_make_create_directory_recursively(const char *directory_name)
{
#if C_MAKE_PLATFORM_WINDOWS
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    LPWSTR utf16_directory_name = c_make_c_string_utf8_to_utf16(temp_memory.memory, directory_name);
    DWORD file_attributes = GetFileAttributes(utf16_directory_name);

    if ((file_attributes == INVALID_FILE_ATTRIBUTES) || !(file_attributes & FILE_ATTRIBUTE_DIRECTORY))
    {
        CMakeString parent_string = CMakeCString(directory_name);
        c_make_string_split_right_path_separator(&parent_string);

        if (parent_string.count > 0)
        {
            const char *parent_directory = c_make_string_to_c_string_with_memory(temp_memory.memory, parent_string);

            if (!c_make_create_directory_recursively(parent_directory))
            {
                c_make_end_temporary_memory(temp_memory);
                return false;
            }
        }

        if (!CreateDirectory(utf16_directory_name, 0) && (GetLastError() != ERROR_ALREADY_EXISTS))
        {
            c_make_end_temporary_memory(temp_memory);
            return false;
        }
    }

    c_make_end_temporary_memory(temp_memory);
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
    struct stat stats;

    if (stat(directory_name, &stats) || !S_ISDIR(stats.st_mode))
    {
        CMakeString parent_string = CMakeCString(directory_name);
        c_make_string_split_right_path_separator(&parent_string);

        if (parent_string.count > 0)
        {
            CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

            const char *parent_directory = c_make_string_to_c_string_with_memory(temp_memory.memory, parent_string);
            bool result = c_make_create_directory_recursively(parent_directory);

            c_make_end_temporary_memory(temp_memory);

            if (!result)
            {
                return false;
            }
        }

        if (mkdir(directory_name, 0775) && (errno != EEXIST))
        {
            return false;
        }
    }
#endif

    return true;
}

C_MAKE_DEF bool
c_make_read_entire_file(const char *file_name, CMakeString *content)
{
#if C_MAKE_PLATFORM_WINDOWS
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    LPWSTR utf16_file_name = c_make_c_string_utf8_to_utf16(temp_memory.memory, file_name);
    HANDLE file = CreateFile(utf16_file_name, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);

    c_make_end_temporary_memory(temp_memory);

    if (file == INVALID_HANDLE_VALUE)
    {
        return false;
    }

    LARGE_INTEGER file_size;

    if (!GetFileSizeEx(file, &file_size))
    {
        CloseHandle(file);
        return false;
    }

    size_t public_used = c_make_memory_get_used(&_c_make_context.public_memory);

    content->count = file_size.QuadPart;
    content->data = (char *) c_make_memory_allocate(&_c_make_context.public_memory, content->count + 1);

    size_t index = 0;

    while (index < content->count)
    {
        DWORD bytes_read = 0;
        if (!ReadFile(file, content->data + index, content->count - index, &bytes_read, 0))
        {
            c_make_memory_set_used(&_c_make_context.public_memory, public_used);
            CloseHandle(file);
            return false;
        }

        index += bytes_read;
    }

    content->data[content->count] = 0;

    CloseHandle(file);
    return true;
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
    int fd = open(file_name, O_RDONLY);

    if (fd >= 0)
    {
        struct stat stats;

        if (fstat(fd, &stats) < 0)
        {
            close(fd);
            return false;
        }

        size_t public_used = c_make_memory_get_used(&_c_make_context.public_memory);

        content->count = stats.st_size;
        content->data = (char *) c_make_memory_allocate(&_c_make_context.public_memory, content->count + 1);

        size_t index = 0;

        while (index < content->count)
        {
            ssize_t read_bytes = read(fd, content->data + index, content->count - index);

            if (read_bytes < 0)
            {
                c_make_memory_set_used(&_c_make_context.public_memory, public_used);
                close(fd);
                return false;
            }

            index += read_bytes;
        }

        content->data[content->count] = 0;

        close(fd);
        return true;
    }
    else
    {
        return false;
    }
#endif
}

C_MAKE_DEF bool
c_make_write_entire_file(const char *file_name, CMakeString content)
{
#if C_MAKE_PLATFORM_WINDOWS
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    LPWSTR utf16_file_name = c_make_c_string_utf8_to_utf16(temp_memory.memory, file_name);
    HANDLE file = CreateFile(utf16_file_name, GENERIC_WRITE, 0, 0,
                             CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);

    c_make_end_temporary_memory(temp_memory);

    if (file == INVALID_HANDLE_VALUE)
    {
        return false;
    }

    while (content.count)
    {
        DWORD bytes_written = 0;
        if (!WriteFile(file, content.data, content.count, &bytes_written, 0))
        {
            CloseHandle(file);
            return false;
        }

        content.data += bytes_written;
        content.count -= bytes_written;
    }

    CloseHandle(file);
    return true;
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
    int fd = open(file_name, O_WRONLY | O_TRUNC | O_CREAT, 0664);

    if (fd >= 0)
    {
        while (content.count)
        {
            ssize_t written_bytes = write(fd, content.data, content.count);

            if (written_bytes < 0)
            {
                close(fd);
                return false;
            }

            content.data += written_bytes;
            content.count -= written_bytes;
        }

        close(fd);
        return true;
    }
    else
    {
        return false;
    }
#endif
}

C_MAKE_DEF bool
c_make_copy_file(const char *src_file_name, const char *dst_file_name)
{
#if C_MAKE_PLATFORM_WINDOWS
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    LPWSTR utf16_src_file_name = c_make_c_string_utf8_to_utf16(temp_memory.memory, src_file_name);
    LPWSTR utf16_dst_file_name = c_make_c_string_utf8_to_utf16(temp_memory.memory, dst_file_name);

    if (!CopyFile(utf16_src_file_name, utf16_dst_file_name, FALSE))
    {
        c_make_end_temporary_memory(temp_memory);
        return false;
    }

    c_make_end_temporary_memory(temp_memory);

    return true;
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
    int src_fd = open(src_file_name, O_RDONLY);

    if (src_fd < 0)
    {
        c_make_log(CMakeLogLevelError, "[copy_file] could not open file '%s': %s\n", src_file_name, strerror(errno));
        return false;
    }

    struct stat stats;

    if (fstat(src_fd, &stats) < 0)
    {
        c_make_log(CMakeLogLevelError, "[copy_file] could not get file stats on '%s': %s\n", src_file_name, strerror(errno));
        close(src_fd);
        return false;
    }

    size_t src_file_size = stats.st_size;

    int dst_fd = open(dst_file_name, O_WRONLY | O_TRUNC | O_CREAT, stats.st_mode);

    if (dst_fd < 0)
    {
        c_make_log(CMakeLogLevelError, "[copy_file] could not create file '%s': %s\n", dst_file_name, strerror(errno));
        close(src_fd);
        return false;
    }

    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    void *copy_buffer = c_make_memory_allocate(temp_memory.memory, 4096);

    size_t index = 0;

    while (index < src_file_size)
    {
        size_t remaining_size = src_file_size - index;
        size_t size_to_read = 4096;

        if (remaining_size < size_to_read)
        {
            size_to_read = remaining_size;
        }

        ssize_t read_bytes = read(src_fd, copy_buffer, size_to_read);

        if ((read_bytes < 0) || ((size_t) read_bytes != size_to_read))
        {
            c_make_end_temporary_memory(temp_memory);
            close(src_fd);
            close(dst_fd);
            return false;
        }

        ssize_t written_bytes = write(dst_fd, copy_buffer, size_to_read);

        if ((written_bytes < 0) || ((size_t) written_bytes != size_to_read))
        {
            c_make_end_temporary_memory(temp_memory);
            close(src_fd);
            close(dst_fd);
            return false;
        }

        index += size_to_read;
    }

    c_make_end_temporary_memory(temp_memory);

    close(dst_fd);
    close(src_fd);
    return true;
#endif
}

C_MAKE_DEF bool
c_make_rename_file(const char *old_file_name, const char *new_file_name)
{
#if C_MAKE_PLATFORM_WINDOWS
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    LPWSTR utf16_old_file_name = c_make_c_string_utf8_to_utf16(temp_memory.memory, old_file_name);
    LPWSTR utf16_new_file_name = c_make_c_string_utf8_to_utf16(temp_memory.memory, new_file_name);

    bool result =
        MoveFileEx(utf16_old_file_name, utf16_new_file_name, MOVEFILE_REPLACE_EXISTING) ? true : false;

    c_make_end_temporary_memory(temp_memory);

    return result;
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
    if (rename(old_file_name, new_file_name))
    {
        return false;
    }

    return true;
#endif
}

C_MAKE_DEF bool
c_make_delete_file(const char *file_name)
{
#if C_MAKE_PLATFORM_WINDOWS
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    LPWSTR utf16_file_name = c_make_c_string_utf8_to_utf16(temp_memory.memory, file_name);

    bool result = DeleteFile(utf16_file_name) ? true : false;

    if (!result && (GetLastError() == ERROR_FILE_NOT_FOUND))
    {
        result = true;
    }

    c_make_end_temporary_memory(temp_memory);

    return result;
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
    if (unlink(file_name))
    {
        // TODO: also handle ENOTDIR?
        if (errno == ENOENT)
        {
            return true;
        }

        return false;
    }

    return true;
#endif
}

C_MAKE_DEF bool
c_make_delete_directory(const char *directory_name)
{
#if C_MAKE_PLATFORM_WINDOWS
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    LPWSTR utf16_directory_name = c_make_c_string_utf8_to_utf16(temp_memory.memory, directory_name);

    bool result = RemoveDirectory(utf16_directory_name) ? true : false;

    // TODO: ERROR_PATH_NOT_FOUND
    if (!result && (GetLastError() == ERROR_FILE_NOT_FOUND))
    {
        result = true;
    }

    c_make_end_temporary_memory(temp_memory);

    return result;
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
    if (rmdir(directory_name))
    {
        // TODO: also handle ENOTDIR?
        if (errno == ENOENT)
        {
            return true;
        }

        return false;
    }

    return true;
#endif
}

C_MAKE_DEF bool
c_make_delete_directory_recursively(const char *directory_name)
{
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    bool result = false;

    CMakeDirectory *dir = c_make_directory_open(temp_memory.memory, directory_name);

    if (dir)
    {
        result = true;

        CMakeDirectoryEntry *entry;

        while ((entry = c_make_directory_get_next_entry(temp_memory.memory, dir)))
        {
            size_t memory_used = c_make_memory_get_used(temp_memory.memory);

            switch (entry->type)
            {
                case CMakeFileTypeDirectory:
                {
                    if (!c_make_strings_are_equal(entry->name, CMakeStringLiteral(".")) &&
                        !c_make_strings_are_equal(entry->name, CMakeStringLiteral("..")))
                    {
                        if (!c_make_delete_directory_recursively(c_make_c_string_path_concat_with_memory(temp_memory.memory, directory_name, c_make_string_to_c_string_with_memory(temp_memory.memory, entry->name))))
                        {
                            result = false;
                        }
                    }
                } break;

                case CMakeFileTypeRegular:
                case CMakeFileTypeOther:
                {
                    if (!c_make_delete_file(c_make_c_string_path_concat_with_memory(temp_memory.memory, directory_name, c_make_string_to_c_string_with_memory(temp_memory.memory, entry->name))))
                    {
                        result = false;
                    }
                } break;
            }

            c_make_memory_set_used(temp_memory.memory, memory_used);
        }
    }

    c_make_end_temporary_memory(temp_memory);

    if (result)
    {
        result = c_make_delete_directory(directory_name);
    }

    return result;
}

C_MAKE_DEF bool
c_make_download_file(const char *target_file_name, const char *url)
{
    CMakeString url_string = CMakeCString(url);
    CMakeString file_name = c_make_string_split_right_path_separator(&url_string);

    c_make_log(CMakeLogLevelInfo, "download '%" CMakeStringFmt "'\n", CMakeStringArg(file_name));

    const char *curl = c_make_get_executable("curl_executable", "curl" CMakeIfWindows(".exe"));

    if (!curl)
    {
        c_make_log(CMakeLogLevelError, "[download_file] could not find 'curl'; try setting curl_executable to its path\n");
        return false;
    }

    CMakeCommand cmd = CMakeCommandInit;
    c_make_command_append(&cmd, curl, "-fL", "-o", target_file_name, url);
    return c_make_process_wait(c_make_command_run(&cmd, false, 0, 0, 0, 0));
}

C_MAKE_DEF bool
c_make_extract_archive(const char *target_directory, const char *archive)
{
    CMakeString archive_string = CMakeCString(archive);
    CMakeString file_name = c_make_string_split_right_path_separator(&archive_string);

    c_make_log(CMakeLogLevelInfo, "extract '%" CMakeStringFmt "'\n", CMakeStringArg(file_name));

    const char *tar = c_make_get_executable("tar_executable", "tar" CMakeIfWindows(".exe"));

    if (!tar)
    {
        c_make_log(CMakeLogLevelError, "[extract_archive] could not find 'tar'; try setting tar_executable to its path\n");
        return false;
    }

    CMakeCommand cmd = CMakeCommandInit;
    c_make_command_append(&cmd, tar, "-xf", archive, "-C", target_directory);
    return c_make_process_wait(c_make_command_run(&cmd, false, 0, 0, 0, 0));
}

C_MAKE_DEF bool
c_make_download_and_extract_archive(const char *target_directory, const char *archive, const char *url)
{
    if (!c_make_file_exists(archive) && !c_make_download_file(archive, url))
    {
        return false;
    }

    return c_make_extract_archive(target_directory, archive);
}

C_MAKE_DEF bool
c_make_string_path_is_absolute(CMakeString path)
{
    if (c_make_string_starts_with(path, CMakeStringLiteral("/")))
    {
        return true;
    }

    if ((path.count >= 3) &&
        (path.data[1] == ':') &&
        (((path.data[0] >= 'a') && (path.data[0] <= 'z')) ||
         ((path.data[0] >= 'A') && (path.data[0] <= 'Z'))) &&
        ((path.data[2] == '\\') || (path.data[2] == '/')))
    {
        return true;
    }

    return false;
}

C_MAKE_DEF bool
c_make_c_string_path_is_absolute(const char *path)
{
    return c_make_string_path_is_absolute(CMakeCString(path));
}

C_MAKE_DEF bool
c_make_has_slash_or_backslash(const char *path)
{
    if (path)
    {
        while (*path)
        {
            if ((*path == '/') || (*path == '\\'))
            {
                return true;
            }

            path += 1;
        }

        return false;
    }
    else
    {
        return false;
    }
}

C_MAKE_DEF CMakeString
c_make_get_environment_variable(CMakeMemory *memory, const char *variable_name)
{
    CMakeString result = CMakeStringEmpty;

#if C_MAKE_PLATFORM_WINDOWS
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(1, &memory);

    wchar_t *utf16_variable_name = c_make_c_string_utf8_to_utf16(temp_memory.memory, variable_name);
    DWORD variable_size = GetEnvironmentVariable(utf16_variable_name, 0, 0);

    if (variable_size > 0)
    {
        wchar_t *variable = (wchar_t *) c_make_memory_allocate(temp_memory.memory, sizeof(wchar_t) * variable_size);
        DWORD ret = GetEnvironmentVariable(utf16_variable_name, variable, variable_size);

        if ((ret > 0) && (ret < variable_size))
        {
            result = c_make_string_utf16_to_utf8(memory, variable, ret);
        }
    }

    c_make_end_temporary_memory(temp_memory);
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
    (void) memory;

    char *variable = getenv(variable_name);

    if (variable)
    {
        result = CMakeCString(variable);
    }
#endif

    return result;
}

C_MAKE_DEF CMakeString
c_make_get_current_working_directory(CMakeMemory *memory)
{
    CMakeString result = CMakeStringEmpty;

    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(1, &memory);

#if C_MAKE_PLATFORM_WINDOWS
    DWORD buffer_size = 4096;
    wchar_t *buffer = (wchar_t *) c_make_memory_allocate(temp_memory.memory, sizeof(wchar_t) * buffer_size);

    DWORD count = GetCurrentDirectory(buffer_size, buffer);

    if (count)
    {
        result = c_make_string_utf16_to_utf8(memory, buffer, count);
    }
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
    size_t buffer_size = 4096;
    char *buffer = (char *) c_make_memory_allocate(temp_memory.memory, buffer_size);

    if (getcwd(buffer, buffer_size))
    {
        result = c_make_copy_string(memory, CMakeCString(buffer));
    }
#endif

    c_make_end_temporary_memory(temp_memory);

    return result;
}

C_MAKE_DEF CMakeString
c_make_get_real_path(CMakeMemory *memory, CMakeString path)
{
    CMakeString result = CMakeStringEmpty;

    if (c_make_strings_are_equal(path, CMakeStringLiteral("~")) ||
        c_make_string_starts_with(path, CMakeStringLiteral("~/")) ||
        c_make_string_starts_with(path, CMakeStringLiteral("~\\")))
    {
        CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(1, &memory);

        CMakeString home_directory;

#if C_MAKE_PLATFORM_WINDOWS
        home_directory = c_make_get_environment_variable(temp_memory.memory, "USERPROFILE");

        if (!home_directory.count)
#endif
        {
            home_directory = c_make_get_environment_variable(temp_memory.memory, "HOME");
        }

        if (home_directory.count)
        {
            path.count -= 1;
            path.data  += 1;

            result = c_make_string_path_concat_with_memory(memory, home_directory, path);
        }

        c_make_end_temporary_memory(temp_memory);
    }
    else if (!c_make_string_path_is_absolute(path))
    {
        CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(1, &memory);

        CMakeString working_directory = c_make_get_current_working_directory(temp_memory.memory);
        result = c_make_string_path_concat_with_memory(memory, working_directory, path);

        c_make_end_temporary_memory(temp_memory);
    }
    else
    {
        result = c_make_copy_string(memory, path);
    }

    return result;
}

C_MAKE_DEF const char *
c_make_find_program_with_memory(CMakeMemory *memory, const char *program_name)
{
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(1, &memory);
    CMakeString paths = c_make_get_environment_variable(temp_memory.memory, "PATH");

    size_t memory_used = c_make_memory_get_used(memory);
    size_t temp_memory_used = c_make_memory_get_used(temp_memory.memory);

    while (paths.count)
    {
#if C_MAKE_PLATFORM_WINDOWS
        char *path = c_make_string_to_c_string_with_memory(temp_memory.memory, c_make_string_split_left(&paths, ';'));
#elif C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_FREEBSD || C_MAKE_PLATFORM_LINUX || C_MAKE_PLATFORM_MACOS
        char *path = c_make_string_to_c_string_with_memory(temp_memory.memory, c_make_string_split_left(&paths, ':'));
#endif

        char *full_path = c_make_c_string_path_concat_with_memory(memory, path, program_name);

        c_make_memory_set_used(temp_memory.memory, temp_memory_used);

        // TODO: is executable?
        if (c_make_file_exists(full_path))
        {
            c_make_end_temporary_memory(temp_memory);
            return full_path;
        }

        c_make_memory_set_used(memory, memory_used);
    }

    c_make_end_temporary_memory(temp_memory);

    return 0;
}

C_MAKE_DEF const char *
c_make_get_executable(const char *config_name, const char *fallback_executable)
{
    CMakeConfigValue value = c_make_config_get(config_name);
    const char *result = 0;

    if (value.is_valid)
    {
        result = value.val;

        if (!c_make_has_slash_or_backslash(result))
        {
            result = c_make_find_program(result);
        }
    }
    else
    {
        result = c_make_find_program(fallback_executable);
    }

    if (!result)
    {
        c_make_log(CMakeLogLevelWarning, "[get_executable] could not find executable '%s'\n", fallback_executable);
    }

    return result;
}

C_MAKE_DEF CMakeString
c_make_string_concat_va(CMakeMemory *memory, size_t count, ...)
{
    CMakeString result = CMakeStringEmpty;

    va_list args;
    va_start(args, count);

    for (size_t i = 0; i < count; i += 1)
    {
        CMakeString str = va_arg(args, CMakeString);
        result.count += str.count;
    }

    va_end(args);

    result.data = (char *) c_make_memory_allocate(memory, result.count + 1);
    char *dst = result.data;

    va_start(args, count);

    for (size_t i = 0; i < count; i += 1)
    {
        CMakeString str = va_arg(args, CMakeString);

        for (size_t j = 0; j < str.count; j += 1)
        {
            *dst++ = str.data[j];
        }
    }

    va_end(args);

    result.data[result.count] = 0;

    return result;
}

C_MAKE_DEF CMakeString
c_make_string_path_concat_va(CMakeMemory *memory, size_t count, ...)
{
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(1, &memory);

    CMakeString *strings = (CMakeString *) c_make_memory_allocate(temp_memory.memory, count * sizeof(*strings));

    va_list args;
    va_start(args, count);

    for (size_t i = 0; i < count; i += 1)
    {
        strings[i] = va_arg(args, CMakeString);
    }

    va_end(args);

    CMakeString result = c_make_path_concat(memory, count, strings);

    c_make_end_temporary_memory(temp_memory);

    return result;
}

C_MAKE_DEF char *
c_make_c_string_concat_va(CMakeMemory *memory, size_t count, ...)
{
    size_t length = 1;

    va_list args;
    va_start(args, count);

    for (size_t i = 0; i < count; i += 1)
    {
        const char *str = va_arg(args, const char *);
        length += c_make_get_c_string_length(str);
    }

    va_end(args);

    char *result = (char *) c_make_memory_allocate(memory, length);
    char *dst = result;

    va_start(args, count);

    for (size_t i = 0; i < count; i += 1)
    {
        const char *str = va_arg(args, const char *);
        while (*str) *dst++ = *str++;
    }

    va_end(args);

    *dst = 0;

    return result;
}

C_MAKE_DEF char *
c_make_c_string_path_concat_va(CMakeMemory *memory, size_t count, ...)
{
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(1, &memory);

    CMakeString *strings = (CMakeString *) c_make_memory_allocate(temp_memory.memory, count * sizeof(*strings));

    va_list args;
    va_start(args, count);

    for (size_t i = 0; i < count; i += 1)
    {
        const char *str = va_arg(args, const char *);
        strings[i] = CMakeCString(str);
    }

    va_end(args);

    CMakeString result = c_make_path_concat(memory, count, strings);

    c_make_end_temporary_memory(temp_memory);

    return result.data;
}

static size_t
__c_make_process_wait(CMakeProcessId process_id)
{
    if (process_id == CMakeInvalidProcessId)
    {
        return -1;
    }

    size_t index = _c_make_context.process_group.count;

    for (size_t i = 0; i < _c_make_context.process_group.count; i += 1)
    {
        if (_c_make_context.process_group.items[i].id == process_id)
        {
            index = i;
            break;
        }
    }

    if (index < _c_make_context.process_group.count)
    {
        CMakeProcess *process = _c_make_context.process_group.items + index;

        if (!process->exited)
        {
            process->exited = true;

#if C_MAKE_PLATFORM_WINDOWS
            DWORD wait_result = WaitForSingleObject(process_id, INFINITE);

            if (wait_result == WAIT_FAILED)
            {
                process->succeeded = false;
                // TODO: log error
            }
            else
            {
                DWORD exit_code = 0;

                if (!GetExitCodeProcess(process_id, &exit_code))
                {
                    process->succeeded = false;
                    // TODO: log error
                }

                if (exit_code != 0)
                {
                    process->succeeded = false;
                    // TODO: log that the process has exited with an error code
                    // TODO: What to return here? false or true?
                }

                CloseHandle(process_id);
            }
#else
            for (;;)
            {
                int status;

                if (waitpid(process_id, &status, 0) < 0)
                {
                    process->succeeded = false;
                    // TODO: log error
                    break;
                }

                if (WIFEXITED(status))
                {
                    int exit_code = WEXITSTATUS(status);

                    if (exit_code != 0)
                    {
                        process->succeeded = false;
                        // TODO: log that the process has exited with an error code
                        // TODO: What to return here? false or true?
                    }

                    break;
                }

                if (WIFSIGNALED(status))
                {
                    process->succeeded = false;
                    // TODO: log the signal that terminated the child
                    break;
                }
            }
#endif
        }
    }

    return index;
}

C_MAKE_DEF CMakeProcessId
c_make_command_run_with_options(CMakeCommand *command, CMakeRunOptions options)
{
    if (!command || (command->count == 0))
    {
        c_make_log(CMakeLogLevelError, "[command_run] command is empty\n");
        return CMakeInvalidProcessId;
    }

    if (_c_make_context.verbose)
    {
        CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

        CMakeString command_string = c_make_command_to_string(temp_memory.memory, *command);
        c_make_log(CMakeLogLevelRaw, "%" CMakeStringFmt "\n", CMakeStringArg(command_string));

        c_make_end_temporary_memory(temp_memory);
    }

    for (size_t i = 0; i < command->count; i += 1)
    {
        if (!command->items[i])
        {
            CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

            CMakeString command_string = c_make_command_to_string(temp_memory.memory, *command);
            c_make_log(CMakeLogLevelError, "[command_run] command has a NULL argument at index %zu: %" CMakeStringFmt "\n", i, CMakeStringArg(command_string));

            c_make_end_temporary_memory(temp_memory);
            return CMakeInvalidProcessId;
        }
    }

    if (!options.memory)
    {
        options.memory = &_c_make_context.public_memory;
    }

    CMakeProcessId process_id;

#if C_MAKE_PLATFORM_WINDOWS
    STARTUPINFO start_info = { 0 };
    start_info.cb = sizeof(start_info);
    start_info.hStdError  = GetStdHandle(STD_ERROR_HANDLE);
    start_info.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    start_info.hStdInput  = GetStdHandle(STD_INPUT_HANDLE);
    start_info.dwFlags    = STARTF_USESTDHANDLES;

    SECURITY_ATTRIBUTES security_attributes = { 0 };
    security_attributes.nLength              = sizeof(security_attributes);
    security_attributes.lpSecurityDescriptor = 0;
    security_attributes.bInheritHandle       = TRUE;

    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    CMakeString command_line = c_make_command_to_string(temp_memory.memory, *command);

    int wide_command_line_size = 2 * command_line.count;
    LPWSTR wide_command_line = (LPWSTR) c_make_memory_allocate(temp_memory.memory, wide_command_line_size);

    int wide_count = MultiByteToWideChar(CP_UTF8, 0, command_line.data, command_line.count, wide_command_line, wide_command_line_size);
    wide_command_line[wide_count] = 0;

    HANDLE stdout_read, stdout_write, stderr_read, stderr_write;
    bool read_stdout = false, read_stderr = false;
    size_t stdout_allocated = 0, stderr_allocated = 0;

    if (options.stdout_str)
    {
        if (!CreatePipe(&stdout_read, &stdout_write, &security_attributes, 0))
        {
            c_make_end_temporary_memory(temp_memory);
            c_make_log(CMakeLogLevelError, "[command_run] could not create pipe for stdout\n");
            return CMakeInvalidProcessId;
        }

        if (!SetHandleInformation(stdout_read, HANDLE_FLAG_INHERIT, 0))
        {
            c_make_end_temporary_memory(temp_memory);
            c_make_log(CMakeLogLevelError, "[command_run] could not create pipe for stdout\n");

            CloseHandle(stdout_read);
            CloseHandle(stdout_write);

            return CMakeInvalidProcessId;
        }

        start_info.hStdOutput = stdout_write;

        read_stdout = true;
        options.stdout_str->count = 0;
        options.stdout_str->data  = 0;
    }

    if (options.stderr_str)
    {
        if (!CreatePipe(&stderr_read, &stderr_write, &security_attributes, 0))
        {
            c_make_end_temporary_memory(temp_memory);
            c_make_log(CMakeLogLevelError, "[command_run] could not create pipe for stderr\n");

            if (options.stdout_str)
            {
                CloseHandle(stdout_read);
                CloseHandle(stdout_write);
            }

            return CMakeInvalidProcessId;
        }

        if (!SetHandleInformation(stderr_read, HANDLE_FLAG_INHERIT, 0))
        {
            c_make_end_temporary_memory(temp_memory);
            c_make_log(CMakeLogLevelError, "[command_run] could not create pipe for stderr\n");

            if (options.stdout_str)
            {
                CloseHandle(stdout_read);
                CloseHandle(stdout_write);
            }

            CloseHandle(stderr_read);
            CloseHandle(stderr_write);

            return CMakeInvalidProcessId;
        }

        start_info.hStdError = stderr_write;

        read_stderr = true;
        options.stderr_str->count = 0;
        options.stderr_str->data  = 0;
    }

    LPCWSTR working_directory = 0;

    if (options.working_directory)
    {
        working_directory = c_make_c_string_utf8_to_utf16(temp_memory.memory, options.working_directory);
    }

    PROCESS_INFORMATION process_info = { 0 };

    BOOL result = CreateProcess(0, wide_command_line, 0, 0, TRUE, 0, 0, working_directory, &start_info, &process_info);

    c_make_end_temporary_memory(temp_memory);

    if (options.stdout_str)
    {
        CloseHandle(stdout_write);
    }

    if (options.stderr_str)
    {
        CloseHandle(stderr_write);
    }

    if (!result)
    {
        CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

        CMakeString command_string = c_make_command_to_string(temp_memory.memory, *command);
        c_make_log(CMakeLogLevelError, "could not run command (GetLastError = %lu): %" CMakeStringFmt "\n", GetLastError(), CMakeStringArg(command_string));

        c_make_end_temporary_memory(temp_memory);

        if (options.stdout_str)
        {
            CloseHandle(stdout_read);
        }

        if (options.stderr_str)
        {
            CloseHandle(stderr_read);
        }

        return CMakeInvalidProcessId;
    }

    CloseHandle(process_info.hThread);

    process_id = process_info.hProcess;

    while (read_stdout || read_stderr)
    {
        if (read_stdout)
        {
            if ((stdout_allocated - options.stdout_str->count) < 256)
            {
                options.stdout_str->data = (char *) c_make_memory_reallocate(options.memory, options.stdout_str->data, stdout_allocated, stdout_allocated + 256);
                stdout_allocated += 256;
                read_stdout = (options.stdout_str->data != 0);
            }

            if (read_stdout)
            {
                DWORD bytes_read = 0;

                if (ReadFile(stdout_read, options.stdout_str->data + options.stdout_str->count, stdout_allocated - options.stdout_str->count, &bytes_read, 0))
                {
                    options.stdout_str->count += bytes_read;
                }
                else
                {
                    read_stdout = false;
                }
            }
        }

        if (read_stderr)
        {
            if ((stderr_allocated - options.stderr_str->count) < 256)
            {
                options.stderr_str->data = (char *) c_make_memory_reallocate(options.memory, options.stderr_str->data, stderr_allocated, stderr_allocated + 256);
                stderr_allocated += 256;
                read_stderr = (options.stderr_str->data != 0);
            }

            if (read_stderr)
            {
                DWORD bytes_read = 0;

                if (ReadFile(stderr_read, options.stderr_str->data + options.stderr_str->count, stderr_allocated - options.stderr_str->count, &bytes_read, 0))
                {
                    options.stderr_str->count += bytes_read;
                }
                else
                {
                    read_stderr = false;
                }
            }
        }
    }

    if (options.stdout_str)
    {
        CloseHandle(stdout_read);
    }

    if (options.stderr_str)
    {
        CloseHandle(stderr_read);
    }
#else
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);
    char **command_line = (char **) c_make_memory_allocate(temp_memory.memory, (command->count + 1) * sizeof(char *));

    for (size_t i = 0; i < command->count; i += 1)
    {
        command_line[i] = (char *) command->items[i];
    }

    command_line[command->count] = 0;

    int stdout_pipe[2], stderr_pipe[2];
    bool read_stdout = false, read_stderr = false;
    size_t stdout_allocated = 0, stderr_allocated = 0;

    if (options.stdout_str)
    {
        if (pipe(stdout_pipe))
        {
            c_make_end_temporary_memory(temp_memory);
            c_make_log(CMakeLogLevelError, "[command_run] could not create pipe for stdout: %s\n", strerror(errno));
            return CMakeInvalidProcessId;
        }

        read_stdout = true;
        options.stdout_str->count = 0;
        options.stdout_str->data  = 0;
    }

    if (options.stderr_str)
    {
        if (pipe(stderr_pipe))
        {
            c_make_end_temporary_memory(temp_memory);
            c_make_log(CMakeLogLevelError, "[command_run] could not create pipe for stderr: %s\n", strerror(errno));

            if (options.stdout_str)
            {
                close(stdout_pipe[0]);
                close(stdout_pipe[1]);
            }

            return CMakeInvalidProcessId;
        }

        read_stderr = true;
        options.stderr_str->count = 0;
        options.stderr_str->data  = 0;
    }

    pid_t pid = fork();

    if (pid < 0)
    {
        CMakeString command_string = c_make_command_to_string(temp_memory.memory, *command);
        c_make_log(CMakeLogLevelError, "[command_run.fork] %s: %" CMakeStringFmt "\n", strerror(errno), CMakeStringArg(command_string));
        c_make_end_temporary_memory(temp_memory);

        if (options.stdout_str)
        {
            close(stdout_pipe[0]);
            close(stdout_pipe[1]);
        }

        if (options.stderr_str)
        {
            close(stderr_pipe[0]);
            close(stderr_pipe[1]);
        }

        return CMakeInvalidProcessId;
    }

    if (pid == 0)
    {
        if (read_stdout)
        {
            close(stdout_pipe[0]);
            dup2(stdout_pipe[1], STDOUT_FILENO);
        }

        if (read_stderr)
        {
            close(stderr_pipe[0]);
            dup2(stderr_pipe[1], STDERR_FILENO);
        }

        if (options.working_directory && chdir(options.working_directory))
        {
            CMakeString command_string = c_make_command_to_string(temp_memory.memory, *command);
            c_make_log(CMakeLogLevelError, "[command_run.chdir] '%s' - %s: %" CMakeStringFmt "\n", options.working_directory, strerror(errno), CMakeStringArg(command_string));
            exit(1);
        }

        int ret = execvp(command_line[0], command_line);

        if (ret < 0)
        {
            CMakeString command_string = c_make_command_to_string(temp_memory.memory, *command);
            c_make_log(CMakeLogLevelError, "[command_run.execvp] %s: %" CMakeStringFmt "\n", strerror(errno), CMakeStringArg(command_string));
            exit(1);
        }

        /* unreachable */
        return CMakeInvalidProcessId;
    }

    c_make_end_temporary_memory(temp_memory);

    process_id = pid;

    if (options.stdout_str)
    {
        close(stdout_pipe[1]);
    }

    if (options.stderr_str)
    {
        close(stderr_pipe[1]);
    }

    while (read_stdout || read_stderr)
    {
        if (read_stdout)
        {
            if ((stdout_allocated - options.stdout_str->count) < 256)
            {
                options.stdout_str->data = (char *) c_make_memory_reallocate(options.memory, options.stdout_str->data, stdout_allocated, stdout_allocated + 256);
                stdout_allocated += 256;
                read_stdout = (options.stdout_str->data != 0);
            }

            if (read_stdout)
            {
                size_t ret = read(stdout_pipe[0], options.stdout_str->data + options.stdout_str->count,
                                  stdout_allocated - options.stdout_str->count);

                if (ret > 0)
                {
                    options.stdout_str->count += ret;
                }
                else
                {
                    read_stdout = false;
                }
            }
        }

        if (read_stderr)
        {
            if ((stderr_allocated - options.stderr_str->count) < 256)
            {
                options.stderr_str->data = (char *) c_make_memory_reallocate(options.memory, options.stderr_str->data, stderr_allocated, stderr_allocated + 256);
                stderr_allocated += 256;
                read_stderr = (options.stderr_str->data != 0);
            }

            if (read_stderr)
            {
                size_t ret = read(stderr_pipe[0], options.stderr_str->data + options.stderr_str->count,
                                  stderr_allocated - options.stderr_str->count);

                if (ret > 0)
                {
                    options.stderr_str->count += ret;
                }
                else
                {
                    read_stderr = false;
                }
            }
        }
    }

    if (options.stdout_str)
    {
        close(stdout_pipe[0]);
    }

    if (options.stderr_str)
    {
        close(stderr_pipe[0]);
    }
#endif

    if (!options.no_reset)
    {
        command->count = 0;
    }

    if (_c_make_context.process_group.count == _c_make_context.process_group.allocated)
    {
        size_t old_count = _c_make_context.process_group.allocated;
        _c_make_context.process_group.allocated += 16;
        _c_make_context.process_group.items =
            (CMakeProcess *) c_make_memory_reallocate(&_c_make_context.permanent_memory,
                                                      _c_make_context.process_group.items,
                                                      old_count * sizeof(*_c_make_context.process_group.items),
                                                      _c_make_context.process_group.allocated * sizeof(*_c_make_context.process_group.items));
    }

    CMakeProcess *process = _c_make_context.process_group.items + _c_make_context.process_group.count;
    _c_make_context.process_group.count += 1;

    process->id = process_id;
    process->exited = false;
    process->succeeded = true;

    if (_c_make_context.sequential || options.stdout_str || options.stderr_str)
    {
        __c_make_process_wait(process_id);
    }

    return process_id;
}

C_MAKE_DEF bool
c_make_process_wait(CMakeProcessId process_id)
{
    size_t index = __c_make_process_wait(process_id);

    if (index < _c_make_context.process_group.count)
    {
        CMakeProcess *process = _c_make_context.process_group.items + index;

        assert(process->exited);
        bool succeeded = process->succeeded;
        _c_make_context.did_fail = !succeeded;

        _c_make_context.process_group.count -= 1;
        _c_make_context.process_group.items[index] = _c_make_context.process_group.items[_c_make_context.process_group.count];

        return succeeded;
    }
    else if (index == (size_t) -1)
    {
        _c_make_context.did_fail = true;
    }

    return false;
}

C_MAKE_DEF bool
c_make_process_wait_for_all(void)
{
    bool result = true;

    while (_c_make_context.process_group.count)
    {
        result = result & c_make_process_wait(_c_make_context.process_group.items[0].id);
    }

    return result;
}

#if defined(C_MAKE_NO_ENTRY_POINT)

C_MAKE_DEF void
c_make_add_default_info(CMakeInfoArray *commands_info, CMakeInfoArray *configs_info)
{
    (void) commands_info;
    (void) configs_info;
}

C_MAKE_DEF void
c_make_handle_default_commands(CMakeString command, size_t argument_count, CMakeString *arguments)
{
    (void) command;
    (void) argument_count;
    (void) arguments;
}

#else

static const CMakeInfo known_configs[] = {
    { CMakeStringConstant("android_aapt_executable")      , CMakeStringConstant("Path to the android aapt executable.")                             },
    { CMakeStringConstant("android_apksigner_executable") , CMakeStringConstant("Path to the android apksigner executable.")                        },
    { CMakeStringConstant("android_build_tools_root_path"), CMakeStringConstant("Path to the android sdk build tools.")                             },
    { CMakeStringConstant("android_build_tools_version")  , CMakeStringConstant("The version of the android sdk build tools.")                      },
    { CMakeStringConstant("android_d8_executable")        , CMakeStringConstant("Path to the android d8 executable.")                               },
    { CMakeStringConstant("android_ndk_root_path")        , CMakeStringConstant("Path to the android ndk.")                                         },
    { CMakeStringConstant("android_ndk_version")          , CMakeStringConstant("The version of the android ndk.")                                  },
    { CMakeStringConstant("android_platform_jar")         , CMakeStringConstant("Path to the android platforms 'android.jar'.")                     },
    { CMakeStringConstant("android_platforms_root_path")  , CMakeStringConstant("Path to the android sdk platforms.")                               },
    { CMakeStringConstant("android_platforms_version")    , CMakeStringConstant("The version of the android sdk platforms.")                        },
    { CMakeStringConstant("android_zipalign_executable")  , CMakeStringConstant("Path to the android zipalign executable.")                         },
    { CMakeStringConstant("build_type")                   , CMakeStringConstant("Build type. Either 'debug', 'reldebug' or 'release'.\n"
                                                                                "Default: 'debug'")                                                 },
    { CMakeStringConstant("host_ar")                      , CMakeStringConstant("Path to or name of the host archive/library program.")             },
    { CMakeStringConstant("host_c_compiler")              , CMakeStringConstant("Path to or name of the host c compiler.")                          },
    { CMakeStringConstant("host_cpp_compiler")            , CMakeStringConstant("Path to or name of the host c++ compiler.")                        },
    { CMakeStringConstant("install_prefix")               , CMakeStringConstant("Install prefix. Defaults to '/usr/local'.")                        },
    { CMakeStringConstant("java_jar_executable")          , CMakeStringConstant("Path to the java jar executable.")                                 },
    { CMakeStringConstant("java_jarsigner_executable")    , CMakeStringConstant("Path to the java jarsigner executable.")                           },
    { CMakeStringConstant("java_javac_executable")        , CMakeStringConstant("Path to the java compiler (javac).")                               },
    { CMakeStringConstant("java_keytool_executable")      , CMakeStringConstant("Path to the java keytool executable.")                             },
    { CMakeStringConstant("pkg_config_executable")        , CMakeStringConstant("Path to the pkg-config executable.")                               },
    { CMakeStringConstant("target_architecture")          , CMakeStringConstant("Architecture of the target. Either 'amd64', 'aarch64',\n"
                                                                                "'riscv64', 'wasm32' or 'wasm64'. The default is the\n"
                                                                                "host architecture.")                                               },
    { CMakeStringConstant("target_ar")                    , CMakeStringConstant("Path to or name of the target archive/library program.")           },
    { CMakeStringConstant("target_c_compiler")            , CMakeStringConstant("Path to or name of the target c compiler.")                        },
    { CMakeStringConstant("target_c_flags")               , CMakeStringConstant("Flags for the target c build.")                                    },
    { CMakeStringConstant("target_cpp_compiler")          , CMakeStringConstant("Path to or name of the target c++ compiler.")                      },
    { CMakeStringConstant("target_cpp_flags")             , CMakeStringConstant("Flags for the target c++ build.")                                  },
    { CMakeStringConstant("target_platform")              , CMakeStringConstant("Platform of the target. Either 'android', 'freebsd',\n"
                                                                                "'windows', 'linux', 'macos' or 'web'. The default is\n"
                                                                                "the host platform.")                                               },
    { CMakeStringConstant("visual_studio_root_path")      , CMakeStringConstant("Path to the visual studio install. This should be the directory\n"
                                                                                "in which you find 'VC\\Tools\\MSVC\\<version>'.\n")                },
    { CMakeStringConstant("visual_studio_version")        , CMakeStringConstant("The version of the visual studio install.")                        },
    { CMakeStringConstant("windows_sdk_rc_executable")    , CMakeStringConstant("Path to the windows resource compiler executable.")                },
    { CMakeStringConstant("windows_sdk_root_path")        , CMakeStringConstant("Path to the windows sdk. This should be the directory\n"
                                                                                "in which you find 'bin', 'Include' and 'Lib'.")                    },
    { CMakeStringConstant("windows_sdk_version")          , CMakeStringConstant("The version of the windows sdk.")                                  },
};

static bool
__c_make_store_config(const char *file_name, CMakeInfoArray *configs_info)
{
    // TODO: a string builder would be nice for this, a lot of copying is happening here...
    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);
    CMakeTemporaryMemory new_temp_memory;

    CMakeString config_string = CMakeStringLiteral("");

    for (size_t i = 0; i < _c_make_context.config.count; i += 1)
    {
        CMakeConfigEntry *entry = _c_make_context.config.items + i;

        CMakeInfo *info = 0;

        for (size_t j = 0; j < configs_info->count; j += 1)
        {
            if (c_make_strings_are_equal(configs_info->items[j].name, entry->key))
            {
                info = configs_info->items + j;
                break;
            }
        }

        if (info && info->desc.count)
        {
            CMakeString desc = info->desc;
            CMakeString line = c_make_string_split_left(&desc, '\n');

            new_temp_memory = c_make_begin_temporary_memory(1, &temp_memory.memory);

            if (i > 0)
            {
                config_string = c_make_string_concat_with_memory(new_temp_memory.memory, config_string,
                                                                 CMakeStringLiteral("\n# "), line,
                                                                 CMakeStringLiteral("\n"));
            }
            else
            {
                config_string = c_make_string_concat_with_memory(new_temp_memory.memory, config_string,
                                                                 CMakeStringLiteral("# "), line,
                                                                 CMakeStringLiteral("\n"));
            }

            c_make_end_temporary_memory(temp_memory);
            temp_memory = new_temp_memory;

            while (desc.count)
            {
                line = c_make_string_split_left(&desc, '\n');
                new_temp_memory = c_make_begin_temporary_memory(1, &temp_memory.memory);
                config_string = c_make_string_concat_with_memory(new_temp_memory.memory, config_string,
                                                                 CMakeStringLiteral("# "), line,
                                                                 CMakeStringLiteral("\n"));
                c_make_end_temporary_memory(temp_memory);
                temp_memory = new_temp_memory;
            }
        }

        new_temp_memory = c_make_begin_temporary_memory(1, &temp_memory.memory);
        config_string = c_make_string_concat_with_memory(new_temp_memory.memory, config_string,
                                                         entry->key, CMakeStringLiteral(" = \""),
                                                         entry->value, CMakeStringLiteral("\"\n"));
        c_make_end_temporary_memory(temp_memory);
        temp_memory = new_temp_memory;
    }

    bool result = c_make_write_entire_file(file_name, config_string);

    if (!result)
    {
        c_make_log(CMakeLogLevelError, "could not write config file '%s'\n", file_name);
    }

    c_make_end_temporary_memory(temp_memory);

    return result;
}

static void
__c_make_string_skip_whitespace(CMakeString *str)
{
    while (str->count && __c_make_string_contains_character(CMakeStringLiteral(" \t"), str->data[0]))
    {
        str->count -= 1;
        str->data += 1;
    }
}

static CMakeString
__c_make_string_parse_identifier(CMakeString *str)
{
    CMakeString result = *str;

    while (str->count && (((str->data[0] >= 'a') && (str->data[0] <= 'z')) ||
                          ((str->data[0] >= 'A') && (str->data[0] <= 'Z')) ||
                          ((str->data[0] >= '0') && (str->data[0] <= '9')) ||
                          (str->data[0] == '_')))
    {
        str->count -= 1;
        str->data += 1;
    }

    result.count = str->data - result.data;

    return result;
}

static bool
__c_make_load_config(const char *file_name)
{
    CMakeString config_string = CMakeStringEmpty;

    if (!c_make_read_entire_file(file_name, &config_string))
    {
        c_make_log(CMakeLogLevelError, "could not read config file '%s'\n", file_name);
        return false;
    }

    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);
    size_t memory_used = c_make_memory_get_used(temp_memory.memory);

    while (config_string.count)
    {
        CMakeString line = c_make_string_split_left(&config_string, '\n');
        __c_make_string_skip_whitespace(&line);
        CMakeString key = __c_make_string_parse_identifier(&line);
        __c_make_string_skip_whitespace(&line);

        if (line.count && (line.data[0] == '='))
        {
            line.count -= 1;
            line.data += 1;

            __c_make_string_skip_whitespace(&line);

            if (line.count && (line.data[0] == '\"'))
            {
                line.count -= 1;
                line.data += 1;

                CMakeString value = line;

                while (line.count && (line.data[0] != '\"'))
                {
                    line.count -= 1;
                    line.data += 1;
                }

                if (line.count)
                {
                    value.count = line.data - value.data;
                    c_make_memory_set_used(temp_memory.memory, memory_used);

                    c_make_config_set(c_make_string_to_c_string_with_memory(temp_memory.memory, key),
                                      c_make_string_to_c_string_with_memory(temp_memory.memory, value));
                }
            }
        }
    }

    c_make_end_temporary_memory(temp_memory);

    return true;
}

static void
__c_make_print_help(CMakeInfoArray *commands_info, CMakeInfoArray *configs_info)
{
    fprintf(stderr, "usage: %s <command> <build-directory> [--verbose] [--sequential] [<key>=\"<value>\" ...]\n", _c_make_context.program_name);
    fprintf(stderr, "\n");
    fprintf(stderr, "commands:\n");
    fprintf(stderr, "    setup                Create and configure a new build directory.\n");
    fprintf(stderr, "    build                Run the build target on the given build directory.\n");
    fprintf(stderr, "\n");

    if (commands_info->count > 0)
    {
        fprintf(stderr, "project commands:\n");
        for (size_t i = 0; i < commands_info->count; i += 1)
        {
            CMakeInfo *info = commands_info->items + i;
            CMakeString desc = info->desc;
            CMakeString line = c_make_string_split_left(&desc, '\n');

            fprintf(stderr, "    %-21.*s%" CMakeStringFmt "\n", CMakeStringArg(info->name), CMakeStringArg(line));

            while (desc.count)
            {
                line = c_make_string_split_left(&desc, '\n');
                fprintf(stderr, "                         %" CMakeStringFmt "\n", CMakeStringArg(line));
            }
        }
        fprintf(stderr, "\n");
    }

    fprintf(stderr, "options:\n");
    fprintf(stderr, "    --verbose            This will print out the configuration and all the\n");
    fprintf(stderr, "                         command lines that are executed.\n");
    fprintf(stderr, "    --sequential         This will make c_make_command_run wait for the command\n");
    fprintf(stderr, "                         to terminate. This effectively sequentializes the\n");
    fprintf(stderr, "                         build process.\n");
    fprintf(stderr, "\n");
    fprintf(stderr, "Every build directory has a configuration which is stored in 'c_make.txt'.\n");
    fprintf(stderr, "It consists of all the options that define a build. All options can be set\n");
    fprintf(stderr, "during the setup phase by passing one or multiple key+value pairs.\n");
    fprintf(stderr, "Or you can just edit the configuration file by hand. Any custom option you\n");
    fprintf(stderr, "want can be stored in there, but there are some options that have special\n");
    fprintf(stderr, "meaning to c_make:\n");
    fprintf(stderr, "\n");
    for (size_t i = 0; i < CMakeArrayCount(known_configs); i += 1)
    {
        const CMakeInfo *info = known_configs + i;
        CMakeString desc = info->desc;
        CMakeString line = c_make_string_split_left(&desc, '\n');

        fprintf(stderr, "    %-30.*s%" CMakeStringFmt "\n", CMakeStringArg(info->name), CMakeStringArg(line));

        while (desc.count)
        {
            line = c_make_string_split_left(&desc, '\n');
            fprintf(stderr, "                                  %" CMakeStringFmt "\n", CMakeStringArg(line));
        }
    }
    fprintf(stderr, "\n");

    if (configs_info->count > 0)
    {
        fprintf(stderr, "project configs:\n");
        for (size_t i = 0; i < configs_info->count; i += 1)
        {
            CMakeInfo *info = configs_info->items + i;
            CMakeString desc = info->desc;
            CMakeString line = c_make_string_split_left(&desc, '\n');

            fprintf(stderr, "    %-30.*s%" CMakeStringFmt "\n", CMakeStringArg(info->name), CMakeStringArg(line));

            while (desc.count)
            {
                line = c_make_string_split_left(&desc, '\n');
                fprintf(stderr, "                                  %" CMakeStringFmt "\n", CMakeStringArg(line));
            }
        }
        fprintf(stderr, "\n");
    }

    fprintf(stderr, "host platform: %s\n", c_make_get_platform_name(c_make_get_host_platform()));
    fprintf(stderr, "host architecture: %s\n", c_make_get_architecture_name(c_make_get_host_architecture()));
}

static size_t
__c_make_string_get_levenshtein_distance(CMakeString a, CMakeString b)
{
    size_t n = a.count + 1;
    size_t m = b.count + 1;

    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    size_t *d0 = (size_t *) c_make_memory_allocate(temp_memory.memory, 2 * n * sizeof(*d0));
    size_t *d1 = d0 + n;

    for (size_t j = 0; j < n; j += 1)
    {
        d0[j] = j;
    }

    for (size_t i = 1; i < m; i += 1)
    {
        d1[0] = i;

        for (size_t j = 1; j < n; j += 1)
        {
            d1[j] = d0[j - 1];

            if (a.data[j - 1] != b.data[i - 1])
            {
                if (d0[j]     < d1[j]) d1[j] = d0[j];
                if (d1[j - 1] < d1[j]) d1[j] = d1[j - 1];
                d1[j] += 1;
            }
        }

        size_t *tmp = d1;
        d1 = d0;
        d0 = tmp;
    }

    size_t result = d0[a.count];

    c_make_end_temporary_memory(temp_memory);

    return result;
}

static bool
__c_make_string_levenshtein_distance_is_in_1_to_n(CMakeString a, CMakeString b, size_t n)
{
    size_t distance;

    if (a.count < b.count)
    {
        distance = b.count - a.count;
    }
    else
    {
        distance = a.count - b.count;
    }

    if (distance <= n)
    {
        distance = __c_make_string_get_levenshtein_distance(a, b);

        if ((distance > 0) && (distance <= n))
        {
            return true;
        }
    }

    return false;
}

C_MAKE_DEF void
c_make_add_default_info(CMakeInfoArray *commands_info, CMakeInfoArray *configs_info)
{
    (void) configs_info;

    c_make_add_info(commands_info, CMakeStringLiteral("config"), CMakeStringLiteral("Print the configuration for the given build directory."));
    c_make_add_info(commands_info, CMakeStringLiteral("clean") , CMakeStringLiteral("Clean the build directory, while keeping the configuration."));
}

C_MAKE_DEF void
c_make_handle_default_commands(CMakeString command, size_t argument_count, CMakeString *arguments)
{
    (void) argument_count;
    (void) arguments;

    if (c_make_strings_are_equal(command, C_MAKE_COMMAND_SETUP) ||
        c_make_strings_are_equal(command, C_MAKE_COMMAND_BUILD))
    {
    }
    else if (c_make_strings_are_equal(command, CMakeStringLiteral("config")))
    {
        c_make_print_config();
    }
    else if (c_make_strings_are_equal(command, CMakeStringLiteral("clean")))
    {
        const char *build_path = c_make_get_build_path();
        c_make_log(CMakeLogLevelInfo, "clean '%s'\n", build_path);

        CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

        CMakeDirectory *dir = c_make_directory_open(temp_memory.memory, build_path);

        if (dir)
        {
            CMakeDirectoryEntry *entry;

            while ((entry = c_make_directory_get_next_entry(temp_memory.memory, dir)))
            {
                size_t memory_used = c_make_memory_get_used(temp_memory.memory);

                switch (entry->type)
                {
                    case CMakeFileTypeDirectory:
                    {
                        if (!c_make_strings_are_equal(entry->name, CMakeStringLiteral(".")) &&
                            !c_make_strings_are_equal(entry->name, CMakeStringLiteral("..")))
                        {
                            c_make_delete_directory_recursively(c_make_c_string_path_concat_with_memory(temp_memory.memory, build_path, c_make_string_to_c_string_with_memory(temp_memory.memory, entry->name)));
                        }
                    } break;

                    case CMakeFileTypeRegular:
                    case CMakeFileTypeOther:
                    {
                        if (!c_make_strings_are_equal(entry->name, CMakeStringLiteral("c_make.txt")) &&
                            !c_make_strings_are_equal(entry->name, CMakeStringLiteral(".gitignore")))
                        {
                            c_make_delete_file(c_make_c_string_path_concat_with_memory(temp_memory.memory, build_path, c_make_string_to_c_string_with_memory(temp_memory.memory, entry->name)));
                        }
                    } break;
                }

                c_make_memory_set_used(temp_memory.memory, memory_used);
            }
        }

        c_make_end_temporary_memory(temp_memory);
    }
    else
    {
        c_make_log(CMakeLogLevelWarning, "unknown command '%" CMakeStringFmt "'\n", CMakeStringArg(command));

        CMakeString default_commands[] = {
            CMakeStringConstant("setup"),
            CMakeStringConstant("build"),
        };

        for (size_t i = 0; i < CMakeArrayCount(default_commands); i += 1)
        {
            if (__c_make_string_levenshtein_distance_is_in_1_to_n(command, default_commands[i], 3))
            {
                c_make_log(CMakeLogLevelWarning, "   did you mean '%" CMakeStringFmt "'\n", CMakeStringArg(default_commands[i]));
            }
        }

        CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

        CMakeInfoArray commands_info = { 0, 0, 0, temp_memory.memory };
        CMakeInfoArray configs_info = { 0, 0, 0, temp_memory.memory };

        _c_make_info_(&commands_info, &configs_info);

        for (size_t i = 0; i < commands_info.count; i += 1)
        {
            if (__c_make_string_levenshtein_distance_is_in_1_to_n(command, commands_info.items[i].name, 3))
            {
                c_make_log(CMakeLogLevelWarning, "   did you mean '%" CMakeStringFmt "'\n", CMakeStringArg(commands_info.items[i].name));
            }
        }

        __c_make_print_help(&commands_info, &configs_info);

        c_make_end_temporary_memory(temp_memory);
    }
}

int main(int argument_count, char **arguments)
{
    _c_make_context.program_name = arguments[0];

    if (argument_count < 3)
    {
        CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

        CMakeInfoArray commands_info = { 0, 0, 0, temp_memory.memory };
        CMakeInfoArray configs_info = { 0, 0, 0, temp_memory.memory };

        _c_make_info_(&commands_info, &configs_info);
        __c_make_print_help(&commands_info, &configs_info);

        c_make_end_temporary_memory(temp_memory);
        return 2;
    }

    CMakeString command = CMakeCString(arguments[1]);
    const char *build_directory = arguments[2];

    CMakeTemporaryMemory temp_memory = c_make_begin_temporary_memory(0, 0);

    CMakeString executable_path;
    executable_path.count = 4096;
    executable_path.data = (char *) c_make_memory_allocate(temp_memory.memory, executable_path.count);

#if C_MAKE_PLATFORM_ANDROID || C_MAKE_PLATFORM_LINUX
    ssize_t readlink(const char *, char *, size_t);
    ssize_t ret = readlink("/proc/self/exe", executable_path.data, executable_path.count);

    if (ret > 0)
    {
        executable_path.count = ret;
        c_make_string_split_right(&executable_path, '/');
    }
    else
    {
        executable_path = c_make_get_current_working_directory(temp_memory.memory);
    }
#elif C_MAKE_PLATFORM_FREEBSD
    int sysctl_name[4] = { CTL_KERN, KERN_PROC, KERN_PROC_PATHNAME, -1 };
    size_t count = executable_path.count;
    int ret = sysctl(sysctl_name, 4, executable_path.data, &count, 0, 0);

    if (ret == 0)
    {
        executable_path.count = count;
        c_make_string_split_right(&executable_path, '/');
    }
    else
    {
        executable_path = c_make_get_current_working_directory(temp_memory.memory);
    }
#elif C_MAKE_PLATFORM_WINDOWS
    c_make_end_temporary_memory(temp_memory);
    temp_memory = c_make_begin_temporary_memory(0, 0);

    wchar_t *module_file_name = (wchar_t *) c_make_memory_allocate(temp_memory.memory, 2 * executable_path.count);
    DWORD ret = GetModuleFileName(0, module_file_name, executable_path.count);

    if (ret > 0)
    {
        executable_path = CMakeCString(c_make_c_string_utf16_to_utf8(temp_memory.memory, module_file_name, ret));
        c_make_string_split_right(&executable_path, '\\');
    }
    else
    {
        executable_path = c_make_get_current_working_directory(temp_memory.memory);
    }
#elif C_MAKE_PLATFORM_MACOS
    int ret = proc_pidpath(getpid(), executable_path.data, executable_path.count);

    if (ret > 0)
    {
        executable_path.count = ret;
        c_make_string_split_right(&executable_path, '/');
    }
    else
    {
        executable_path = c_make_get_current_working_directory(temp_memory.memory);
    }
#endif

    _c_make_context.build_path  = c_make_string_to_c_string_with_memory(&_c_make_context.permanent_memory,
                                                                        c_make_get_real_path(temp_memory.memory, CMakeCString(build_directory)));
    _c_make_context.source_path = c_make_string_to_c_string_with_memory(&_c_make_context.permanent_memory, executable_path);

    c_make_end_temporary_memory(temp_memory);

    for (int i = 3; i < argument_count; i += 1)
    {
        CMakeString argument = CMakeCString(arguments[i]);

        if (c_make_strings_are_equal(argument, CMakeStringLiteral("--verbose")))
        {
            _c_make_context.verbose = true;
        }
        else if (c_make_strings_are_equal(argument, CMakeStringLiteral("--sequential")))
        {
            _c_make_context.sequential = true;
        }
    }

    const char *c_make_executable_file = "c_make" CMakeIfWindows(".exe");
#ifdef __cplusplus
    const char *c_make_source_file = "c_make.cpp";
#else
    const char *c_make_source_file = "c_make.c";
#endif

    c_make_executable_file = c_make_c_string_path_concat(_c_make_context.source_path, c_make_executable_file);
    c_make_source_file = c_make_c_string_path_concat(_c_make_context.source_path, c_make_source_file);

    const char *c_make_source_files[] = { c_make_source_file, __FILE__ };

    if (c_make_needs_rebuild(c_make_executable_file, CMakeArrayCount(c_make_source_files), c_make_source_files))
    {
        size_t public_used = c_make_memory_get_used(&_c_make_context.public_memory);

        char *c_make_temp_file = c_make_c_string_concat(c_make_executable_file, ".orig");
        c_make_rename_file(c_make_executable_file, c_make_temp_file);

#if C_MAKE_PLATFORM_WINDOWS
        CMakeSoftwarePackage visual_studio, windows_sdk;

        c_make_find_visual_studio(&visual_studio);
        c_make_find_windows_sdk(&windows_sdk);
#endif

#ifdef __cplusplus
        const char *compiler = c_make_get_host_cpp_compiler();
#else
        const char *compiler = c_make_get_host_c_compiler();
#endif

        CMakeCommand cmd = CMakeCommandInit;
        c_make_command_append(&cmd, compiler);

        if (c_make_compiler_is_msvc(compiler))
        {
            c_make_command_append_msvc_compiler_flags(&cmd);
            c_make_command_append(&cmd, "-nologo");
        }

#ifdef C_MAKE_INCLUDE_PATH
        c_make_command_append(&cmd, "-I" CMakeStr(C_MAKE_INCLUDE_PATH));
        c_make_command_append(&cmd, "-DC_MAKE_INCLUDE_PATH=" CMakeStr(C_MAKE_INCLUDE_PATH));
#endif
#ifdef C_MAKE_COMPILER_FLAGS
        c_make_command_append_command_line(&cmd, CMakeStr(C_MAKE_COMPILER_FLAGS));
        c_make_command_append(&cmd, "-DC_MAKE_COMPILER_FLAGS=" CMakeStr(C_MAKE_COMPILER_FLAGS));
#endif
        c_make_command_append_output_executable(&cmd, "c_make", c_make_get_host_platform());
        c_make_command_append(&cmd, c_make_source_file);
        c_make_command_append_default_linker_flags(&cmd, c_make_get_host_architecture());

        c_make_log(CMakeLogLevelInfo, "rebuild c_make\n");

        if (!c_make_process_wait(c_make_command_run(&cmd, false, 0, 0, 0, 0)))
        {
            c_make_rename_file(c_make_temp_file, c_make_executable_file);
        }
        else
        {
            c_make_command_append(&cmd, c_make_executable_file);
            c_make_command_append_slice(&cmd, argument_count - 1, (const char **) (arguments + 1));
            c_make_process_wait(c_make_command_run(&cmd, false, 0, 0, 0, 0));
        }

        c_make_memory_set_used(&_c_make_context.public_memory, public_used);

        return _c_make_context.did_fail ? 1 : 0;
    }
    else
    {
        temp_memory = c_make_begin_temporary_memory(0, 0);

        c_make_delete_file(c_make_c_string_concat_with_memory(temp_memory.memory, c_make_executable_file, ".orig"));

        c_make_end_temporary_memory(temp_memory);
    }

    _c_make_context.target_platform = c_make_get_host_platform();
    _c_make_context.target_architecture = c_make_get_host_architecture();
    _c_make_context.build_type = CMakeBuildTypeDebug;

    const char *config_file_name = c_make_c_string_path_concat(_c_make_context.build_path, "c_make.txt");

    if (c_make_strings_are_equal(command, CMakeStringLiteral("setup")))
    {
        c_make_create_directory_recursively(build_directory);

        if (c_make_file_exists(config_file_name))
        {
            c_make_log(CMakeLogLevelError, "there is already a directory called '%s'\n", build_directory);
            return 2;
        }

        c_make_config_set("target_platform", c_make_get_platform_name(c_make_get_host_platform()));
        c_make_config_set("target_architecture", c_make_get_architecture_name(c_make_get_host_architecture()));
        c_make_config_set("build_type", "debug");
        // TODO: set to something different for windows
        c_make_config_set("install_prefix", "/usr/local");

        c_make_set_program_status(CMakeProgramStateWorking);

        temp_memory = c_make_begin_temporary_memory(0, 0);

        CMakeString ARCH = c_make_get_environment_variable(temp_memory.memory, "ARCH");

        if (c_make_strings_are_equal(ARCH, CMakeStringLiteral("arm64")))
        {
            c_make_config_set("target_architecture", "aarch64");
        }

        CMakeString AR = c_make_get_environment_variable(temp_memory.memory, "AR");

        if (AR.count)
        {
            const char *target_ar = c_make_string_to_c_string_with_memory(temp_memory.memory, AR);

            if (!c_make_has_slash_or_backslash(target_ar))
            {
                target_ar = c_make_find_program_with_memory(temp_memory.memory, target_ar);
            }

            if (target_ar)
            {
                c_make_config_set("target_ar", target_ar);
            }
        }

        CMakeString CC = c_make_get_environment_variable(temp_memory.memory, "CC");

        if (CC.count)
        {
            const char *target_c_compiler = c_make_string_to_c_string_with_memory(temp_memory.memory, c_make_string_split_left(&CC, ' '));

            if (!c_make_has_slash_or_backslash(target_c_compiler))
            {
                target_c_compiler = c_make_find_program_with_memory(temp_memory.memory, target_c_compiler);
            }

            if (target_c_compiler)
            {
                c_make_config_set("target_c_compiler", target_c_compiler);
            }

            CC = c_make_string_trim(CC);

            if (CC.count)
            {
                c_make_config_set("target_c_flags", c_make_string_to_c_string_with_memory(temp_memory.memory, CC));
            }
        }

        CMakeString CXX = c_make_get_environment_variable(temp_memory.memory, "CXX");

        if (CXX.count)
        {
            const char *target_cpp_compiler = c_make_string_to_c_string_with_memory(temp_memory.memory, c_make_string_split_left(&CXX, ' '));

            if (!c_make_has_slash_or_backslash(target_cpp_compiler))
            {
                target_cpp_compiler = c_make_find_program_with_memory(temp_memory.memory, target_cpp_compiler);
            }

            if (target_cpp_compiler)
            {
                c_make_config_set("target_cpp_compiler", target_cpp_compiler);
            }

            CXX = c_make_string_trim(CXX);

            if (CXX.count)
            {
                c_make_config_set("target_cpp_flags", c_make_string_to_c_string_with_memory(temp_memory.memory, CXX));
            }
        }

#if C_MAKE_PLATFORM_LINUX
        const char *pkg_config_executable = c_make_find_program_with_memory(temp_memory.memory, "pkg-config");

        if (pkg_config_executable)
        {
            c_make_config_set("pkg_config_executable", pkg_config_executable);
        }
#endif

        c_make_end_temporary_memory(temp_memory);
        temp_memory = c_make_begin_temporary_memory(0, 0);

        CMakeInfoArray commands_info = { 0, 0, 0, temp_memory.memory };
        CMakeInfoArray configs_info = { 0, 0, 0, &_c_make_context.permanent_memory };

        configs_info.count = CMakeArrayCount(known_configs);
        configs_info.allocated = configs_info.count;
        configs_info.items = (CMakeInfo *) c_make_memory_allocate(configs_info.memory, configs_info.allocated * sizeof(*configs_info.items));

        for (size_t i = 0; i < CMakeArrayCount(known_configs); i += 1)
        {
            configs_info.items[i] = known_configs[i];
        }

        _c_make_info_(&commands_info, &configs_info);

        size_t memory_used = c_make_memory_get_used(temp_memory.memory);

        for (int i = 3; i < argument_count; i += 1)
        {
            CMakeString argument = CMakeCString(arguments[i]);

            CMakeString key = c_make_string_trim(c_make_string_split_left(&argument, '='));
            CMakeString value = c_make_string_trim(argument);

            if (key.count && value.count)
            {
                bool has_exact_match = false;
                CMakeStringArray close_matches = { 0, 0, 0, temp_memory.memory };

                for (size_t j = 0; j < configs_info.count; j += 1)
                {
                    if (__c_make_string_levenshtein_distance_is_in_1_to_n(key, configs_info.items[j].name, 4))
                    {
                        __c_make_string_array_append(&close_matches, configs_info.items[j].name);
                    }
                    else if (c_make_strings_are_equal(key, configs_info.items[j].name))
                    {
                        has_exact_match = true;
                        break;
                    }
                }

                if (!has_exact_match)
                {
                    for (size_t j = 0; j < close_matches.count; j += 1)
                    {
                        c_make_log(CMakeLogLevelWarning, "setting config key '%" CMakeStringFmt "'; did you mean '%" CMakeStringFmt "'\n",
                                                         CMakeStringArg(key), CMakeStringArg(close_matches.items[j]));
                    }
                }

                if (value.data[0] == '"')
                {
                    value.count -= 1;
                    value.data += 1;
                }

                if (value.count && (value.data[value.count - 1] == '"'))
                {
                    value.count -= 1;
                }

                c_make_memory_set_used(temp_memory.memory, memory_used);

                c_make_config_set(c_make_string_to_c_string_with_memory(temp_memory.memory, key),
                                  c_make_string_to_c_string_with_memory(temp_memory.memory, value));
            }
        }

        c_make_end_temporary_memory(temp_memory);
        temp_memory = c_make_begin_temporary_memory(0, 0);

        if (c_make_get_host_platform() != c_make_get_target_platform())
        {
            if (c_make_get_target_platform() == CMakePlatformWindows)
            {
                CMakeConfigValue target_ar = c_make_config_get("target_ar");

                if (!target_ar.is_valid)
                {
                    const char *ar = c_make_find_program_with_memory(temp_memory.memory, "x86_64-w64-mingw32-ar");

                    if (ar)
                    {
                        c_make_config_set("target_ar", ar);
                    }
                }

                CMakeConfigValue target_c_compiler = c_make_config_get("target_c_compiler");

                if (!target_c_compiler.is_valid)
                {
                    const char *c_compiler = c_make_find_program_with_memory(temp_memory.memory, "x86_64-w64-mingw32-gcc");

                    if (c_compiler)
                    {
                        c_make_config_set("target_c_compiler", c_compiler);
                    }
                }

                CMakeConfigValue target_cpp_compiler = c_make_config_get("target_cpp_compiler");

                if (!target_cpp_compiler.is_valid)
                {
                    const char *cpp_compiler = c_make_find_program_with_memory(temp_memory.memory, "x86_64-w64-mingw32-g++");

                    if (cpp_compiler)
                    {
                        c_make_config_set("target_cpp_compiler", cpp_compiler);
                    }
                }
            }
            else if (c_make_get_target_platform() == CMakePlatformAndroid)
            {
                CMakeSoftwarePackage android_ndk;
                c_make_find_android_ndk(&android_ndk);
            }
        }

        c_make_end_temporary_memory(temp_memory);

#if C_MAKE_PLATFORM_WINDOWS
        CMakeSoftwarePackage visual_studio, windows_sdk;

        c_make_find_visual_studio(&visual_studio);
        c_make_find_windows_sdk(&windows_sdk);
#endif

        _c_make_entry_(command, 0, 0);

        c_make_process_wait_for_all();

        c_make_log(CMakeLogLevelInfo, "store config:\n");
        c_make_print_config();

        if (!__c_make_store_config(config_file_name, &configs_info))
        {
            return 2;
        }

        temp_memory = c_make_begin_temporary_memory(0, 0);

        const char *gitignore_file_name = c_make_c_string_path_concat_with_memory(temp_memory.memory, _c_make_context.build_path, ".gitignore");
        c_make_write_entire_file(gitignore_file_name, CMakeStringLiteral("# This file was auto-generated by c_make\n*\n"));

        c_make_end_temporary_memory(temp_memory);
    }
    else
    {
        if (!c_make_directory_exists(build_directory))
        {
            c_make_log(CMakeLogLevelError, "there is no build directory called '%s'\n", build_directory);
            return 2;
        }

        if (!c_make_file_exists(config_file_name))
        {
            c_make_log(CMakeLogLevelError, "the build directory '%s' was never setup\n", build_directory);
            return 2;
        }

        if (!__c_make_load_config(config_file_name))
        {
            return 2;
        }

        if (_c_make_context.verbose)
        {
            c_make_log(CMakeLogLevelInfo, "load config:\n");
            c_make_print_config();
        }

        size_t command_argument_count = argument_count - 3;
        CMakeString *command_arguments = (CMakeString *) c_make_memory_allocate(&_c_make_context.permanent_memory, command_argument_count * sizeof(*command_arguments));

        for (int i = 3; i < argument_count; i += 1)
        {
            command_arguments[i - 3] = CMakeCString(arguments[i]);
        }

        c_make_set_program_status(CMakeProgramStateWorking);

        _c_make_entry_(command, command_argument_count, command_arguments);

        c_make_process_wait_for_all();
    }

    if (_c_make_context.did_fail)
    {
        c_make_set_program_status(CMakeProgramStateError);
        return 1;
    }
    else
    {
        c_make_set_program_status(CMakeProgramStateDone);
        return 0;
    }
}

#endif // !defined(C_MAKE_NO_ENTRY_POINT)

#endif // defined(C_MAKE_IMPLEMENTATION)

#ifndef __C_MAKE_STRIP_PREFIX__
#define __C_MAKE_STRIP_PREFIX__

#  if !defined(C_MAKE_NO_STRIP_PREFIX)

#    define PLATFORM_ANDROID C_MAKE_PLATFORM_ANDROID
#    define PLATFORM_FREEBSD C_MAKE_PLATFORM_FREEBSD
#    define PLATFORM_WINDOWS C_MAKE_PLATFORM_WINDOWS
#    define PLATFORM_LINUX C_MAKE_PLATFORM_LINUX
#    define PLATFORM_MACOS C_MAKE_PLATFORM_MACOS
#    define PLATFORM_WEB C_MAKE_PLATFORM_WEB
#    define ARCHITECTURE_AMD64 C_MAKE_ARCHITECTURE_AMD64
#    define ARCHITECTURE_AARCH64 C_MAKE_ARCHITECTURE_AARCH64
#    define ARCHITECTURE_RISCV64 C_MAKE_ARCHITECTURE_RISCV64
#    define ARCHITECTURE_WASM32 C_MAKE_ARCHITECTURE_WASM32
#    define ARCHITECTURE_WASM64 C_MAKE_ARCHITECTURE_WASM64
#    define COMMAND_SETUP C_MAKE_COMMAND_SETUP
#    define COMMAND_BUILD C_MAKE_COMMAND_BUILD
#    define CLiteral CMakeCLiteral
#    define Str CMakeStr
#    define ArrayCount CMakeArrayCount
#    define String CMakeString
#    define StringFmt CMakeStringFmt
#    define StringArg CMakeStringArg
#    define Info CMakeInfo
#    define InfoArray CMakeInfoArray
#    define Command CMakeCommand
#    define RunOptions CMakeRunOptions
#    define ConfigValue CMakeConfigValue
#    define FileType CMakeFileType
#    define FileTypeDirectory CMakeFileTypeDirectory
#    define FileTypeRegular CMakeFileTypeRegular
#    define FileTypeOther CMakeFileTypeOther
#    define DirectoryEntry CMakeDirectoryEntry
#    define Directory CMakeDirectory
#    define Version CMakeVersion
#    define SoftwarePackage CMakeSoftwarePackage
#    define AndroidSdk CMakeAndroidSdk
#    define StringEmpty CMakeStringEmpty
#    define StringMake CMakeStringMake
#    define StringConstant CMakeStringConstant
#    define StringLiteral CMakeStringLiteral
#    define CString CMakeCString
#    define CommandInit CMakeCommandInit
#    define set_program_status c_make_set_program_status
#    define string_formated c_make_string_formated
#    define string_formated_with_memory c_make_string_formated_with_memory
#    define c_string_formated c_make_c_string_formated
#    define c_string_formated_with_memory c_make_c_string_formated_with_memory
#    define string_replace_all c_make_string_replace_all
#    define string_to_c_string c_make_string_to_c_string
#    define string_concat c_make_string_concat
#    define string_path_concat c_make_string_path_concat
#    define string_concat_with_memory c_make_string_concat_with_memory
#    define string_path_concat_with_memory c_make_string_path_concat_with_memory
#    define c_string_concat c_make_c_string_concat
#    define c_string_path_concat c_make_c_string_path_concat
#    define c_string_concat_with_memory c_make_c_string_concat_with_memory
#    define c_string_path_concat_with_memory c_make_c_string_path_concat_with_memory
#    define command_append c_make_command_append
#    define NewLine CMakeNewLine
#    define IfWindows CMakeIfWindows
#    define ProcessId CMakeProcessId
#    define InvalidProcessId CMakeInvalidProcessId
#    define ProgramState CMakeProgramState
#    define ProgramStateIdle CMakeProgramStateIdle
#    define ProgramStateWorking CMakeProgramStateWorking
#    define ProgramStateDone CMakeProgramStateDone
#    define ProgramStateBlocked CMakeProgramStateBlocked
#    define ProgramStateError CMakeProgramStateError
#    define ProgramStateClear CMakeProgramStateClear
#    define LogLevel CMakeLogLevel
#    define LogLevelRaw CMakeLogLevelRaw
#    define LogLevelInfo CMakeLogLevelInfo
#    define LogLevelWarning CMakeLogLevelWarning
#    define LogLevelError CMakeLogLevelError
#    define Platform CMakePlatform
#    define PlatformAndroid CMakePlatformAndroid
#    define PlatformFreeBsd CMakePlatformFreeBsd
#    define PlatformWindows CMakePlatformWindows
#    define PlatformLinux CMakePlatformLinux
#    define PlatformMacOs CMakePlatformMacOs
#    define PlatformWeb CMakePlatformWeb
#    define Architecture CMakeArchitecture
#    define ArchitectureUnknown CMakeArchitectureUnknown
#    define ArchitectureAmd64 CMakeArchitectureAmd64
#    define ArchitectureAarch64 CMakeArchitectureAarch64
#    define ArchitectureRiscv64 CMakeArchitectureRiscv64
#    define ArchitectureWasm32 CMakeArchitectureWasm32
#    define ArchitectureWasm64 CMakeArchitectureWasm64
#    define BuildType CMakeBuildType
#    define BuildTypeDebug CMakeBuildTypeDebug
#    define BuildTypeRelDebug CMakeBuildTypeRelDebug
#    define BuildTypeRelease CMakeBuildTypeRelease
#    define Memory CMakeMemory
#    define TemporaryMemory CMakeTemporaryMemory
#    define set_failed c_make_set_failed
#    define get_failed c_make_get_failed
#    define memory_allocate c_make_memory_allocate
#    define memory_reallocate c_make_memory_reallocate
#    define memory_get_used c_make_memory_get_used
#    define memory_set_used c_make_memory_set_used
#    define allocate c_make_allocate
#    define memory_save c_make_memory_save
#    define memory_restore c_make_memory_restore
#    define begin_temporary_memory c_make_begin_temporary_memory
#    define end_temporary_memory c_make_end_temporary_memory
#    define add_info c_make_add_info
#    define command_append_va c_make_command_append_va
#    define command_append_slice c_make_command_append_slice
#    define command_append_command_line c_make_command_append_command_line
#    define command_append_output_object c_make_command_append_output_object
#    define command_append_output_executable c_make_command_append_output_executable
#    define command_append_output_shared_library c_make_command_append_output_shared_library
#    define command_append_input_static_library c_make_command_append_input_static_library
#    define command_append_default_compiler_flags c_make_command_append_default_compiler_flags
#    define command_append_default_linker_flags c_make_command_append_default_linker_flags
#    define command_to_string c_make_command_to_string
#    define strings_are_equal c_make_strings_are_equal
#    define string_advance c_make_string_advance
#    define string_ends_with c_make_string_ends_with
#    define string_starts_with c_make_string_starts_with
#    define copy_string c_make_copy_string
#    define string_split_left c_make_string_split_left
#    define string_split_right c_make_string_split_right
#    define string_split_right_path_separator c_make_string_split_right_path_separator
#    define string_trim c_make_string_trim
#    define string_trim_characters c_make_string_trim_characters
#    define string_find c_make_string_find
#    define string_replace_all_with_memory c_make_string_replace_all_with_memory
#    define string_to_c_string_with_memory c_make_string_to_c_string_with_memory
#    define parse_integer c_make_parse_integer
#    define parse_version c_make_parse_version
#    define version_is_equal c_make_version_is_equal
#    define version_is_greater c_make_version_is_greater
#    define version_is_greater_or_equal c_make_version_is_greater_or_equal
#    define get_c_string_length c_make_get_c_string_length
#    define get_host_platform c_make_get_host_platform
#    define get_host_architecture c_make_get_host_architecture
#    define get_platform_name c_make_get_platform_name
#    define get_architecture_name c_make_get_architecture_name
#    define get_target_platform c_make_get_target_platform
#    define get_target_architecture c_make_get_target_architecture
#    define get_build_type c_make_get_build_type
#    define get_build_path c_make_get_build_path
#    define get_source_path c_make_get_source_path
#    define get_install_prefix c_make_get_install_prefix
#    define get_host_ar c_make_get_host_ar
#    define get_target_ar c_make_get_target_ar
#    define get_host_c_compiler c_make_get_host_c_compiler
#    define get_target_c_compiler c_make_get_target_c_compiler
#    define get_target_c_flags c_make_get_target_c_flags
#    define get_host_cpp_compiler c_make_get_host_cpp_compiler
#    define get_target_cpp_compiler c_make_get_target_cpp_compiler
#    define get_target_cpp_flags c_make_get_target_cpp_flags
#    define get_pkg_config c_make_get_pkg_config
#    define pkg_config_find_package c_make_pkg_config_find_package
#    define find_package c_make_find_package
#    define get_package c_make_get_package
#    define find_visual_studio c_make_find_visual_studio
#    define find_windows_sdk c_make_find_windows_sdk
#    define get_visual_studio c_make_get_visual_studio
#    define get_windows_sdk c_make_get_windows_sdk
#    define get_msvc_library_manager c_make_get_msvc_library_manager
#    define get_msvc_compiler c_make_get_msvc_compiler
#    define command_append_msvc_compiler_flags c_make_command_append_msvc_compiler_flags
#    define command_append_msvc_linker_flags c_make_command_append_msvc_linker_flags
#    define find_android_ndk c_make_find_android_ndk
#    define find_android_sdk c_make_find_android_sdk
#    define get_android_ndk c_make_get_android_ndk
#    define get_android_sdk c_make_get_android_sdk
#    define get_android_aapt c_make_get_android_aapt
#    define get_android_apksigner c_make_get_android_apksigner
#    define get_android_d8 c_make_get_android_d8
#    define get_android_platform_jar c_make_get_android_platform_jar
#    define get_android_zipalign c_make_get_android_zipalign
#    define setup_android c_make_setup_android
#    define get_java_jar c_make_get_java_jar
#    define get_java_jarsigner c_make_get_java_jarsigner
#    define get_java_javac c_make_get_java_javac
#    define get_java_keytool c_make_get_java_keytool
#    define setup_java c_make_setup_java
#    define config_set c_make_config_set
#    define config_get c_make_config_get
#    define print_config c_make_print_config
#    define needs_rebuild c_make_needs_rebuild
#    define needs_rebuild_single_source c_make_needs_rebuild_single_source
#    define directory_open c_make_directory_open
#    define directory_get_next_entry c_make_directory_get_next_entry
#    define directory_close c_make_directory_close
#    define get_file_type c_make_get_file_type
#    define file_exists c_make_file_exists
#    define directory_exists c_make_directory_exists
#    define create_directory c_make_create_directory
#    define create_directory_recursively c_make_create_directory_recursively
#    define read_entire_file c_make_read_entire_file
#    define write_entire_file c_make_write_entire_file
#    define copy_file c_make_copy_file
#    define rename_file c_make_rename_file
#    define delete_file c_make_delete_file
#    define delete_directory c_make_delete_directory
#    define delete_directory_recursively c_make_delete_directory_recursively
#    define download_file c_make_download_file
#    define extract_archive c_make_extract_archive
#    define download_and_extract_archive c_make_download_and_extract_archive
#    define string_path_is_absolute c_make_string_path_is_absolute
#    define c_string_path_is_absolute c_make_c_string_path_is_absolute
#    define has_slash_or_backslash c_make_has_slash_or_backslash
#    define get_environment_variable c_make_get_environment_variable
#    define get_current_working_directory c_make_get_current_working_directory
#    define get_real_path c_make_get_real_path
#    define find_program c_make_find_program
#    define find_program_with_memory c_make_find_program_with_memory
#    define get_executable c_make_get_executable
#    define command_run c_make_command_run
#    define command_run_with_options c_make_command_run_with_options
#    define process_wait c_make_process_wait
#    define process_wait_for_all c_make_process_wait_for_all
#    define add_default_info c_make_add_default_info
#    define handle_default_commands c_make_handle_default_commands
#    define is_msvc_library_manager c_make_is_msvc_library_manager
#    define compiler_is_msvc c_make_compiler_is_msvc
#    define config_set_if_not_exists c_make_config_set_if_not_exists
#    define config_is_enabled c_make_config_is_enabled

#  endif

#endif // __C_MAKE_STRIP_PREFIX__

/*
MIT License

Copyright (c) 2024 Julius Range-Lüdemann

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
