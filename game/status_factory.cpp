#include "status_factory.h"
#include "slow.h"
#include "burn.h"
#include "shield.h"
#include "overload.h"

Status* StatusFactory::create(StatusType type, int first, int second) const {
    if (type == StatusType::Slow) return new Slow(first);
    if (type == StatusType::Burn) return new Burn(first, second);
    if (type == StatusType::Shield) return new Shield(first);
    if (type == StatusType::Overload) return new Overload();
    return nullptr;
}
