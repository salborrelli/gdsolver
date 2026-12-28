// QOLMod (thesillydoggo.qolmod) beside a bot session.
//
// Seven of its hooks belong to its Show Trajectory feature and ask TrajectoryNode::get() whether a trajectory is being simulated. That pointer is set
// when a level's node is made and cleared when any node is destroyed, so when a slice swap (level_slice.hpp) replaces one PlayLayer by the next, the old
// node's destructor clears the new one's. With it null, canBeActivatedByPlayer reads through it (a crash, seen on level 19) and the other six skip the
// game's own function: triggers, sounds and the end animation then do nothing. Read in QOLMod's source (v3.0.0-beta.7, Hacks/Level/ShowTrajectory/Hooks.cpp).
//
// So those hooks are off for a layer the bot plays, and back on with the next layer that has no session. Not at the session's end: the layer still
// in play then may be the one whose node was cleared. Nothing of this is saved; without QOLMod it does nothing.
#pragma once
#include <Geode/loader/Hook.hpp>
#include <Geode/loader/Loader.hpp>
#include <Geode/loader/Mod.hpp>
#include <algorithm>
#include <array>
#include <string>
#include <string_view>
#include <vector>

namespace qolcompat {
inline std::vector<geode::Hook*> g_off;   // the hooks this turned off, and only those

// Called as a PlayLayer is made, once it is known whether a session drives it. Returns a line for result.txt, empty when nothing changed.
//   driving = true    the bot plays this layer: turn the seven off, and remember which ones this call turned off
//   driving = false   a person plays it: turn exactly those back on (a hook QOLMod itself had off is never in the list, so it stays off)
// A hook that cannot be switched is counted and said; it is not an error the solve stops for.
inline std::string apply(bool driving) {
    static constexpr std::array<std::string_view, 7> kNames = {
        "GJBaseGameLayer::canBeActivatedByPlayer", "GJBaseGameLayer::activateSFXTrigger", "GJBaseGameLayer::activateSongEditTrigger",
        "PlayLayer::playEndAnimationToPos", "EffectGameObject::triggerObject", "GameObject::playShineEffect", "HardStreak::addPoint"};
    if (driving == !g_off.empty()) return {};   // already as it should be: a solve builds many layers in a row
    if (!driving) {
        size_t failed = 0;
        for (auto* h : g_off) if (h->enable().isErr()) ++failed;
        const size_t n = g_off.size();
        g_off.clear();
        return "qolmod: " + std::to_string(n - failed) + " of " + std::to_string(n) + " hook(s) back on";
    }
    auto* mod = geode::Loader::get()->getLoadedMod("thesillydoggo.qolmod");
    if (!mod) return {};
    size_t failed = 0;
    for (auto* h : mod->getHooks()) {
        if (!h->isEnabled() || std::find(kNames.begin(), kNames.end(), h->getDisplayName()) == kNames.end()) continue;
        if (h->disable().isErr()) ++failed; else g_off.push_back(h);
    }
    return "qolmod: " + std::to_string(g_off.size()) + " trajectory hook(s) off while the bot plays" + (failed ? ", " + std::to_string(failed) + " could not be" : "");
}
}
