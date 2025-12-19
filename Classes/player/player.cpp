#include "../level/level_01.h"
#include "../level/level_04.h"
#include "../level/level_06.h"
#include "../level/level_end.h"
#include "audio/include/AudioEngine.h"
#include "player.h"

Player::~Player() {
    if (currentAction) {
        currentAction->release();
        currentAction = nullptr;
    }
}

void Player::init() {
    // cocos2d::Texture2D *playerTexture =
    //     cocos2d::Director::getInstance()->getTextureCache()->addImage("movement/idle/idle_0.png");
    // playerSprite = cocos2d::Sprite::createWithTexture(playerTexture, cocos2d::Rect(0, 0, 56, 68));
    playerSprite = cocos2d::Sprite::create();
    currentAction = nullptr;
    physicsBodyNode = nullptr;

    isMovingLeft = false;
    isMovingRight = false;

    isTryJumping = false;

    isTryCrouch = false;

    landingTimer = 0.F;
    isLanded = false;

    respwanTimer = 0.F;
    playerState = PlayerState::RESPWANING;
    dyingTimer = 0.F;

    footStepTimer = 0.F;

    moveSpeed = 300.0f;
    jumpVelocity = 450.0f;




    isLevel_01 = currentLevel->getName() == "level_01";
    snowBlockFalled = false;
    isLevel_04 = currentLevel->getName() == "level_04";
    jumpTableCoolingTimer = 0.F;
    isLevel_06 = currentLevel->getName() == "level_06";
    floatPlatformTimer_1 = 0.F;
    floatPlatformTimer_2 = 0.F;
    floatPlatformTimer_3 = 0.F;
    floatPlatformTimer_4 = 0.F;
    footOn_1 = false;
    footOn_2 = false;
    footOn_3 = false;
    footOn_4 = false;
    recovery_1 = false;
    recovery_2 = false;
    recovery_3 = false;
    recovery_4 = false;
    isLevel_07 = currentLevel->getName() == "level_07"; // 最后一关
    isTryTalkWithOldWoman = false;
    isTalking = false;
    isExiting = false;





    faceToRight = true;
    faceToUp = false;

    dashVelocity = 800.F;
    dashTimer = 0.F;
    canDash = true;

    climbingSpeed = 250.F;
    isTryHoldWall = false;
    isHoldingWall = false;
    climbingUp = false;
    climbingDown = false;

    shadowTimer = 0.F;
}

void Player::setSprite(cocos2d::Sprite *sprite) {
    playerSprite = sprite;
}

void Player::setCurrentLevel(LevelBase *level) {
    currentLevel = level;
}

void Player::setPosition(const cocos2d::Vec2 &position) {
    if (physicsBodyNode) {
        physicsBodyNode->setPosition(position);
    }
}

cocos2d::Vec2 Player::getPosition() const {
    if (physicsBodyNode) {
        return physicsBodyNode->getPosition();
    }
    return cocos2d::Vec2::ZERO;
}

