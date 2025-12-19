#include "level_03.h"

void Level_03::createBackground() {

    cocos2d::Sprite *backgroundSprite = cocos2d::Sprite::create("level/level/L0/level0_B.png");
    backgroundSprite->setAnchorPoint(cocos2d::Vec2(0, 0));
    backgroundSprite->setPosition(0, 0);
    this->addChild(backgroundSprite, 0);
}

void Level_03::createPhysicsBodies() {
    createStaticPhysicsBody(0, 720, 34, 720);
    createStaticPhysicsBody(34, 286, 32, 286);
    createStaticPhysicsBody(0, 34, 992, 34);
    createStaticPhysicsBody(128, 224, 162, 224);
    createStaticPhysicsBody(0, 720, 162, 144);
    createStaticPhysicsBody(418, 192, 94, 192);
    createStaticPhysicsBody(672, 128, 32, 128);
    createStaticPhysicsBody(320, 720, 98, 204);
    createStaticPhysicsBody(576, 720, 130, 400);
    createStaticPhysicsBody(992, 318, 288, 94);
    createStaticPhysicsBody(1126, 222, 154, 158);
    createStaticPhysicsBody(1086, 168, 194, 38);
    createStaticPhysicsBody(1154, 58, 126, 58);
    createStaticPhysicsBody(1154, 514, 126, 130);
    createStaticPhysicsBody(1184, 572, 96, 62);
    createStaticPhysicsBody(1248, 720, 32, 720);

    // 死亡地刺
    createStaticPhysicsBody(162, 720, 158, 66, "die");
    createStaticPhysicsBody(418, 720, 160, 132, "die");
    createStaticPhysicsBody(706, 720, 126, 228, "die");
    createStaticPhysicsBody(832, 720, 96, 98, "die");
    createStaticPhysicsBody(926, 725, 322, 5, "die");
    createStaticPhysicsBody(1068, 384, 212, 64, "die");

    // 下一关
    createStaticPhysicsBody(996, 0, 158, 5, "nextLevel");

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
