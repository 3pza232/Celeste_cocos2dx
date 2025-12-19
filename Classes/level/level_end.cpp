#include "level_end.h"

void Level_end::createBackground() {
    cocos2d::Sprite *backgroundSprite = cocos2d::Sprite::create("level/endLevel/EndLevel_B.png");
    backgroundSprite->setAnchorPoint(cocos2d::Vec2(0, 0));
    backgroundSprite->setPosition(0, 0);
    this->addChild(backgroundSprite, 0);
}

void Level_end::createPhysicsBodies() {
    createStaticPhysicsBody(-5, 720, 5, 2000, "leftWall");
    createStaticPhysicsBody(0, 720, 1280, 80);
    createStaticPhysicsBody(256, 640, 704, 96);
    createStaticPhysicsBody(320, 544, 640, 96);
    createStaticPhysicsBody(960, 720, 320, 208);
    createStaticPhysicsBody(1280, 720, 5, 2000, "rightWall");


    createZone(666, 448, 160, 148, 0x00, "endConversation");


    player->setCurrentLevel(this);
    player->init();
    player->createPhysicsBody(56, 68);
    auto visibleSize = cocos2d::Director::getInstance()->getVisibleSize();
    float playerInitX = 175, playerInitY = 400;
    player->setPosition(cocos2d::Vec2(playerInitX, visibleSize.height - playerInitY));
    auto physicsNode = player->getPhysicsBodyNode();
    if (physicsNode) {
        this->addChild(physicsNode, 1);
    }
}

void Level_end::showEndTalk(cocos2d::Vec2 pos, int localZ) {
    cocos2d::Sprite *endTalkSprite = cocos2d::Sprite::create("level/endLevel/end.png");

    endTalkSprite->setAnchorPoint(cocos2d::Vec2(0, 0));
    endTalkSprite->setScale(0.5F);
    endTalkSprite->setPosition(pos);
    this->addChild(endTalkSprite, localZ);
}
