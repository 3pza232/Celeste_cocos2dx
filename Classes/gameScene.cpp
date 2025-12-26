/****************************************************************************
 Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.

 http://www.cocos2d-x.org

 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:

 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.

 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 THE SOFTWARE.
 ****************************************************************************/

#include "gameScene.h"
#include <fstream>

USING_NS_CC;

Scene *GameScene::createScene() {
    return GameScene::create();
}

GameScene::~GameScene() {
    if (_keyboardListener) {
        Director::getInstance()->getEventDispatcher()->removeEventListener(_keyboardListener);
        _keyboardListener = nullptr;
    }
    if (currentAction) {
        currentAction->release();
        currentAction = nullptr;
    }
}

// on "init" you need to initialize your instance
bool GameScene::init() {
    //////////////////////////////
    // 1. super init first
    if (!Scene::init() || !Scene::initWithPhysics()) {
        return false;
    }

    auto visibleSize = Director::getInstance()->getVisibleSize();
    auto origin = cocos2d::Director::getInstance()->getVisibleOrigin();

    _keyboardListener = EventListenerKeyboard::create();

    AudioEngine::stopAll();
    AudioEngine::play2d("music/ui_main_title_firstinput.mp3", false);
    mainSceneBgm = AudioEngine::play2d("music/mainmenu_background_loop.mp3", true);

    fontPath_CN = "fonts/font.ttf";
    fontPath_EN = "fonts/arial.ttf";

    // 主界面背景
    backgroundMoveSpeed = 50.F;
    backgroundX1 = origin.x;
    backgroundX2 = origin.x + visibleSize.width;

    currentGameState = GameState::STARTMENU;

    helpFlag = false;

    // 游戏关卡
    gameLevel = 0;
    level = nullptr;
    std::fstream file_in("gameLevel.txt", std::ios::in);
    if (file_in.is_open()) {
        file_in >> gameLevel;
    }
    file_in.close();

    titleFlag = 0; // 当前选择哪一项
    titlePosX = visibleSize.width / 2.F;
    titlePosY = visibleSize.height - 150.F;

    // 图标和文字的横坐标
    startIconPosX = visibleSize.width / 2.F + 200.F;
    textPosX = startIconPosX + 50.F;
    // 各选项的纵坐标
    newGamePosY = visibleSize.height / 2.F;
    continuePosY = visibleSize.height / 2.F - 50.F;
    settingPosY = visibleSize.height / 2.F - 100.F;
    quitPosY = visibleSize.height / 2.F - 150.F;
    // 当前选项图标纵坐标
    startIconPosY = newGamePosY;

    // 暂停
    isOpenPauseMenu = false;
    pauseFlag = 0;

    curtainTimer = 0.F;
    curtainSprite = nullptr;
    currentAction = nullptr;
    isCurtaionAnimationFinish = false;

    // 角色动作缓存
    loadPlayerAnimations();
    player = new Player();

    startScene();
    keymaps();

    if (_eventDispatcher) {
        _eventDispatcher->addEventListenerWithSceneGraphPriority(_keyboardListener, this);
    }

    setupTouchController();

    this->scheduleUpdate();

    return true;
}

void GameScene::gameStateChange() {
    // 在所有状态切换前，确保控制器不会被移除
    if (_touchController) {
        _touchController->retain();
    }

    switch (currentGameState) {
        case GameState::STARTMENU:
            this->removeAllChildren();
            if (!helpFlag) {
                AudioEngine::stopAll();
                mainSceneBgm = AudioEngine::play2d("music/mainmenu_background_loop.mp3", true);
            }
            helpFlag = false;
            startScene();
            keymaps();
            break;
        case GameState::NEWGAME:
            gameLevel = 0;
        case GameState::CONTINUE:
            helpFlag = false;
            AudioEngine::stopAll();
            cocos2d::AudioEngine::play2d("music/gameplayBGM.mp3", true);
            this->removeAllChildren();
            gameLevelScene(gameLevel, player);
            break;
        case GameState::HELP:
            helpFlag = true;
            cocos2d::AudioEngine::play2d("music/ui_game_hotspot_note_in.mp3", false);
            helpScene();
            break;
        case GameState::QUIT:
            cocos2d::Director::getInstance()->end();
            return;
        default:
            break;
    }

    // 在所有状态切换后，重新添加控制器
    if (_touchController) {
        this->addChild(_touchController, 999);
        _touchController->release();
    }
}