// 正常游戏0 进入下一关1 死亡2 通关3
int Player::update(float delta) {
    if (!physicsBodyNode || !physicsBodyNode->getPhysicsBody()) {
        return -1;
    }

    auto physicsBody = physicsBodyNode->getPhysicsBody();

    if (playerState == PlayerState::RESPWANING) {
        if (respwanTimer == 0) {
            playRespwanAnimation();
            cocos2d::AudioEngine::play2d("music/revive.mp3", false);
        }
        respwanTimer += delta;
        if (respwanTimer > 0.9F) {
            playerState = PlayerState::DROP;
            physicsBody->setGravityEnable(true);
            playDropAnimation();
            respwanTimer = 0;
        }
    } else if (playerState == PlayerState::DYING) {
        if (dyingTimer == 0) {
            physicsBody->setDynamic(false); // 避免尸体漂移
            playDyingAnimation();
            cocos2d::AudioEngine::play2d("music/death.mp3", false);
        }
        dyingTimer += delta;
        if (dyingTimer > 0.96F) {
            return 2;
        } else {
            return 0;
        }
    } else if (!isTalking) {
        // 左右方向的移动
        moveLR(delta, physicsBody);
        cocos2d::Camera::getDefaultCamera()->setPosition(this->getCameraTarget()); // 摄像机跟随移动

        // 冲刺
        dash(delta, physicsBody);

        // 爬墙
        if (isTryHoldWall && isCanHoldWall()) {
            isHoldingWall = true;
        } else {
            if (isHoldingWall) {
                isHoldingWall = false;
                physicsBody->setGravityEnable(true);
                if (!isOnTheGround()) {
                    isLanded = false;
                    playerState = PlayerState::DROP;
                    if (canDash) {
                        playDropAnimation();
                    } else {
                        playDashAnimation_2();
                    }
                } else {
                    playerState = PlayerState::IDLE;
                    playIdleAnimation();
                }
            }
        }
        holdWall(delta, physicsBody);

        // 重置为闲置状态
        if (!isMovingLeft && !isMovingRight && isOnTheGround() && playerState != PlayerState::IDLE &&
            landingTimer > 0.6F && !isTryCrouch && playerState != PlayerState::DASH &&
            playerState != PlayerState::HOLDWALL) {
            playerState = PlayerState::IDLE;
            playIdleAnimation();
        }

        // 跳跃(直接在Y轴上施加向上的速度)
        if (isTryJumping && isOnTheGround() && playerState != PlayerState::DASH) {
            playerState = PlayerState::JUMPING;
            physicsBody->setVelocity(cocos2d::Vec2(physicsBody->getVelocity().x, jumpVelocity));
            playJumpAnimation();
            isLanded = false;
            cocos2d::AudioEngine::play2d("music/jump.mp3", false);
        }

        // 落地(这里的不在DASH状态检测落地，是因为若是撞墙很可能触发底部扫描线撞到墙检测为地面，本可以收缩角度，但失去了原作蹦墙连跳的趣味)
        if (isOnTheGround() && playerState != PlayerState::LANDING && !isLanded && !isTryJumping &&
            playerState != PlayerState::DASH) {
            playerState = PlayerState::LANDING;
            playLandingAnimation();
            landingTimer = 0;
            isLanded = true;
            canDash = true;
            cocos2d::AudioEngine::play2d("music/landing.mp3", false);
        }
        landingTimer += delta;

        // 到达跳跃最高点(由正转为负)
        if (playerState == PlayerState::JUMPING && physicsBody->getVelocity().y <= 0) {
            playerState = PlayerState::DROP;
            playDropAnimation();
        }

        // 下蹲
        if (isOnTheGround() && isTryCrouch && playerState != PlayerState::CROUCH) {
            playerState = PlayerState::CROUCH;
            playCrouchAnimation();
            // 下蹲减速
            moveSpeed = 150.F;
            jumpVelocity = 250.F;
        }

        ////////////////////////////////////// 触发特定关卡的陷阱或机关 //////////////////////////////////////

        if (isLevel_01) {
            if (!snowBlockFalled) {
                if (isContactedZone("fallSnowBlockZone")) {
                    auto level_01 = static_cast<Level_01 *>(currentLevel);
                    level_01->getSnowBlockBody()->setDynamic(true);
                    level_01->getSnowBlockBody()->setGravityEnable(true);
                    level_01->getSnowBlockBody()->setMass(5000);
                    snowBlockFalled = true;
                    cocos2d::AudioEngine::play2d("music/game_01_fallingblock_ice_shake_01.mp3", false);
                }
            } else {
                if (isHitedFromTop("snowBlock")) {
                    playerState = PlayerState::DYING;
                }
            }
        }
        if (isLevel_04) {
            jumpTableCoolingTimer += delta;
            if (isContactedJumpTable() && jumpTableCoolingTimer >= 0.92) {
                jumpTableCoolingTimer = 0.F;
                playerState = PlayerState::JUMPING;
                canDash = true;
                isLanded = false;
                playJumpAnimation();
                static_cast<Level_04 *>(currentLevel)->playZoneAnimation(jumpTableFrameName, 23, 0.04, false, true);
                cocos2d::AudioEngine::play2d("music/jumpTable_duang.mp3", false);
                physicsBody->setVelocity(cocos2d::Vec2(0.F, 600.F));
            }
        }
        if (isLevel_06) {
            auto level = static_cast<Level_06 *>(currentLevel);

            if (isFootOnFloatPlatform(fpString_1)) {
                footOn_1 = true;
            } else if (isFootOnFloatPlatform(fpString_2)) {
                footOn_2 = true;
            } else if (isFootOnFloatPlatform(fpString_3)) {
                footOn_3 = true;
            } else if (isFootOnFloatPlatform(fpString_4)) {
                footOn_4 = true;
            }

            if (footOn_1) {
                if (!recovery_1) {
                    floatPlatformTimer_1 += delta;
                    if (floatPlatformTimer_1 >= 3.F) {
                        recovery_1 = true;
                        floatPlatformTimer_1 = 0.F;
                        level->setPhysicsCategoryBitmask(fpString_1, false);
                        level->setNodeSpriteByName(fpString_1 + "_sprite", fpString_1, nullptr);
                    }
                } else {
                    floatPlatformTimer_1 += delta;
                    if (floatPlatformTimer_1 >= 3.F) {
                        recovery_1 = false;
                        footOn_1 = false;
                        floatPlatformTimer_1 = 0.F;
                        level->setPhysicsCategoryBitmask(fpString_1, true);
                        level->setNodeSpriteByName(fpString_1 + "_sprite", fpString_1,
                                                   cocos2d::Sprite::create("trap/floatPlatform.png"));
                    }
                }
            }
            if (footOn_2) {
                if (!recovery_2) {
                    floatPlatformTimer_2 += delta;
                    if (floatPlatformTimer_2 >= 3.F) {
                        recovery_2 = true;
                        floatPlatformTimer_2 = 0.F;
                        level->setPhysicsCategoryBitmask(fpString_2, false);
                        level->setNodeSpriteByName(fpString_2 + "_sprite", fpString_2, nullptr);
                    }
                } else {
                    floatPlatformTimer_2 += delta;
                    if (floatPlatformTimer_2 >= 3.F) {
                        recovery_2 = false;
                        footOn_2 = false;
                        floatPlatformTimer_2 = 0.F;
                        level->setPhysicsCategoryBitmask(fpString_2, true);
                        level->setNodeSpriteByName(fpString_2 + "_sprite", fpString_2,
                                                   cocos2d::Sprite::create("trap/floatPlatform.png"));
                    }
                }
            }
            if (footOn_3) {
                if (!recovery_3) {
                    floatPlatformTimer_3 += delta;
                    if (floatPlatformTimer_3 >= 3.F) {
                        recovery_3 = true;
                        floatPlatformTimer_3 = 0.F;
                        level->setPhysicsCategoryBitmask(fpString_3, false);
                        level->setNodeSpriteByName(fpString_3 + "_sprite", fpString_3, nullptr);
                    }
                } else {
                    floatPlatformTimer_3 += delta;
                    if (floatPlatformTimer_3 >= 3.F) {
                        recovery_3 = false;
                        footOn_3 = false;
                        floatPlatformTimer_3 = 0.F;
                        level->setPhysicsCategoryBitmask(fpString_3, true);
                        level->setNodeSpriteByName(fpString_3 + "_sprite", fpString_3,
                                                   cocos2d::Sprite::create("trap/floatPlatform.png"));
                    }
                }
            }
            if (footOn_4) {
                if (!recovery_4) {
                    floatPlatformTimer_4 += delta;
                    if (floatPlatformTimer_4 >= 3.F) {
                        recovery_4 = true;
                        floatPlatformTimer_4 = 0.F;
                        level->setPhysicsCategoryBitmask(fpString_4, false);
                        level->setNodeSpriteByName(fpString_4 + "_sprite", fpString_4, nullptr);
                    }
                } else {
                    floatPlatformTimer_4 += delta;
                    if (floatPlatformTimer_4 >= 3.F) {
                        recovery_4 = false;
                        footOn_4 = false;
                        floatPlatformTimer_4 = 0.F;
                        level->setPhysicsCategoryBitmask(fpString_4, true);
                        level->setNodeSpriteByName(fpString_4 + "_sprite", fpString_4,
                                                   cocos2d::Sprite::create("trap/floatPlatform.png"));
                    }
                }
            }
        }
        if (isLevel_07) {
            if (isEnd() && isTryTalkWithOldWoman) {
                isTalking = true;
                auto level = static_cast<Level_end *>(currentLevel);
                level->showEndTalk(cocos2d::Vec2(390, 508), 1);
                physicsBody->setEnabled(false);
                cocos2d::AudioEngine::stopAll();
                cocos2d::AudioEngine::play2d("music/wow_so_secret.mp3", false);
            }
        }

        ////////////////////////////////////////////////////////////////////////////

        isTryJumping = false;

        // 触发死亡
        if (isOnTheGround("die")) {
            if (!isOnTheGround("snowBlock")) {
                playerState = PlayerState::DYING;
            }
        }

        // 检测是否进入下一关
        if (isArriveNextLevel()) {
            return 1;
        }
    } else {
        if (isExiting) {
            return 3;
        }
    }

    return 0;
}


