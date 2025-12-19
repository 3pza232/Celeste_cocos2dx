#pragma once

#include "level_base.h"

class Level_end : public LevelBase {
public:
    virtual void createBackground() override;
    virtual void createPhysicsBodies() override;
    void showEndTalk(cocos2d::Vec2 pos, int localZ = 0);

    CREATE_FUNC(Level_end);
};
