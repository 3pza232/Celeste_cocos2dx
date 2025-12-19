#include "level_02.h"

void Level_02::createBackground() {

    cocos2d::Sprite *backgroundSprite1 = cocos2d::Sprite::create("level/xumu/L2/xumu2_LG3.png");
    backgroundSprite1->setAnchorPoint(cocos2d::Vec2(0, 0));
    backgroundSprite1->setPosition(0, 0);
    this->addChild(backgroundSprite1, 0);

    cocos2d::Sprite *backgroundSprite2 = cocos2d::Sprite::create("level/xumu/L1/xumu1_LG4.png");
    backgroundSprite2->setAnchorPoint(cocos2d::Vec2(0, 0));
    backgroundSprite2->setPosition(0, 0);
    this->addChild(backgroundSprite2, -1);

    cocos2d::Sprite *backgroundSprite3 = cocos2d::Sprite::create("level/xumu/xumu_BG.png");
    backgroundSprite3->setAnchorPoint(cocos2d::Vec2(0, 0));
    backgroundSprite3->setPosition(0, 0);
    this->addChild(backgroundSprite3, -2);
}

void Level_02::createPhysicsBodies() {
    createStaticPhysicsBody(-5, 720, 5, 2000, "leftWall");
    createStaticPhysicsBody(0, 720, 256, 124);
    createStaticPhysicsBody(384, 596, 258, 30);
    createStaticPhysicsBody(418, 720, 222, 124);
    createStaticPhysicsBody(514, 562, 160, 220);
    createStaticPhysicsBody(768, 720, 130, 250);
    createStaticPhysicsBody(1024, 612, 64, 18);
    createStaticPhysicsBody(1088, 720, 194, 122);
    createStaticPhysicsBody(1088, 594, 194, 156);
    createStaticPhysicsBody(1056, 438, 98, 96);
    createStaticPhysicsBody(1056, 342, 66, 98);

    createStaticPhysicsBody(1440, 370, 66, 318);
    createStaticPhysicsBody(1502, 244, 36, 192);
    createStaticPhysicsBody(1376, 720, 226, 122);
    createStaticPhysicsBody(1474, 598, 128, 28);
    createStaticPhysicsBody(1536, 566, 98, 64);
    createStaticPhysicsBody(1728, 720, 124, 282);
    createStaticPhysicsBody(1758, 438, 94, 160);

    // 死亡
    createStaticPhysicsBody(226, 725, 210, 5, "die");
    createStaticPhysicsBody(610, 725, 190, 5, "die");
    createStaticPhysicsBody(866, 725, 252, 5, "die");
    createStaticPhysicsBody(1284, 725, 156, 5, "die");
    createStaticPhysicsBody(1570, 725, 192, 5, "die");

    createStaticPhysicsBody(1852, 720, 5, 2000, "nextLevel");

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
