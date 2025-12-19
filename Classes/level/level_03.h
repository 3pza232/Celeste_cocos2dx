#pragma once

#include "level_base.h"

class Level_03 : public LevelBase {
public:
    virtual void createBackground() override;
    virtual void createPhysicsBodies() override;

    CREATE_FUNC(Level_03);
};
