#ifndef ABILITY_FACTORY_H
#define ABILITY_FACTORY_H

#include "ability.h"

class AbilityFactory {
public:
    Ability* create(AbilityType type, int first, int second, int third) const;
};

#endif
