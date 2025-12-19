#pragma once

#include "../player/player.h"
#include "cocos2d.h"

class LevelBase : public cocos2d::Layer {
private:
    cocos2d::EventListenerPhysicsContact *contactListener;

public:
    virtual bool init() override;
    virtual void onEnter() override;

    virtual void createBackground() = 0;
    virtual void createPhysicsBodies() = 0;
    void setPlayer(Player *player);
    void playZoneAnimation(std::string frameNamePrefix, int totalFrames, float delayPerUnit, bool isLoop,
                           bool isSetRestoreOriginalFrame);
    virtual void setPhysicsCategoryBitmask(std::string nodeName, bool physicsEnabled);
    virtual void setNodeSpriteByName(std::string nodeSpriteName, std::string nodeName, cocos2d::Sprite *nodeSprite);

protected:
    // 是否显示创建的Node过程中一同创建的可视化框
    bool isShowDrawNode = false;

    Player *player;
    cocos2d::Sprite
        *zoneSprite; // 设计确实出错了，这个只能保存最后一个创建的Node的Sprite，要是结构体且存放地址应该便捷不少
    cocos2d::Action *currentAction;
    std::vector<cocos2d::Node *> zoneNodes;
    void createStaticPhysicsBody(float x, float y, float width, float height, std::string nodeName = "ground");
    void createPhysicsBodyWithSprite(float x, float y, float width, float height, cocos2d::Node *&physicsBodyNode,
                                     cocos2d::PhysicsMaterial &physicsBodyMaterial, cocos2d::Sprite &dynamicBodySprite,
                                     std::string nodeName = "physicsBlock");
    void createZone(float x, float y, float width, float height, int bitmask, std::string nodeName = "zone",
                    cocos2d::Sprite *zoneSprite = nullptr, std::string nodeSpriteName = "");
};