void GameScene::setupTouchController() {
// 只在Android平台创建触摸控制器
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
    _touchController = touchController::create();
    if (_touchController) {
        // 添加到场景，设置高z-order确保在最上面
        this->addChild(_touchController, 999);

        // 设置按键回调
        _touchController->setKeyPressedCallback([this](cocos2d::EventKeyboard::KeyCode keyCode) {
            // 首先，调用GameScene的键盘监听器（处理菜单、暂停等）
            if (_keyboardListener && _keyboardListener->onKeyPressed) {
                _keyboardListener->onKeyPressed(keyCode, nullptr);
            }

            // 其次，如果是在游戏状态且没有打开暂停菜单，直接调用Player的键盘处理
            // 这是因为Player的onKeyPressed需要被调用才能处理移动、跳跃等
            if (player && (currentGameState == GameState::CONTINUE || currentGameState == GameState::NEWGAME) &&
                !isOpenPauseMenu) {
                player->onKeyPressed(keyCode);
            }
        });

        _touchController->setKeyReleasedCallback([this](cocos2d::EventKeyboard::KeyCode keyCode) {
            // 首先，调用GameScene的键盘监听器
            if (_keyboardListener && _keyboardListener->onKeyReleased) {
                _keyboardListener->onKeyReleased(keyCode, nullptr);
            }

            // 其次，如果是在游戏状态且没有打开暂停菜单，直接调用Player的键盘释放处理
            if (player && (currentGameState == GameState::CONTINUE || currentGameState == GameState::NEWGAME) &&
                !isOpenPauseMenu) {
                player->onKeyReleased(keyCode);
            }
        });
    }
#endif
}

void GameScene::update(float delta) {
    switch (currentGameState) {
        case GameState::STARTMENU:
            backgroundMove(delta);
            break;
        case GameState::NEWGAME:
        case GameState::CONTINUE:
            if (_touchController) {
                // 获取摄像机位置
                auto camera = cocos2d::Camera::getDefaultCamera();
                if (camera) {
                    cocos2d::Vec2 cameraPos = camera->getPosition();
                    auto visibleSize = cocos2d::Director::getInstance()->getVisibleSize();

                    // 控制器放在屏幕左下角（相对摄像机）
                    float controllerX = cameraPos.x - visibleSize.width / 2;
                    float controllerY = cameraPos.y - visibleSize.height / 2;

                    _touchController->setPosition(controllerX, controllerY);
                }
            }

            if (!isCurtaionAnimationFinish && curtainTimer == 0) {
                playAnimation("black_0", 10, 0.06F, false, false);
            }
            if (!isCurtaionAnimationFinish) {
                curtainTimer += delta;
                if (curtainTimer >= 0.6F) {
                    isCurtaionAnimationFinish = true;
                    curtainTimer = 0;
                }
            }
            if (isCurtaionAnimationFinish) {
                if (player && !isOpenPauseMenu) {
                    int flag = player->update(delta);
                    switch (flag) {
                        case 0:
                            // 正常游戏
                            break;
                        case 1:
                            gameLevel = (gameLevel + 1) % 8;
                        case 2: {
                            // 保存虚拟控制器引用
                            Node *savedController = nullptr;
                            if (_touchController) {
                                savedController = _touchController;
                                savedController->retain();
                                // 从父节点移除但不删除
                                savedController->removeFromParent();
                            }

                            this->removeAllChildren();
                            gameLevelScene(gameLevel, player);

                            // 重新添加虚拟控制器
                            if (savedController) {
                                this->addChild(savedController, 999); // 重新添加到场景
                                savedController->release();           // 释放之前retain的引用
                            }

                            curtainSprite = nullptr; // 重要，不然清空后指向未知区域
                            isCurtaionAnimationFinish = false;
                        } break;
                        case 3:
                            currentGameState = static_cast<GameState>(-1);
                            gameStateChange();
                            break;
                        default:
                            break;
                    }
                }
            }
            break;
        case GameState::HELP:
            backgroundMove(delta);
            break;
        default:
            break;
    }
}

