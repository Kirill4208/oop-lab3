#include "ability_factory.h"
#include "splash_attack.h"
#include "ranged_attack.h"
#include "heal.h"
#include "teleport.h"

Ability* AbilityFactory::create(AbilityType type, int first, int second, int third) const {
    if (type == AbilityType::SplashAttack) return new SplashAttack(first, second, third);
    if (type == AbilityType::RangedAttack) return new RangedAttack(first, second, third);
    if (type == AbilityType::Heal) return new Heal(first, second);
    if (type == AbilityType::Teleport) return new Teleport(first);
    return nullptr;
}
