#pragma once

#include "level_base.h"

class Level_01 : public LevelBase {
private:
    cocos2d::Node *snowBlockBodyNode;
    cocos2d::PhysicsMaterial snowBlockMaterial;

public:
    virtual void createBackground() override;
    virtual void createPhysicsBodies() override;
    cocos2d::PhysicsBody *getSnowBlockBody();

    CREATE_FUNC(Level_01);
};
