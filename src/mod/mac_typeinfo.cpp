// macOS arm64 only: the type records of nine trigger classes.
//
// clang emits a class's typeinfo where its key function (the first virtual that is not inline) is defined. For these classes that is the destructor, which the
// 2.2091 bindings give no m1 address, so nothing defines it and typeinfo_cast<T>() does not link. Geode's typeinfo_cast on macOS (platform/ItaniumCast.hpp) walks
// the OBJECT's own records, the game's, and compares names; of T's record it reads the name alone. So a record with the class's mangled name, laid out as the
// Itanium ABI's __si_class_type_info (all nine derive from EffectGameObject alone), is what the cast needs. dynamic_cast to these classes is not for use here.
//
// If a bindings update gives one of them its destructor, the link reports a duplicate symbol: delete its line.
#include <Geode/Geode.hpp>

#if defined(GEODE_IS_ARM_MAC)

#include <type_traits>
#include <typeinfo>

namespace {
struct SiTypeInfo { const void* vtable; const char* name; const void* base; };
}

extern "C" const void* const gdsolver_si_vtable[] __asm("__ZTVN10__cxxabiv120__si_class_type_infoE");
extern "C" const char gdsolver_ti_effect __asm("__ZTI16EffectGameObject");

#define GDSOLVER_TYPEINFO(cls, mangled) \
    static_assert(std::is_base_of_v<EffectGameObject, cls>); \
    extern "C" const SiTypeInfo gdsolver_ti_##cls __asm("__ZTI" mangled); \
    extern "C" __attribute__((used)) const SiTypeInfo gdsolver_ti_##cls = {&gdsolver_si_vtable[2], mangled, &gdsolver_ti_effect};

GDSOLVER_TYPEINFO(EventLinkTrigger, "16EventLinkTrigger")
GDSOLVER_TYPEINFO(EnterEffectObject, "17EnterEffectObject")
GDSOLVER_TYPEINFO(ForceBlockGameObject, "20ForceBlockGameObject")
GDSOLVER_TYPEINFO(ItemTriggerGameObject, "21ItemTriggerGameObject")
GDSOLVER_TYPEINFO(CountTriggerGameObject, "22CountTriggerGameObject")
GDSOLVER_TYPEINFO(CameraTriggerGameObject, "23CameraTriggerGameObject")
GDSOLVER_TYPEINFO(RotateGameplayGameObject, "24RotateGameplayGameObject")
GDSOLVER_TYPEINFO(TransformTriggerGameObject, "26TransformTriggerGameObject")
GDSOLVER_TYPEINFO(AdvancedFollowTriggerObject, "27AdvancedFollowTriggerObject")

#endif