// 冲刺残影
void Player::spawnDashShadow() {
    if (!playerSprite->getParent()) {
        return;
    }

    auto shadow = cocos2d::Sprite::create("movement/shadow/shadow.png");
    if (!shadow)
        return;

    // 和玩家 sprite 同一父节点
    auto parent = playerSprite->getParent();
    parent->addChild(shadow, playerSprite->getLocalZOrder() - 1);

    // 复制玩家的显示状态
    shadow->setPosition(playerSprite->getPosition());
    shadow->setScaleX(playerSprite->getScaleX());
    shadow->setScaleY(playerSprite->getScaleY());
    shadow->setRotation(playerSprite->getRotation());
    shadow->setOpacity(120);

    // 淡出然后销毁
    auto fadeOut = cocos2d::FadeOut::create(0.25f);
    auto remove = cocos2d::RemoveSelf::create();
    shadow->runAction(cocos2d::Sequence::create(fadeOut, remove, nullptr));
}



cocos2d::Vec2 Player::getCameraTarget() const {
    if (!physicsBodyNode)
        return cocos2d::Vec2::ZERO;

    cocos2d::Vec2 playerPos = getPosition();
    float screenWidth = cocos2d::Director::getInstance()->getVisibleSize().width;
    float screenHeight = cocos2d::Director::getInstance()->getVisibleSize().height;

    float mapWidth = 1280.0f; // 默认地图宽度

    if (currentLevel) {
        if (currentLevel->getName() == "level_01") {
            mapWidth = 1788.0f;
        } else if (currentLevel->getName() == "level_02") {
            mapWidth = 1852.F;
        }
    }

    float cameraX = playerPos.x;
    float halfScreen = screenWidth / 2;

    // 地图比屏幕宽，摄像机跟随玩家
    if (mapWidth > screenWidth) {
        if (cameraX < halfScreen)
            cameraX = halfScreen;
        if (cameraX > mapWidth - halfScreen)
            cameraX = mapWidth - halfScreen;
    } else {
        // 地图比屏幕窄，居中显示
        cameraX = mapWidth / 2;
    }

    return cocos2d::Vec2(cameraX, screenHeight / 2);
}

