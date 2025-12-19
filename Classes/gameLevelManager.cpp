#include "gameScene.h"
#include "level/level_00.h"
#include "level/level_01.h"
#include "level/level_02.h"
#include "level/level_03.h"
#include "level/level_04.h"
#include "level/level_05.h"
#include "level/level_06.h"
#include "level/level_end.h"

void GameScene::gameLevelScene(int gameLevel, Player *&player) {
    switch (gameLevel) {
        case 0: {
            level = Level_00::create();
            break;
        }
        case 1: {
            level = Level_01::create();
            break;
        }
        case 2: {
            level = Level_02::create();
            break;
        }
        case 3: {
            level = Level_03::create();
            break;
        }
        case 4: {
            level = Level_04::create();
            break;
        }
        case 5: {
            level = Level_05::create();
            break;
        }
        case 6: {
            level = Level_06::create();
            break;
        }
        case 7: {
            level = Level_end::create();
            break;
        }
        default: {
            level = Level_00::create();
            break;
        }
    }
    std::string levelName = "level_0" + std::to_string(gameLevel);
    if (level && player) {
        level->setPlayer(player);
        level->setName(levelName);
        this->addChild(level, 0); // 在加入子节点初始化完成后再对其进行操作，不然将发生空指针错误

        // 摄像机重置到最开始的左边，不然在切换关卡后幕布动画后面的背景显示错误的位置
        auto camera = cocos2d::Camera::getDefaultCamera();
        if (camera) {
            float screenWidth = cocos2d::Director::getInstance()->getVisibleSize().width;
            float screenHeight = cocos2d::Director::getInstance()->getVisibleSize().height;
            camera->setPosition(cocos2d::Vec2(screenWidth / 2, screenHeight / 2));
        }
    }
}
