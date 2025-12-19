#pragma once

#include "cocos2d.h"

enum class PlayerState {
    RESPWANING,   // 复活中
    IDLE,         // 闲置站立
    MOVING_LEFT,  // 左移
    MOVING_RIGHT, // 右移
    CROUCH,       // 下蹲
    JUMPING,      // 跳跃
    DROP,         // 坠落
    LANDING,      // 落地
    DYING,        // 死亡
    DASH,         // 冲刺
    HOLDWALL,     // 爬墙
};

// 避免循环依赖的前向声明
class LevelBase;
class Level_01;
class Level_04;
class Level_06;
class Level_end;

class Player {
private:
    // 是否显示创建的Node过程中一同创建的可视化框
    bool isShowDrawNode = false;

    PlayerState playerState;
    cocos2d::Sprite *playerSprite;
    cocos2d::Action *currentAction;
    cocos2d::Node *physicsBodyNode;

    bool isMovingLeft;
    bool isMovingRight;
    float moveSpeed;

    bool isTryJumping;
    float jumpVelocity;

    bool isTryCrouch;

    float landingTimer;
    bool isLanded;

    float respwanTimer;
    float dyingTimer;

    float footStepTimer;




    LevelBase *currentLevel;
    bool isLevel_01;
    bool snowBlockFalled;
    bool isLevel_04;
    std::string jumpTableFrameName = "JumpTable_00-";
    float jumpTableCoolingTimer;
    bool isLevel_06;
    const std::string fpString_1 = "floatPlatform_1";
    const std::string fpString_2 = "floatPlatform_2";
    const std::string fpString_3 = "floatPlatform_3";
    const std::string fpString_4 = "floatPlatform_4";
    bool footOn_1;
    bool footOn_2;
    bool footOn_3;
    bool footOn_4;
    bool recovery_1;
    bool recovery_2;
    bool recovery_3;
    bool recovery_4;
    float floatPlatformTimer_1;
    float floatPlatformTimer_2;
    float floatPlatformTimer_3;
    float floatPlatformTimer_4;
    bool isLevel_07;
    bool isTryTalkWithOldWoman;
    bool isTalking;
    bool isExiting;





    // 人物朝向
    bool faceToRight;
    bool faceToUp;

    // 冲刺
    float dashVelocity;
    float dashTimer;
    bool canDash;

    // 爬墙
    float climbingSpeed;
    bool isTryHoldWall;
    bool isHoldingWall;
    bool climbingUp;
    bool climbingDown;

    float shadowTimer;

public:
    ~Player();
    void init();

    void setSprite(cocos2d::Sprite *sprite);
    void setCurrentLevel(LevelBase *level);
    cocos2d::Vec2 getCameraTarget() const;

    // 动画播放
    void stopCurrentAnimation();
    void playAnimation(std::string frameName, int totalFrames, float delayPerUnit, bool isLoop,
                       bool isSetRestoreOriginalFrame);
    void playRespwanAnimation();
    void playDropAnimation();
    void playDropAnimation_2();
    void playLandingAnimation();
    void playIdleAnimation();
    void playMoveAnimation();
    void playJumpAnimation();
    void playJumpAnimation_2();
    void playCrouchAnimation();
    void playDyingAnimation();
    void playDashAnimation();
    void playDashAnimation_2();
    void playHoldWallAnimation();
    void playHoldWallAnimation_2();
    void playClimbWallUpAnimation();
    void playClimbWallUpAnimation_2();
    void playClimbWallDownAnimation();
    void playClimbWallDownAnimation_2();

    // 物理实体
    cocos2d::Node *getPhysicsBodyNode() const;
    void createPhysicsBody(float width, float height);
    void setPosition(const cocos2d::Vec2 &position);
    cocos2d::Vec2 getPosition() const;

    // 操控
    virtual void onKeyPressed(cocos2d::EventKeyboard::KeyCode keyCode);
    virtual void onKeyReleased(cocos2d::EventKeyboard::KeyCode keyCode);

    int update(float delta);
    void moveLR(float delta, cocos2d::PhysicsBody *&physicsBody);
    void dash(float delta, cocos2d::PhysicsBody *&physicsBody);

    void spawnDashShadow();


    void holdWall(float delta, cocos2d::PhysicsBody *&PhysicsBody);
    bool isContact(cocos2d::Vec2 startPosition, cocos2d::Vec2 endPosition, std::vector<std::string> nodeNames);
    bool isOnTheGround(std::string nodeName = "ground");
    bool isContactedZone(std::string nodeName = "zone");
    bool isHitedFromTop(std::string nodeName);
    bool isArriveNextLevel(std::string nodeName = "nextLevel");
    bool isCanHoldWall(std::string nodeName = "ground");
    bool isContactedJumpTable(std::string nodeName = "jumpTableZone");
    bool isFootOnFloatPlatform(std::string nodeName = "floatPlatform");
    bool isEnd(std::string nodeName = "endConversation");
};