void Player::moveLR(float delta, cocos2d::PhysicsBody *&physicsBody) {
    cocos2d::Vec2 currentVelocity = physicsBody->getVelocity();

    if (playerState == PlayerState::DASH || playerState == PlayerState::HOLDWALL) {
        return;
    }

    // 计算水平方向的目标速度
    float targetVelocityX = 0.0f;
    if (isMovingLeft && !isMovingRight) {
        faceToRight = false;
        targetVelocityX = -moveSpeed;

        if (playerSprite->getScaleX() > 0) {
            playerSprite->setScaleX(-fabs(playerSprite->getScaleX()));
        }

        if (playerState != PlayerState::MOVING_LEFT && isOnTheGround()) {
            playerState = PlayerState::MOVING_LEFT;
            playMoveAnimation();
        }
    } else if (isMovingRight && !isMovingLeft) {
        faceToRight = true;
        targetVelocityX = moveSpeed;

        if (playerSprite->getScaleX() < 0) {
            playerSprite->setScaleX(fabs(playerSprite->getScaleX()));
        }

        if (playerState != PlayerState::MOVING_RIGHT && isOnTheGround()) {
            playerState = PlayerState::MOVING_RIGHT;
            playMoveAnimation();
        }
    }


    if ((playerState == PlayerState::MOVING_LEFT || playerState == PlayerState::MOVING_RIGHT) && !isOnTheGround()) {
        playerState = PlayerState::DROP;
        isLanded = false;
        playDropAnimation();
    }


    footStepTimer += delta;
    if (footStepTimer > 0.3F && targetVelocityX != 0.F && isOnTheGround()) {
        cocos2d::AudioEngine::play2d("music/walk.mp3", false);
        footStepTimer = 0.F;
    }

    // 计算速度差并施加力
    float velocityDiffX = targetVelocityX - currentVelocity.x;
    float mass = physicsBody->getMass();

    // 使用力来改变速度（F = ma，a = Δv/Δt，F = m * Δv/Δt）
    if (fabs(velocityDiffX) > 0.1f) {
        float forceX = mass * velocityDiffX / delta * 0.5f; // 乘以0.5减小力的强度，使移动更平滑
        physicsBody->applyForce(cocos2d::Vec2(forceX, 0));
    }
}


