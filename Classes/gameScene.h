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

#ifndef __HELLOWORLD_SCENE_H__
#define __HELLOWORLD_SCENE_H__

#include "audio/include/AudioEngine.h"
#include "cocos2d.h"
#include "level/level_base.h"
#include "player/player.h"
#include "touchController.h"

class touchController;

enum class GameState { STARTMENU = -1, NEWGAME = 0, CONTINUE = 1, HELP = 2, QUIT = 3 };

class GameScene : public cocos2d::Scene {
private:
    touchController *_touchController;

    ////////////////////// 开始界面相关资源 //////////////////////
    // 开始背景 (消耗6) | 最底层 (设置为-3)
    cocos2d::Texture2D *_Start_BG_Texture;
    cocos2d::Sprite *_Start_BG_Sprite;

    // 背景的天空云朵之类的 | -2
    cocos2d::Texture2D *_sky_02_Texture;
    cocos2d::Sprite *_sky_02_Sprite1;
    cocos2d::Sprite *_sky_02_Sprite2;
    float backgroundMoveSpeed;
    float backgroundX1;
    float backgroundX2;

    // 标题 | -1
    cocos2d::Texture2D *_title_00_Texture;
    cocos2d::Sprite *_title_00_Sprite;
    float titlePosX;
    float titlePosY;

    // 当前选项前的图标 | -1
    cocos2d::Texture2D *_mountain_00_Texture;
    cocos2d::Sprite *_mountain_00_Sprite;
    float startIconPosX;
    float startIconPosY;

    // 文字的一些坐标及标记
    float textPosX;
    int titleFlag; // 0 New Game | 1 Continue | 2 Help | 3 Quit
    float newGamePosY;
    float continuePosY;
    float settingPosY;
    float quitPosY;

    // 帮助页面 | 0
    cocos2d::Texture2D *_quitWindow_00_Texture;
    cocos2d::Sprite *_quitWindow_00_Sprite;
    cocos2d::Texture2D *_w_keyboard_Texture;
    cocos2d::Sprite *_w_keyboard_Sprite;
    cocos2d::Texture2D *_s_keyboard_Texture;
    cocos2d::Sprite *_s_keyboard_Sprite;
    cocos2d::Texture2D *_a_keyboard_Texture;
    cocos2d::Sprite *_a_keyboard_Sprite;
    cocos2d::Texture2D *_d_keyboard_Texture;
    cocos2d::Sprite *_d_keyboard_Sprite;
    cocos2d::Texture2D *_esc_keyboard_Texture;
    cocos2d::Sprite *_esc_keyboard_Sprite;
    cocos2d::Texture2D *_j_keyboard_Texture;
    cocos2d::Sprite *_j_keyboard_Sprite;
    cocos2d::Texture2D *_k_keyboard_Texture;
    cocos2d::Sprite *_k_keyboard_Sprite;
    cocos2d::Texture2D *_l_keyboard_Texture;
    cocos2d::Sprite *_l_keyboard_Sprite;

    // 暂停界面
    bool isOpenPauseMenu;
    cocos2d::Sprite *_pauseMenuSprite;
    cocos2d::Sprite *_mountain_00_Sprite_pause;
    int pauseFlag;

    float pauseIconPosX;
    float pauseIconPosY;
    float pauseTextPosX;

    float backGameTextPosY;
    float saveGameTextPosY;
    float quitToMenuPosY;
    float quitGamePosY;

    ////////////////////////////////////////////

    int mainSceneBgm;

    // 字体路径
    std::string fontPath_CN;
    std::string fontPath_EN;

    cocos2d::EventListenerKeyboard *_keyboardListener;

    GameState currentGameState;

    int gameLevel;
    LevelBase *level;

    Player *player;

    float curtainTimer; // 幕布转场计时器
    cocos2d::Sprite *curtainSprite;
    cocos2d::Action *currentAction;
    bool isCurtaionAnimationFinish;

    // 记录是否在开始界面打开过help界面
    bool helpFlag;

public:
    static cocos2d::Scene *createScene();

    virtual ~GameScene();

    virtual bool init();

    virtual void loadPlayerAnimations();

    virtual void update(float delta);

    virtual void startScene();
    virtual void backgroundMove(float delta);
    virtual void keymaps();
    virtual void updateStartIconPos();
    virtual void helpScene();
    virtual void pauseScene();
    virtual void updatePauseMenuIconPos();

    virtual void gameStateChange();
    virtual void gameLevelScene(int gameLevel, Player *&player);

    virtual void playAnimation(std::string frameNamePrefix, int totalFrames, float delayPerUnit, bool isLoop,
                               bool isSetRestoreOriginalFrame);

    // a selector callback
    void menuCloseCallback(cocos2d::Ref *pSender);

    void setupTouchController();

    // implement the "static create()" method manually
    CREATE_FUNC(GameScene);
};

#endif // __HELLOWORLD_SCENE_H__
