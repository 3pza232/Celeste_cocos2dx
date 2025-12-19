#include "level_00.h"

void Level_00::createBackground() {

    cocos2d::Sprite *backgroundSprite = cocos2d::Sprite::create("level/xumu/L0/xumu0_B.png");
    backgroundSprite->setAnchorPoint(cocos2d::Vec2(0, 0));
    backgroundSprite->setPosition(0, 0);
    this->addChild(backgroundSprite, 0);
}

void Level_00::createPhysicsBodies() {
    createStaticPhysicsBody(-5, 720, 5, 2000, "leftWall");
    createStaticPhysicsBody(0, 720, 1280, 110);
    createStaticPhysicsBody(1120, 608, 160, 30);
    createStaticPhysicsBody(1154, 576, 126, 30);

    createStaticPhysicsBody(1280, 720, 5, 2000, "nextLevel");

    player->setCurrentLevel(this);
    player->init();
    player->createPhysicsBody(56, 68);
    auto visibleSize = cocos2d::Director::getInstance()->getVisibleSize();
    float playerInitX = 100, playerInitY = 400;
    player->setPosition(cocos2d::Vec2(playerInitX, visibleSize.height - playerInitY));
    auto physicsNode = player->getPhysicsBodyNode();
    if (physicsNode) {
        this->addChild(physicsNode, 1);
    }
}