// 主要只负责冲刺的移动(和移动一样的方法，只是换成了时间范围之内作用力)
// 冲刺撞墙后其实底部线条是检测到了ground的，然后可以直接跳跃，其实实体应该分为顶面和侧面的，这样可以避免这种情况的发生
void Player::dash(float delta, cocos2d::PhysicsBody *&physicsBody) {
    if (playerState != PlayerState::DASH) {
        return;
    }

    if (dashTimer == 0.F) {
        if (!faceToUp) {
            playDashAnimation();
        } else {
            isLanded = false;
            playDashAnimation_2();
        }

        physicsBody->setVelocity(cocos2d::Vec2(0, 0));
        physicsBody->setGravityEnable(false); // 冲刺过程中不受重力影响
    }

    // 想着是将冲刺换成使用力作用一段时间，这样避免直接赋予速度导致的穿墙
    if (dashTimer >= 0.27F) {

        physicsBody->setGravityEnable(true);

        // 冲刺时间结束后回到什么状态
        if (isOnTheGround()) {
            playerState = PlayerState::IDLE;
            playIdleAnimation();
            canDash = true;
        } else {
            playerState = PlayerState::DROP;
            playDropAnimation_2();
            isLanded = false;
        }
    }
    dashTimer += delta;



    cocos2d::Vec2 currentVelocity = physicsBody->getVelocity();
    float mass = physicsBody->getMass();


    float targetVelocityX = 0.0F;
    float targetVelocityY = dashVelocity;

    if (faceToRight) {
        targetVelocityX = dashVelocity;
    } else {
        targetVelocityX = -dashVelocity;
    }

    float velocityDiffX = 0.F;
    float velocityDiffY = 0.F;

    if (faceToUp && (isMovingLeft || isMovingRight)) {
        targetVelocityX = targetVelocityX * sqrt(2) / 2.F * 0.75;
        targetVelocityY = targetVelocityY * sqrt(2) / 2.F * 0.75;
        velocityDiffX = targetVelocityX - currentVelocity.x;
        velocityDiffY = targetVelocityY - currentVelocity.y;
    } else if (faceToUp) {
        targetVelocityY = targetVelocityY * 0.5F;
        velocityDiffY = targetVelocityY - currentVelocity.y;
    } else {
        velocityDiffX = targetVelocityX - currentVelocity.x;
    }

    if (fabs(velocityDiffX) > 0.03F || fabs(velocityDiffY) > 0.03F) {
        float forceX = mass * velocityDiffX / delta;
        float forceY = mass * velocityDiffY / delta;
        physicsBody->applyForce(cocos2d::Vec2(forceX, forceY));
    }

    shadowTimer += delta;
    if (shadowTimer >= 0.02F) {
        shadowTimer = 0.F;
        spawnDashShadow();
    }
}


