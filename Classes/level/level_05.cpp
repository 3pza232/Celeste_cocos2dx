
#include "level_05.h"

void Level_05::createBackground() {

    cocos2d::Sprite *backgroundSprite = cocos2d::Sprite::create("level/level/L2/level2_B.png");
    backgroundSprite->setAnchorPoint(cocos2d::Vec2(0, 0));
    backgroundSprite->setPosition(0, 0);
    this->addChild(backgroundSprite, 0);
}

void Level_05::createPhysicsBodies() {
    createStaticPhysicsBody(0, 720, 32, 720);
    createStaticPhysicsBody(32, 720, 32, 112);
    createStaticPhysicsBody(64, 720, 224, 48);
    createStaticPhysicsBody(1184, 224, 32, 224);
    createStaticPhysicsBody(1216, 384, 64, 384);
    createStaticPhysicsBody(32, 192, 32, 192);
    createStaticPhysicsBody(64, 128, 128, 128);
    createStaticPhysicsBody(194, 64, 862, 64);
    createStaticPhysicsBody(1024, 128, 32, 128);
    createStaticPhysicsBody(480, 130, 64, 130);
    createStaticPhysicsBody(832, 164, 32, 164);

    createStaticPhysicsBody(290, 320, 96, 64);
    createStaticPhysicsBody(352, 416, 32, 96);
    createStaticPhysicsBody(510, 544, 32, 160);
    createStaticPhysicsBody(544, 544, 94, 94);
    createStaticPhysicsBody(576, 608, 64, 64);
    createStaticPhysicsBody(992, 352, 96, 94);
    createStaticPhysicsBody(992, 448, 64, 96);
    createStaticPhysicsBody(1248, 586, 30, 202);

    // 死亡
    createStaticPhysicsBody(288, 725, 446, 5, "die");
    createStaticPhysicsBody(736, 720, 482, 100, "die");
    createStaticPhysicsBody(832, 720, 96, 196, "die");
    createStaticPhysicsBody(928, 720, 160, 166, "die");
    createStaticPhysicsBody(1215, 720, 65, 134, "die");

    createStaticPhysicsBody(1056, 32, 128, 32, "nextLevel");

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
