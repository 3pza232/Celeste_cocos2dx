#include "gameScene.h"

void GameScene::startScene() {
    auto visibleSize = cocos2d::Director::getInstance()->getVisibleSize();
    auto origin = cocos2d::Director::getInstance()->getVisibleOrigin();

    // 最底背景
    if ((_Start_BG_Texture = cocos2d::Director::getInstance()->getTextureCache()->addImage("mainMenu/Start_BG.png"))) {
        _Start_BG_Sprite = cocos2d::Sprite::createWithTexture(_Start_BG_Texture);
        _Start_BG_Sprite->setPosition(visibleSize.width / 2.F, visibleSize.height / 2.F);
        this->addChild(_Start_BG_Sprite, -3);
    } else {
        auto errorLabel = cocos2d::Label::createWithSystemFont("Start_BG.png loading failed!", "arial.ttf", 18);
        errorLabel->setPosition(cocos2d::Vec2(visibleSize.width / 2, visibleSize.height / 2));
        errorLabel->setTextColor(cocos2d::Color4B(0xFF, 0x00, 0x00, 0xFF));
        this->addChild(errorLabel, 100);
    }

    // 次底背景(天空和山脉)
    if ((_sky_02_Texture = cocos2d::Director::getInstance()->getTextureCache()->addImage("mainMenu/sky_02.png"))) {

        _sky_02_Sprite1 = cocos2d::Sprite::createWithTexture(_sky_02_Texture);
        _sky_02_Sprite1->setAnchorPoint(cocos2d::Vec2(0, 1));
        _sky_02_Sprite2 = cocos2d::Sprite::createWithTexture(_sky_02_Texture);
        _sky_02_Sprite2->setAnchorPoint(cocos2d::Vec2(0, 1));

        _sky_02_Sprite1->setPosition(backgroundX1, origin.y + visibleSize.height);
        _sky_02_Sprite2->setPosition(backgroundX2, origin.y + visibleSize.height);

        this->addChild(_sky_02_Sprite1, -2);
        this->addChild(_sky_02_Sprite2, -2);
    } else {
        auto errorLabel = cocos2d::Label::createWithSystemFont("sky_02.png loading failed!", "arial.ttf", 18);
        errorLabel->setPosition(visibleSize.width / 2.F, visibleSize.height / 2.F);
        errorLabel->setTextColor(cocos2d::Color4B(0xFF, 0x00, 0x00, 0xFF));
        this->addChild(errorLabel, 100);
    }

    // 标题
    if ((_title_00_Texture = cocos2d::Director::getInstance()->getTextureCache()->addImage("mainMenu/title_00.png"))) {
        _title_00_Sprite = cocos2d::Sprite::createWithTexture(_title_00_Texture);
        _title_00_Sprite->setPosition(titlePosX, titlePosY);
        this->addChild(_title_00_Sprite, -1);
    } else {
        auto errorLabel = cocos2d::Label::createWithSystemFont("title_00.png loading failed!", "arial.ttf", 18);
        errorLabel->setPosition(visibleSize.width / 2.F, visibleSize.height / 2.F - 200.F);
        this->addChild(errorLabel, 100);
    }

    // 当前选项前的图标
    if ((_mountain_00_Texture =
             cocos2d::Director::getInstance()->getTextureCache()->addImage("mainMenu/mountain_00.png"))) {
        _mountain_00_Sprite = cocos2d::Sprite::createWithTexture(_mountain_00_Texture);
        _mountain_00_Sprite->setScale(0.04);
        _mountain_00_Sprite->setPosition(startIconPosX, startIconPosY);
        this->addChild(_mountain_00_Sprite, -1);
    } else {
        auto errorLabel = cocos2d::Label::createWithSystemFont("mountain_00.png loading failed!", "arial.ttf", 18);
        errorLabel->setPosition(visibleSize.width / 2.F, visibleSize.height / 2.F - 200.F);
        this->addChild(errorLabel, 100);
    }

    // 游戏初始界面选项文字设置
    auto newGameLabel = cocos2d::Label::createWithTTF("New Game", fontPath_EN, 30);
    newGameLabel->setAnchorPoint(cocos2d::Vec2(0, 0.5));
    newGameLabel->setPosition(textPosX, newGamePosY);
    this->addChild(newGameLabel, -1);
    auto continueLabel = cocos2d::Label::createWithTTF("Continue", fontPath_EN, 30);
    continueLabel->setAnchorPoint(cocos2d::Vec2(0, 0.5));
    continueLabel->setPosition(textPosX, continuePosY);
    this->addChild(continueLabel, -1);
    auto settingLabel = cocos2d::Label::createWithTTF("Help", fontPath_EN, 30);
    settingLabel->setAnchorPoint(cocos2d::Vec2(0, 0.5));
    settingLabel->setPosition(textPosX, settingPosY);
    this->addChild(settingLabel, -1);
    auto quitLabel = cocos2d::Label::createWithTTF("Quit", fontPath_EN, 30);
    quitLabel->setAnchorPoint(cocos2d::Vec2(0, 0.5));
    quitLabel->setPosition(textPosX, quitPosY);
    this->addChild(quitLabel, -1);
}