void GameScene::loadPlayerAnimations() {
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/idle/idle_0.plist"); // 闲置动作1
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/idle/idle_1.plist"); // 闲置动作2

    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/move/Move.plist");           // 移动
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/move/MoveTurn.plist");       // 转向
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/crouch/crouch_00.plist");    // 蹲着
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/crouch/MoveToCrouch.plist"); // 蹲着移动

    // 跳跃
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/jump/jumpup.plist");
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/jump/jumpmove.plist");
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/jump/Bjumpup.plist");
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/jump/Bjumpmove.plist");

    // 下落 (0是垂直下落，1是斜向下落)
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/drop/drop0.plist");
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/drop/drop1.plist");
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/drop/Bdrop0.plist");
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/drop/Bdrop1.plist");

    // 落地
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/landing/landing0.plist");
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/landing/landing1.plist");
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/landing/landing2.plist");
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/landing/landing3.plist");

    // 死亡和重生
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/death/death.plist");   // 死亡
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/death/Bdeath.plist");  // 死亡(蓝发)
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/death/Respawn.plist"); // 重生

    // 转场的黑色幕布
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("eff/black.plist");

    // 冲刺
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/dash/dashmoveup.plist");
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/dash/dashup.plist");

    // 爬墙
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/holdwall/holdwall.plist"); // 扒在墙上
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/holdwall/Bholdwall.plist");
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/holdwall/holdwallup.plist");   // 向上
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/holdwall/holdwalldown.plist"); // 向下
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/holdwall/Bholdwallup.plist");
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("movement/holdwall/Bholdwalldown.plist");

    // 跳板
    cocos2d::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("jumptable/jumpTable.plist");
}

void GameScene::playAnimation(std::string frameNamePrefix, int totalFrames, float delayPerUnit, bool isLoop,
                              bool isSetRestoreOriginalFrame) {

    if (!curtainSprite) {
        curtainSprite = cocos2d::Sprite::create();
        curtainSprite->setAnchorPoint(cocos2d::Vec2(0, 0));
        curtainSprite->setPosition(cocos2d::Vec2(0, 0));
        this->addChild(curtainSprite, 15);
    }

    cocos2d::Vector<cocos2d::SpriteFrame *> frames;

    for (int i = 0; i < totalFrames; i++) {
        std::string frameName = frameNamePrefix + std::to_string(i) + ".png";
        auto frame = cocos2d::SpriteFrameCache::getInstance()->getSpriteFrameByName(frameName);
        if (frame) {
            frames.pushBack(frame);
        }
    }
    if (frames.empty()) {
        return;
    }

    auto animation = cocos2d::Animation::createWithSpriteFrames(frames);
    animation->setDelayPerUnit(delayPerUnit);
    animation->setRestoreOriginalFrame(isSetRestoreOriginalFrame);

    // 创建动画动作
    auto animate = cocos2d::Animate::create(animation);
    auto repeat = cocos2d::RepeatForever::create(animate);

    // 是否循环播放
    if (!isLoop) {
        currentAction = curtainSprite->runAction(animate);
    } else {
        currentAction = curtainSprite->runAction(repeat);
    }
    currentAction->retain(); // 保持引用，防止被自动释放
}

void GameScene::menuCloseCallback(Ref *pSender) {
    // Close the cocos2d-x game scene and quit the application
    Director::getInstance()->end();

    /*To navigate back to native iOS screen(if present) without quitting the
     * application  ,do not use Director::getInstance()->end() as given
     * above,instead trigger a custom event created in RootViewController.mm as
     * below*/

    // EventCustom customEndEvent("game_scene_close_event");
    //_eventDispatcher->dispatchEvent(&customEndEvent);
}
