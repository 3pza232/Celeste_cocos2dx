
#include "level_04.h"

void Level_04::createBackground() {

    cocos2d::Sprite *backgroundSprite = cocos2d::Sprite::create("level/level/L1/level1_B.png");
    backgroundSprite->setAnchorPoint(cocos2d::Vec2(0, 0));
    backgroundSprite->setPosition(0, 0);
    this->addChild(backgroundSprite, 0);
}

void Level_04::createPhysicsBodies() {
    createStaticPhysicsBody(0, 720, 32, 720);
    createStaticPhysicsBody(0, 32, 1088, 32);
    createStaticPhysicsBody(32, 386, 32, 386);
    createStaticPhysicsBody(64, 254, 224, 254);
    createStaticPhysicsBody(448, 160, 32, 160);
    createStaticPhysicsBody(672, 288, 96, 288);
    createStaticPhysicsBody(928, 188, 100, 188);
    createStaticPhysicsBody(1026, 320, 32, 320);
    createStaticPhysicsBody(1056, 384, 32, 384);

    createStaticPhysicsBody(32, 720, 416, 80);
    createStaticPhysicsBody(448, 720, 64, 144);
    createStaticPhysicsBody(514, 725, 156, 5, "die");
    createStaticPhysicsBody(670, 720, 100, 176);
    createStaticPhysicsBody(638, 544, 162, 86);
    createStaticPhysicsBody(638, 454, 162, 26, "die");
    createStaticPhysicsBody(770, 720, 62, 100, "die");
    createStaticPhysicsBody(832, 720, 63, 68, "die");

    createStaticPhysicsBody(896, 720, 384, 144);
    createStaticPhysicsBody(1026, 720, 254, 240);
    createStaticPhysicsBody(1216, 720, 64, 720);

    createStaticPhysicsBody(1088, 58, 124, 58, "nextLevel");

    cocos2d::Sprite *jumpTableSprite = cocos2d::Sprite::createWithSpriteFrameName("JumpTable_00-0.png");
    createZone(450, 568, 60, 60, 0x00, "jumpTableZone", jumpTableSprite);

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
