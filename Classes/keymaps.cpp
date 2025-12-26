#include "gameScene.h"
#include <fstream>

void GameScene::keymaps() {
    _keyboardListener->onKeyPressed = [this](cocos2d::EventKeyboard::KeyCode keyCode, cocos2d::Event *event) {
        switch (currentGameState) {
            case GameState::STARTMENU: {
                switch (keyCode) {
                    case cocos2d::EventKeyboard::KeyCode::KEY_W:
                        titleFlag = (titleFlag <= 0) ? 3 : (titleFlag - 1) % 4;
                        updateStartIconPos();
                        break;
                    case cocos2d::EventKeyboard::KeyCode::KEY_S:
                        titleFlag = (titleFlag + 1) % 4;
                        updateStartIconPos();
                        break;
                    case cocos2d::EventKeyboard::KeyCode::KEY_ENTER:
                        currentGameState = static_cast<GameState>(titleFlag);
                        gameStateChange();
                        break;
                    default:
                        break;
                }
            } break;
            case GameState::CONTINUE:
            case GameState::NEWGAME: {
                switch (keyCode) {
                    case cocos2d::EventKeyboard::KeyCode::KEY_ESCAPE: {
                        pauseScene();
                        break;
                    }
                    case cocos2d::EventKeyboard::KeyCode::KEY_F1: {
                        if (!isOpenPauseMenu) {
                            if (_touchController) {
                                _touchController->retain();
                            }

                            this->removeAllChildren();

                            if (_touchController) {
                                this->addChild(_touchController, 999);
                                _touchController->release();
                            }

                            gameLevel = (gameLevel + 1) % 8;
                            gameLevelScene(gameLevel, player);
                        }
                        break;
                    }
                    case cocos2d::EventKeyboard::KeyCode::KEY_W: {
                        if (isOpenPauseMenu) {
                            pauseFlag = (pauseFlag <= 0) ? 3 : (pauseFlag - 1) % 4;
                            updatePauseMenuIconPos();
                        }
                        break;
                    }
                    case cocos2d::EventKeyboard::KeyCode::KEY_S: {
                        if (isOpenPauseMenu) {
                            pauseFlag = (pauseFlag + 1) % 4;
                            updatePauseMenuIconPos();
                        }
                        break;
                    }
                    case cocos2d::EventKeyboard::KeyCode::KEY_ENTER: {
                        if (isOpenPauseMenu) {
                            switch (pauseFlag) {
                                case 0:
                                    pauseScene();
                                    break;
                                case 1: {
                                    pauseScene();
                                    pauseFlag = 0;
                                    pauseIconPosY = backGameTextPosY;

                                    // 存在 C:\Users\86136\AppData\Local
                                    // std::string writablePath =
                                    // cocos2d::FileUtils::getInstance()->getWritablePath();
                                    // std::string savePath = writablePath + "gameLevel.txt";
                                    std::string savePath = "gameLevel.txt";
                                    std::fstream file_in(savePath, std::ios::out);
                                    if (file_in.is_open()) {
                                        file_in << gameLevel;
                                        file_in.close();
                                    }
                                    cocos2d::AudioEngine::play2d("music/savesucceed.mp3", false);
                                    break;
                                }
                                case 2:
                                    pauseScene();
                                    currentGameState = GameState::STARTMENU;
                                    gameStateChange();
                                    pauseFlag = 0;
                                    pauseIconPosY = backGameTextPosY;
                                    break;
                                case 3:
                                    cocos2d::Director::getInstance()->end();
                                    return;
                                default:
                                    break;
                            }
                        }
                        break;
                    }
                    default:
                        break;
                }
                if (!isOpenPauseMenu && player) {
                    player->onKeyPressed(keyCode);
                }
            } break;
            case GameState::HELP: {
                switch (keyCode) {
                    case cocos2d::EventKeyboard::KeyCode::KEY_ESCAPE:
                        currentGameState = static_cast<GameState>(-1);
                        gameStateChange();
                        break;
                    default:
                        break;
                }
            } break;
            case GameState::QUIT:
                break;
        }

        this->scheduleUpdate();
    };

    _keyboardListener->onKeyReleased = [this](cocos2d::EventKeyboard::KeyCode keyCode, cocos2d::Event *event) {
        if ((currentGameState == GameState::CONTINUE || currentGameState == GameState::NEWGAME) && !isOpenPauseMenu &&
            player) {
            player->onKeyReleased(keyCode);
        }
    };
}