// 更新在初始界面选择时的图标
void GameScene::updateStartIconPos() {
    switch (titleFlag) {
        case 0:
            startIconPosY = newGamePosY;
            break;
        case 1:
            startIconPosY = continuePosY;
            break;
        case 2:
            startIconPosY = settingPosY;
            break;
        case 3:
            startIconPosY = quitPosY;
            break;
        default:
            break;
    }
    _mountain_00_Sprite->setPosition(startIconPosX, startIconPosY);
}

void GameScene::backgroundMove(float delta) {
    auto visibleSize = cocos2d::Director::getInstance()->getVisibleSize();

    float movingDistance = delta * backgroundMoveSpeed;

    backgroundX1 =
        ((backgroundX1 - movingDistance) <= -visibleSize.width) ? visibleSize.width : backgroundX1 - movingDistance;
    backgroundX2 =
        ((backgroundX2 - movingDistance) <= -visibleSize.width) ? visibleSize.width : backgroundX2 - movingDistance;

    _sky_02_Sprite1->setPositionX(backgroundX1);
    _sky_02_Sprite2->setPositionX(backgroundX2);
}

void GameScene::helpScene() {
    auto visibleSize = cocos2d::Director::getInstance()->getVisibleSize();

    ///////////////////////////// 按键 /////////////////////////////
    if ((_quitWindow_00_Texture =
             cocos2d::Director::getInstance()->getTextureCache()->addImage("mainMenu/quitWindow_00.png"))) {
        _quitWindow_00_Sprite = cocos2d::Sprite::createWithTexture(_quitWindow_00_Texture);
        _quitWindow_00_Sprite->setScale(0.75);
        _quitWindow_00_Sprite->setPosition(visibleSize.width / 2.F, visibleSize.height / 2.F);
        this->addChild(_quitWindow_00_Sprite, 0);
    } else {
        auto errorLabel = cocos2d::Label::createWithSystemFont("quitWindow_00.png loading failed!", "arial.ttf", 18);
        errorLabel->setPosition(visibleSize.width / 2.F, visibleSize.height / 2.F);
        this->addChild(errorLabel, 100);
    }

    if ((_w_keyboard_Texture = cocos2d::Director::getInstance()->getTextureCache()->addImage("keyboard/W.png"))) {
        _w_keyboard_Sprite = cocos2d::Sprite::createWithTexture(_w_keyboard_Texture);
        _w_keyboard_Sprite->setPosition(visibleSize.width / 2.F - 100.F, visibleSize.height / 2.F + 40.F);
        this->addChild(_w_keyboard_Sprite, 1);
    } else {
        auto errorLabel = cocos2d::Label::createWithSystemFont("w.png loading failed!", "arial.ttf", 18);
        errorLabel->setPosition(visibleSize.width / 2.F, visibleSize.height / 2.F);
        this->addChild(errorLabel, 100);
    }

    if ((_s_keyboard_Texture = cocos2d::Director::getInstance()->getTextureCache()->addImage("keyboard/S.png"))) {
        _s_keyboard_Sprite = cocos2d::Sprite::createWithTexture(_s_keyboard_Texture);
        _s_keyboard_Sprite->setPosition(visibleSize.width / 2.F - 100.F, visibleSize.height / 2.F - 10.F);
        this->addChild(_s_keyboard_Sprite, 1);
    } else {
        auto errorLabel = cocos2d::Label::createWithSystemFont("s.png loading failed!", "arial.ttf", 18);
        errorLabel->setPosition(visibleSize.width / 2.F, visibleSize.height / 2.F);
        this->addChild(errorLabel, 100);
    }

    if ((_a_keyboard_Texture = cocos2d::Director::getInstance()->getTextureCache()->addImage("keyboard/A.png"))) {
        _a_keyboard_Sprite = cocos2d::Sprite::createWithTexture(_a_keyboard_Texture);
        _a_keyboard_Sprite->setPosition(visibleSize.width / 2.F - 150.F, visibleSize.height / 2.F - 10.F);
        this->addChild(_a_keyboard_Sprite, 1);
    } else {
        auto errorLabel = cocos2d::Label::createWithSystemFont("a.png loading failed!", "arial.ttf", 18);
        errorLabel->setPosition(visibleSize.width / 2.F, visibleSize.height / 2.F);
        this->addChild(errorLabel, 100);
    }

    if ((_d_keyboard_Texture = cocos2d::Director::getInstance()->getTextureCache()->addImage("keyboard/D.png"))) {
        _d_keyboard_Sprite = cocos2d::Sprite::createWithTexture(_d_keyboard_Texture);
        _d_keyboard_Sprite->setPosition(visibleSize.width / 2.F - 50.F, visibleSize.height / 2.F - 10.F);
        this->addChild(_d_keyboard_Sprite, 1);
    } else {
        auto errorLabel = cocos2d::Label::createWithSystemFont("d.png loading failed!", "arial.ttf", 18);
        errorLabel->setPosition(visibleSize.width / 2.F, visibleSize.height / 2.F);
        this->addChild(errorLabel, 100);
    }

    if ((_esc_keyboard_Texture = cocos2d::Director::getInstance()->getTextureCache()->addImage("keyboard/Esc.png"))) {
        _esc_keyboard_Sprite = cocos2d::Sprite::createWithTexture(_esc_keyboard_Texture);
        _esc_keyboard_Sprite->setPosition(visibleSize.width / 2.F + 100.F, visibleSize.height / 2.F + 40.F);
        this->addChild(_esc_keyboard_Sprite, 1);
    } else {
        auto errorLabel = cocos2d::Label::createWithSystemFont("Esc.png loading failed!", "arial.ttf", 18);
        errorLabel->setPosition(visibleSize.width / 2.F, visibleSize.height / 2.F);
        this->addChild(errorLabel, 100);
    }

    if ((_j_keyboard_Texture = cocos2d::Director::getInstance()->getTextureCache()->addImage("keyboard/J.png"))) {
        _j_keyboard_Sprite = cocos2d::Sprite::createWithTexture(_j_keyboard_Texture);
        _j_keyboard_Sprite->setPosition(visibleSize.width / 2.F + 50.F, visibleSize.height / 2.F - 10.F);
        this->addChild(_j_keyboard_Sprite, 1);
    } else {
        auto errorLabel = cocos2d::Label::createWithSystemFont("J.png loading failed!", "arial.ttf", 18);
        errorLabel->setPosition(visibleSize.width / 2.F, visibleSize.height / 2.F);
        this->addChild(errorLabel, 100);
    }

    if ((_k_keyboard_Texture = cocos2d::Director::getInstance()->getTextureCache()->addImage("keyboard/K.png"))) {
        _k_keyboard_Sprite = cocos2d::Sprite::createWithTexture(_k_keyboard_Texture);
        _k_keyboard_Sprite->setPosition(visibleSize.width / 2.F + 100.F, visibleSize.height / 2.F - 10.F);
        this->addChild(_k_keyboard_Sprite, 1);
    } else {
        auto errorLabel = cocos2d::Label::createWithSystemFont("K.png loading failed!", "arial.ttf", 18);
        errorLabel->setPosition(visibleSize.width / 2.F, visibleSize.height / 2.F);
        this->addChild(errorLabel, 100);
    }

    if ((_l_keyboard_Texture = cocos2d::Director::getInstance()->getTextureCache()->addImage("keyboard/L.png"))) {
        _l_keyboard_Sprite = cocos2d::Sprite::createWithTexture(_l_keyboard_Texture);
        _l_keyboard_Sprite->setPosition(visibleSize.width / 2.F + 150.F, visibleSize.height / 2.F - 10.F);
        this->addChild(_l_keyboard_Sprite, 1);
    } else {
        auto errorLabel = cocos2d::Label::createWithSystemFont("L.png loading failed!", "arial.ttf", 18);
        errorLabel->setPosition(visibleSize.width / 2.F, visibleSize.height / 2.F);
        this->addChild(errorLabel, 100);
    }

    ///////////////////////////// 键位显示信息 /////////////////////////////
    auto moveLabel = cocos2d::Label::createWithTTF("Move", fontPath_EN, 16);
    moveLabel->setPosition(visibleSize.width / 2.F - 100.F, visibleSize.height / 2.F - 50.F);
    moveLabel->setColor(cocos2d::Color3B(60, 60, 60));
    this->addChild(moveLabel, 1);

    auto returnLabel = cocos2d::Label::createWithTTF("Return", fontPath_EN, 16);
    returnLabel->setPosition(visibleSize.width / 2.F + 170.F, visibleSize.height / 2.F + 40.F);
    returnLabel->setColor(cocos2d::Color3B(60, 60, 60));
    this->addChild(returnLabel, 1);

    auto climbLabel = cocos2d::Label::createWithTTF("Climb", fontPath_EN, 16);
    climbLabel->setPosition(visibleSize.width / 2.F + 50.F, visibleSize.height / 2.F - 50.F);
    climbLabel->setColor(cocos2d::Color3B(60, 60, 60));
    this->addChild(climbLabel, 1);

    auto talkLabel = cocos2d::Label::createWithTTF("Talk", fontPath_EN, 16);
    talkLabel->setPosition(visibleSize.width / 2.F + 50.F, visibleSize.height / 2.F - 75.F);
    talkLabel->setColor(cocos2d::Color3B(60, 60, 60));
    this->addChild(talkLabel, 1);

    auto jumpLabel = cocos2d::Label::createWithTTF("Jump", fontPath_EN, 16);
    jumpLabel->setPosition(visibleSize.width / 2.F + 100.F, visibleSize.height / 2.F - 50.F);
    jumpLabel->setColor(cocos2d::Color3B(60, 60, 60));
    this->addChild(jumpLabel, 1);

    auto sprintLabel = cocos2d::Label::createWithTTF("Sprint", fontPath_EN, 16);
    sprintLabel->setPosition(visibleSize.width / 2.F + 150.F, visibleSize.height / 2.F - 50.F);
    sprintLabel->setColor(cocos2d::Color3B(60, 60, 60));
    this->addChild(sprintLabel, 1);
}
