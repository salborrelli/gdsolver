#pragma once
// The game's own global variables the mod reads and writes: they are not members of any class, so no bindings carry them.
// Module-base-relative, for the GD 2.2091 executable only; used only after exe_guard accepted that executable.
// android64 (2.2091, libcocos2dcpp.so): the globals the inlined LCG (x * 214013 + 2531011) reads and stores back in GameToolbox::fast_rand (the trigger
// stream, base + 0x155aa88), GameObject::resetObject (the variance index, 0x155c680) and GJBaseGameLayer::init (the variance table, 0x155d2c0);
// tools/android_offsets.py finds each one the same way.
//
// The trigger random stream (an LCG) and its variation table: cfg `rngfix` / `rngseed` fix them on every attempt, which is what
// makes a level with random triggers repeatable (the solver's determinism rests on it).
#include <cstdint>

// (inside namespace gdoff, from gd_offsets.hpp)
// macOS: three addresses, each with the game function it was read from ("m1", see gd_offsets.hpp). They hold the state of the game's random
// numbers, which has to be the same on every attempt for a solution found once to be replayed.
#ifdef GDSOLVER_MAC_ARM64
inline constexpr std::uintptr_t kSeedTriggerRva = 0xad19f0;   // GameToolbox::fast_srand (m1 0x44d2a0) stores it, fast_rand (0x44d2b8) steps it
#else
inline constexpr std::uintptr_t kSeedTriggerRva = GDOFF(0x6c2e90, GD209(0x906f68, 0x90bf68), 0x155aa88);
#endif
#ifdef GDSOLVER_MAC_ARM64
inline constexpr std::uintptr_t kSeedVarIndexRva = 0xad2f80;   // GameObject::resetObject (m1 0x5a8100)
#else
inline constexpr std::uintptr_t kSeedVarIndexRva = GDOFF(0x6c2ee0, GD209(0x906fd8, 0x90bfd8), 0x155c680);
#endif
#ifdef GDSOLVER_MAC_ARM64
inline constexpr std::uintptr_t kSeedVarTableRva = 0xace4e8;   // GJBaseGameLayer::init (m1 0xcd46c) fills m_varianceValues from it at 0xcdad4..0xcdb28
#else
inline constexpr std::uintptr_t kSeedVarTableRva = GDOFF(0x6c2ef8, GD209(0x906ff0, 0x90bff0), 0x155d2c0);
#endif
