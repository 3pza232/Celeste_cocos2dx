#include "level_06.h"

void Level_06::createBackground() {

    cocos2d::Sprite *backgroundSprite = cocos2d::Sprite::create("level/level/L3/level3.png");
    backgroundSprite->setAnchorPoint(cocos2d::Vec2(0, 0));
    backgroundSprite->setPosition(0, 0);
    this->addChild(backgroundSprite, 0);
}

void Level_06::createPhysicsBodies() {
    createStaticPhysicsBody(0, 720, 128, 112);
    createStaticPhysicsBody(0, 608, 32, 192);
    createStaticPhysicsBody(0, 416, 64, 256);
    createStaticPhysicsBody(64, 320, 24, 64);
    createStaticPhysicsBody(0, 160, 128, 160);
    createStaticPhysicsBody(128, 64, 64, 64);
    createStaticPhysicsBody(192, 32, 416, 32);
    createStaticPhysicsBody(480, 48, 58, 16);
    createStaticPhysicsBody(608, 64, 96, 64);

    createStaticPhysicsBody(128, 720, 704, 48);
    createStaticPhysicsBody(448, 672, 64, 64);
    createStaticPhysicsBody(832, 720, 24, 24);
    createStaticPhysicsBody(1248, 720, 32, 560);
    createStaticPhysicsBody(832, 64, 448, 64);
    createStaticPhysicsBody(1152, 96, 128, 32);
    createStaticPhysicsBody(1216, 160, 64, 64);

    createStaticPhysicsBody(736, 192, 96, 32);
    createStaticPhysicsBody(576, 256, 256, 64);
    createStaticPhysicsBody(608, 288, 224, 32);
    createStaticPhysicsBody(640, 384, 192, 96);
    createStaticPhysicsBody(736, 416, 96, 32);
    createStaticPhysicsBody(736, 480, 64, 64);
    createStaticPhysicsBody(768, 544, 32, 64);
    createStaticPhysicsBody(832, 356, 24, 68);

    createStaticPhysicsBody(856, 725, 392, 5, "die");
    createStaticPhysicsBody(704, 0, 128, 5, "nextLevel");



    // 四个浮板
    createZone(928, 632, 96, 32, 0x03, "floatPlatform_1", cocos2d::Sprite::create("trap/floatPlatform.png"),
               "floatPlatform_1_sprite");
    createZone(1088, 536, 96, 32, 0x03, "floatPlatform_2", cocos2d::Sprite::create("trap/floatPlatform.png"),
               "floatPlatform_2_sprite");
    createZone(896, 440, 96, 32, 0x03, "floatPlatform_3", cocos2d::Sprite::create("trap/floatPlatform.png"),
               "floatPlatform_3_sprite");
    createZone(960, 280, 96, 32, 0x03, "floatPlatform_4", cocos2d::Sprite::create("trap/floatPlatform.png"),
               "floatPlatform_4_sprite");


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
