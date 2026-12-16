#ifndef STATUS_FACTORY_H
#define STATUS_FACTORY_H

#include "status.h"

class StatusFactory {
public:
    Status* create(StatusType type, int first, int second) const;
};

#endif