void Player::holdWall(float delta, cocos2d::PhysicsBody *&physicsBody) {
    if (!isHoldingWall) {
        return;
    }

    // 在空中按住 j 的时候会发生动画切换鬼畜
    // if (!isTryHoldWall) {
    //     if (playerState == PlayerState::HOLDWALL) {
    //         physicsBody->setGravityEnable(true);
    //
    //         if (!isOnTheGround()) {
    //             playerState = PlayerState::DROP;
    //             isLanded = false;
    //             if (canDash) {
    //                 playDropAnimation();
    //             } else {
    //                 playDropAnimation_2();
    //             }
    //         } else {
    //             playerState = PlayerState::IDLE;
    //             playIdleAnimation();
    //         }
    //     }
    //     return;
    // } else if (!isCanHoldWall()) {
    //     physicsBody->setGravityEnable(true);
    //
    //     if (!isOnTheGround() && playerState != PlayerState::DROP) {
    //         playerState = PlayerState::DROP;
    //         if (canDash) {
    //             playDropAnimation();
    //         } else {
    //             playDropAnimation_2();
    //         }
    //     } else if (playerState != PlayerState::IDLE) {
    //         playerState = PlayerState::IDLE;
    //         playIdleAnimation();
    //     }
    //     return;
    // }

    if (playerState != PlayerState::HOLDWALL) {
        playerState = PlayerState::HOLDWALL;
        playHoldWallAnimation();
        physicsBody->setGravityEnable(false);
        physicsBody->setVelocity(cocos2d::Vec2(0, 0));
    }

    float currentVelocityY = physicsBody->getVelocity().y;
    float mass = physicsBody->getMass();

    // 登墙跳
    if (isTryJumping) {
        physicsBody->setGravityEnable(true);
        isLanded = false;
        playerState = PlayerState::JUMPING;
        playJumpAnimation();
        playerSprite->setScaleX(-playerSprite->getScaleX());
        // 一定要短时间摆脱那个射线检测，只能放弃物理直接用速度了
        if (faceToRight) {
            physicsBody->setVelocity(cocos2d::Vec2(-1500.F, 150.F));
        } else {
            physicsBody->setVelocity(cocos2d::Vec2(1500.F, 150.F));
        }

        cocos2d::AudioEngine::play2d("music/jump.mp3", false);

        return;
    }


    float targetVelocityY = 0;
    float velocityDiffY = 0;

    if (faceToUp && !isTryCrouch) {
        targetVelocityY = climbingSpeed;
        if (!climbingUp) {
            climbingUp = true;
            if (canDash) {
                playClimbWallUpAnimation();
            } else {
                playClimbWallUpAnimation_2();
            }
        }
    } else if (!faceToUp && isTryCrouch) {
        targetVelocityY = -climbingSpeed;
        if (!climbingDown) {
            climbingDown = true;
            if (canDash) {
                playClimbWallDownAnimation();
            } else {
                playClimbWallDownAnimation_2();
            }
        }
    } else {
        if (canDash) {
            playHoldWallAnimation();
        } else {
            playHoldWallAnimation_2();
        }
    }
    velocityDiffY = targetVelocityY - currentVelocityY;

    if (fabs(velocityDiffY) >= 0.06) {
        float forceY = mass * velocityDiffY / delta * 0.75;
        physicsBody->applyForce(cocos2d::Vec2(0, forceY));
    }
}



bool Player::isContactedZone(std::string nodeName) {
    cocos2d::Vec2 playerPos = physicsBodyNode->getPosition();
    const float playerWidth = 56.F;
    const float playerHeight = 68.F;

    float posX = playerPos.x + playerWidth / 2.F;
    float posY = playerPos.y + playerHeight / 2.F;

    cocos2d::Vec2 startPosition(posX, posY);
    cocos2d::Vec2 endPosition(posX + playerWidth / 2.F + 5.F, posY);

    bool isContactedEmptyZone = false;
    isContactedEmptyZone = isContact(startPosition, endPosition, {nodeName});

    return isContactedEmptyZone;
}

bool Player::isHitedFromTop(std::string nodeName) {
    cocos2d::Vec2 playerPos = physicsBodyNode->getPosition();
    const float playerWidth = 56.F;
    const float playerHeight = 68.F;

    float posX = playerPos.x + playerWidth / 2.F;
    float posY = playerPos.y + playerHeight / 2.F;

    cocos2d::Vec2 startPosition(posX, posY);
    cocos2d::Vec2 endPosition(posX, posY + playerHeight / 2.F + 2.F);

    bool isHited = false;
    isHited = isContact(startPosition, endPosition, {nodeName});

    return isHited;
}

