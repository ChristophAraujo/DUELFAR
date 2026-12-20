#ifndef BUILD_CONFIG_H
#define BUILD_CONFIG_H

// Build mode macros come from Game/BuildSettings.props:
//   TLD_DEBUG / TLD_DEVELOPMENT / TLD_RELEASE   - exactly one is defined
//   TLD_DEV_TOOLS                                - Debug and Development only (ImGui, editors, inspectors)

#if (defined(TLD_DEBUG) + defined(TLD_DEVELOPMENT) + defined(TLD_RELEASE)) != 1
    #error "Exactly one of TLD_DEBUG, TLD_DEVELOPMENT or TLD_RELEASE must be defined"
#endif

#if defined(TLD_RELEASE) && defined(TLD_DEV_TOOLS)
    #error "Development tools must not be compiled into Release builds"
#endif

#if defined(TLD_DEBUG)
    #define TLD_BUILD_NAME "Debug"
#elif defined(TLD_DEVELOPMENT)
    #define TLD_BUILD_NAME "Development"
#else
    #define TLD_BUILD_NAME "Release"
#endif

#define TLD_GAME_TITLE "The Last Duel"
#define TLD_GAME_VERSION "0.1.0"

#endif
