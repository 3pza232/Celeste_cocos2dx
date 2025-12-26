#include "gameScene.h"

void GameScene::pauseScene() {

    cocos2d::AudioEngine::play2d("music/ui_game_hotspot_note_in.mp3", false);

    if (!isOpenPauseMenu) {
        isOpenPauseMenu = true;

        auto mapPosition = cocos2d::Camera::getDefaultCamera()->getPosition();

        pauseIconPosX = mapPosition.x - 125.F;
        pauseIconPosY = mapPosition.y + 100.F;
        pauseTextPosX = pauseIconPosX + 75.F;
        backGameTextPosY = mapPosition.y + 100.F;
        saveGameTextPosY = backGameTextPosY - 50.F;
        quitToMenuPosY = saveGameTextPosY - 50.F;
        quitGamePosY = quitToMenuPosY - 50.F;

        _pauseMenuSprite = cocos2d::Sprite::create("pauseMenu/pause_Menu.png");
        _pauseMenuSprite->setScale(0.75);
        _pauseMenuSprite->setPosition(mapPosition);
        this->addChild(_pauseMenuSprite, 10);

        auto pauseLabel = cocos2d::Label::createWithTTF(u8"暂停", fontPath_CN, 36);
        pauseLabel->setPosition(mapPosition.x, mapPosition.y + 200.F);
        pauseLabel->setColor(cocos2d::Color3B(10, 10, 10));
        pauseLabel->setTag(100);
        this->addChild(pauseLabel, 11);

        _mountain_00_Sprite_pause = cocos2d::Sprite::createWithTexture(_mountain_00_Texture);
        _mountain_00_Sprite_pause->setScale(0.04);
        _mountain_00_Sprite_pause->setPosition(pauseIconPosX, pauseIconPosY);
        this->addChild(_mountain_00_Sprite_pause, 11);

        auto backGameLabel = cocos2d::Label::createWithTTF(u8"返回游戏", fontPath_CN, 30);
        backGameLabel->setAnchorPoint(cocos2d::Vec2(0, 0.5));
        backGameLabel->setColor(cocos2d::Color3B(30, 30, 30));
        backGameLabel->setPosition(pauseTextPosX, backGameTextPosY);
        backGameLabel->setTag(101);
        this->addChild(backGameLabel, 11);

        auto saveGameLabel = cocos2d::Label::createWithTTF(u8"保存游戏进度", fontPath_CN, 30);
        saveGameLabel->setAnchorPoint(cocos2d::Vec2(0, 0.5));
        saveGameLabel->setColor(cocos2d::Color3B(30, 30, 30));
        saveGameLabel->setPosition(pauseTextPosX, saveGameTextPosY);
        saveGameLabel->setTag(102);
        this->addChild(saveGameLabel, 11);

        auto quitToMenuLabel = cocos2d::Label::createWithTTF(u8"返回主界面", fontPath_CN, 30);
        quitToMenuLabel->setAnchorPoint(cocos2d::Vec2(0, 0.5));
        quitToMenuLabel->setColor(cocos2d::Color3B(30, 30, 30));
        quitToMenuLabel->setPosition(pauseTextPosX, quitToMenuPosY);
        quitToMenuLabel->setTag(103);
        this->addChild(quitToMenuLabel, 11);

        auto quitGameLabel = cocos2d::Label::createWithTTF(u8"退出游戏", fontPath_CN, 30);
        quitGameLabel->setAnchorPoint(cocos2d::Vec2(0, 0.5));
        quitGameLabel->setColor(cocos2d::Color3B(30, 30, 30));
        quitGameLabel->setPosition(pauseTextPosX, quitGamePosY);
        quitGameLabel->setTag(104);
        this->addChild(quitGameLabel, 11);
    } else {
        isOpenPauseMenu = false;

        if (_pauseMenuSprite) {
            this->removeChild(_pauseMenuSprite);
            _pauseMenuSprite = nullptr;
        }
        if (_mountain_00_Sprite_pause) {
            this->removeChild(_mountain_00_Sprite_pause);
            _mountain_00_Sprite_pause = nullptr;
        }

        this->removeChildByTag(100);
        this->removeChildByTag(101);
        this->removeChildByTag(102);
        this->removeChildByTag(103);
        this->removeChildByTag(104);
    }

    if (_touchController) {
        this->reorderChild(_touchController, 999);
    }
}

void GameScene::updatePauseMenuIconPos() {
    switch (pauseFlag) {
        case 0:
            pauseIconPosY = backGameTextPosY;
            break;
        case 1:
            pauseIconPosY = saveGameTextPosY;
            break;
        case 2:
            pauseIconPosY = quitToMenuPosY;
            break;
        case 3:
            pauseIconPosY = quitGamePosY;
            break;
        default:
            break;
    }
    _mountain_00_Sprite_pause->setPosition(pauseIconPosX, pauseIconPosY);
}