bool Player::isOnTheGround(std::string nodeName) {
    cocos2d::Vec2 playerPos = physicsBodyNode->getPosition();
    const float playerWidth = 56.F;
    const float playerHeight = 68.F;

    // 三条射线(确保左右下角都能检测到，应该足够了，太极端的情况应该遇不到)
    float startX = playerPos.x + playerWidth / 2.f;
    float startY = playerPos.y + playerHeight / 2.F;

    // 检测距离
    const float detectionDistance = playerHeight / 2 + 2.0f;

    cocos2d::Vec2 startPositions[3];

    for (int i = 0; i < 3; i++) {
        startPositions[i] = cocos2d::Vec2(startX, startY);
    }

    // 终点的左右两边要往回收点距离，不然蹭到墙也算检测到了
    cocos2d::Vec2 endPositions[3];
    endPositions[0] =
        cocos2d::Vec2(startPositions[0].x - playerWidth / 2.F + 4.F, startPositions[0].y - detectionDistance);
    endPositions[1] = cocos2d::Vec2(startPositions[1].x, startPositions[1].y - detectionDistance);
    endPositions[2] =
        cocos2d::Vec2(startPositions[2].x + playerWidth / 2.F - 4.F, startPositions[2].y - detectionDistance);

    bool hitGround = false;
    for (int i = 0; i < 3; i++) {
        hitGround = isContact(startPositions[i], endPositions[i],
                              {nodeName, "snowBlock", "floatPlatform_1", "floatPlatform_2", "floatPlatform_3",
                               "floatPlatform_4", "floatPlatform_5"});
        if (hitGround) {
            break;
        }
    }

    return hitGround;
}

bool Player::isArriveNextLevel(std::string nodeName) {
    cocos2d::Vec2 playerPos = physicsBodyNode->getPosition();
    const float playerWidth = 56.F;
    const float playerHeight = 68.F;

    float posX = playerPos.x + playerWidth / 2.F;
    float posY = playerPos.y + playerHeight / 2.F;

    cocos2d::Vec2 startPositions[2];
    startPositions[0] = cocos2d::Vec2(posX, posY);
    startPositions[1] = cocos2d::Vec2(posX, posY);

    cocos2d::Vec2 endPositions[2];
    endPositions[0] = cocos2d::Vec2(posX + playerWidth / 2.F + 5.F, posY);
    endPositions[1] = cocos2d::Vec2(posX, posY + playerHeight / 2.F + 25.F);

    bool isArrivedNextLevel = false;
    for (int i = 0; i < 2; i++) {
        isArrivedNextLevel = isContact(startPositions[i], endPositions[i], {nodeName});
        if (isArrivedNextLevel) {
            break;
        }
    }

    return isArrivedNextLevel;
}


bool Player::isCanHoldWall(std::string nodeName) {
    cocos2d::Vec2 playerPos = physicsBodyNode->getPosition();
    const float playerWidth = 56.F;
    const float playerHeight = 68.F;

    float posX = playerPos.x + playerWidth / 2.F;
    float posY = playerPos.y; // 靠近脚的位置

    cocos2d::Vec2 startPositions[4];
    startPositions[0] = cocos2d::Vec2(posX, posY + playerHeight / 5.F);
    startPositions[1] = cocos2d::Vec2(posX, posY + playerHeight / 5.F);
    startPositions[2] = cocos2d::Vec2(posX, posY + playerHeight * 4.F / 5.F);
    startPositions[3] = cocos2d::Vec2(posX, posY + playerHeight * 4.F / 5.F);

    cocos2d::Vec2 endPositions[4];
    endPositions[0] = cocos2d::Vec2(posX + playerWidth / 2.F + 5.F, posY + playerHeight / 5.F);
    endPositions[1] = cocos2d::Vec2(posX - playerWidth / 2.F - 5.F, posY + playerHeight / 5.F);
    endPositions[2] = cocos2d::Vec2(posX + playerWidth / 2.F + 5.F, posY + playerHeight * 4.F / 5.F);
    endPositions[3] = cocos2d::Vec2(posX - playerWidth / 2.F - 5.F, posY + playerHeight * 4.F / 5.F);

    bool canHold = false;
    for (int i = 0; i < 4; i++) {
        canHold = isContact(startPositions[i], endPositions[i], {nodeName});
        if (canHold) {
            break;
        }
    }

    return canHold;
}

bool Player::isContactedJumpTable(std::string nodeName) {
    cocos2d::Vec2 playerPos = physicsBodyNode->getPosition();
    const float playerWidth = 56.F;
    const float playerHeight = 68.F;

    float posX = playerPos.x;
    float posY = playerPos.y + 2 * playerHeight / 3.F;
    cocos2d::Vec2 startPositions[2];
    startPositions[0] = cocos2d::Vec2(posX + playerWidth / 3.F, posY);
    startPositions[1] = cocos2d::Vec2(posX + 2 * playerWidth / 3.F, posY);

    cocos2d::Vec2 endPositions[2];
    endPositions[0] = cocos2d::Vec2(posX + playerWidth / 3.F, posY - 5.F);
    endPositions[1] = cocos2d::Vec2(posX + 2 * playerWidth / 3.F, posY - 5.F);

    bool contacted = false;
    for (int i = 0; i < 2; i++) {
        contacted = isContact(startPositions[i], endPositions[i], {nodeName});
        if (contacted) {
            break;
        }
    }

    return contacted;
}

