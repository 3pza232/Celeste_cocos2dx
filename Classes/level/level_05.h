#pragma once

#include "level_base.h"

class Level_05 : public LevelBase {
public:
    virtual void createBackground() override;
    virtual void createPhysicsBodies() override;

    CREATE_FUNC(Level_05);
};
