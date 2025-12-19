#include "level_01.h"

void Level_01::createBackground() {

    cocos2d::Sprite *backgroundSprite1 = cocos2d::Sprite::create("level/xumu/L1/xumu1_LG2.png");
    backgroundSprite1->setAnchorPoint(cocos2d::Vec2(0, 0));
    backgroundSprite1->setPosition(0, 0);
    this->addChild(backgroundSprite1, 0);

    cocos2d::Sprite *backgroundSprite2 = cocos2d::Sprite::create("level/xumu/L1/xumu1_LG4.png");
    backgroundSprite2->setAnchorPoint(cocos2d::Vec2(0, 0));
    backgroundSprite2->setPosition(0, 0);
    this->addChild(backgroundSprite2, -1);

    cocos2d::Sprite *backgroundSprite3 = cocos2d::Sprite::create("level/xumu/L1/xumu1_LG5.png");
    backgroundSprite3->setAnchorPoint(cocos2d::Vec2(0, 0));
    backgroundSprite3->setPosition(0, 0);
    this->addChild(backgroundSprite3, -2);
}

void Level_01::createPhysicsBodies() {
    // createStaticPhysicsBody(0, -5, 1788, 5, "top"); // 天花板，感觉去掉趣味性更大，左右墙反正高跳不出去
    createStaticPhysicsBody(-5, 720, 5, 2000, "leftWall");
    createStaticPhysicsBody(0, 720, 544, 176);
    createStaticPhysicsBody(416, 604, 162, 125);
    createStaticPhysicsBody(738, 288, 94, 64);
    createStaticPhysicsBody(738, 720, 190, 144);
    createStaticPhysicsBody(834, 572, 94, 24);
    createStaticPhysicsBody(832, 544, 64, 64);
    createStaticPhysicsBody(864, 96, 64, 96);
    createStaticPhysicsBody(928, 64, 352, 64);
    createStaticPhysicsBody(993, 128, 255, 64);
    createStaticPhysicsBody(1026, 160, 222, 32);
    createStaticPhysicsBody(1024, 576, 222, 64);
    createStaticPhysicsBody(1056, 720, 162, 142);

    createStaticPhysicsBody(1376, 592, 32, 16);
    createStaticPhysicsBody(1406, 720, 162, 144);
    createStaticPhysicsBody(1504, 576, 64, 96);
    createStaticPhysicsBody(1666, 720, 128, 112);

    // 触发死亡
    createStaticPhysicsBody(542, 725, 194, 5, "die");
    createStaticPhysicsBody(930, 725, 126, 5, "die");
    createStaticPhysicsBody(1218, 725, 222, 5, "die");
    createStaticPhysicsBody(1536, 725, 158, 5, "die");

    // 雪块坠落检测区域
    createZone(1024, 512, 222, 100, 0x00, "fallSnowBlockZone");

    createStaticPhysicsBody(1788, 720, 5, 2000, "nextLevel");

    // 冰块
    cocos2d::Sprite *snowBlockSprite = cocos2d::Sprite::create("trap/SnowBlock.png");
    snowBlockMaterial.friction = 0.75F;
    snowBlockMaterial.restitution = 0;
    snowBlockMaterial.density = 0.9F;
    createPhysicsBodyWithSprite(1024, 290, 224, 128, snowBlockBodyNode, snowBlockMaterial, *snowBlockSprite,
                                "snowBlock");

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

cocos2d::PhysicsBody *Level_01::getSnowBlockBody() {
    return snowBlockBodyNode->getPhysicsBody();
}
