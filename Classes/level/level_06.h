#pragma once

#include "level_base.h"

class Level_06 : public LevelBase {
public:
    virtual void createBackground() override;
    virtual void createPhysicsBodies() override;

    CREATE_FUNC(Level_06);
};