bool Player::isFootOnFloatPlatform(std::string nodeName) {
    cocos2d::Vec2 playerPos = physicsBodyNode->getPosition();
    const float playerWidth = 56.F;

    float posX = playerPos.x;
    float posY = playerPos.y;
    cocos2d::Vec2 startPositions[2];
    startPositions[0] = cocos2d::Vec2(posX + playerWidth / 3.F, posY);
    startPositions[1] = cocos2d::Vec2(posX + 2 * playerWidth / 3.F, posY);

    cocos2d::Vec2 endPositions[2];
    endPositions[0] = cocos2d::Vec2(posX + playerWidth / 3.F, posY + 2.F);
    endPositions[1] = cocos2d::Vec2(posX + 2 * playerWidth / 3.F, posY + 2.F);

    bool footOn = false;
    for (int i = 0; i < 2; i++) {
        footOn = isContact(startPositions[i], endPositions[i], {nodeName});
        if (footOn) {
            break;
        }
    }

    return footOn;
}

bool Player::isEnd(std::string nodeName) {
    cocos2d::Vec2 playerPos = physicsBodyNode->getPosition();
    const float playerWidth = 56.F;
    const float playerHeight = 68.F;

    float posX = playerPos.x;
    float posY = playerPos.y;
    cocos2d::Vec2 startPositions[2];
    startPositions[0] = cocos2d::Vec2(posX, posY + playerHeight / 2.F);
    startPositions[1] = cocos2d::Vec2(posX + playerWidth, posY + playerHeight / 2.F);

    cocos2d::Vec2 endPositions[2];
    endPositions[0] = cocos2d::Vec2(posX - 5.F, posY + playerHeight / 2.F);
    endPositions[1] = cocos2d::Vec2(posX + playerWidth + 5.F, posY + playerHeight / 2.F);

    bool isEndTalk = false;
    for (int i = 0; i < 2; i++) {
        isEndTalk = isContact(startPositions[i], endPositions[i], {nodeName});
        if (isEndTalk) {
            break;
        }
    }

    return isEndTalk;
}

// 射线检测是否接触存在物理实体的物块
bool Player::isContact(cocos2d::Vec2 startPosition, cocos2d::Vec2 endPosition, std::vector<std::string> nodeNames) {
    bool isContacted = false;

    auto scene = cocos2d::Director::getInstance()->getRunningScene();
    if (!scene || !scene->getPhysicsWorld())
        return false;

    auto physicsWorld = scene->getPhysicsWorld();

    cocos2d::Vec2 hitPoint = endPosition;
    bool rayHit = false;

    physicsWorld->rayCast(
        [&hitPoint, nodeNames](cocos2d::PhysicsWorld &world, const cocos2d::PhysicsRayCastInfo &info,
                               void *data) -> bool {
            auto node = info.shape->getBody()->getNode();
            for (auto nodeName : nodeNames) {
                if (node && (node->getName() == nodeName)) {
                    *static_cast<bool *>(data) = true;
                    hitPoint = info.contact;
                    return false;
                }
            }
            return true;
        },
        startPosition, endPosition, &rayHit);

    // auto drawNode = cocos2d::DrawNode::create();

    if (rayHit) {
        // drawNode->drawSegment(startPosition, hitPoint, 1.0f, cocos2d::Color4F::GREEN);
        // drawNode->drawDot(hitPoint, 3.0f, cocos2d::Color4F::RED);
        // drawNode->drawSegment(hitPoint, endPosition, 1.0f, cocos2d::Color4F(0, 1, 0, 0.3f));
        isContacted = true;
        // } else {
        //     drawNode->drawSegment(startPosition, endPosition, 1.0f, cocos2d::Color4F::RED);
    }
    // drawNode->drawDot(startPosition, 2.0f, cocos2d::Color4F::BLUE);
    //
    // scene->addChild(drawNode, 100);
    // drawNode->runAction(
    //     cocos2d::Sequence::create(cocos2d::DelayTime::create(0.1f), cocos2d::RemoveSelf::create(), nullptr));

    return isContacted;
}
