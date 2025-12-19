#include "player.h"

// 停止当前动画
void Player::stopCurrentAnimation() {
    if (playerSprite && currentAction) {
        playerSprite->stopAction(currentAction);
        currentAction = nullptr;
    }
}

// 播放动画
void Player::playAnimation(std::string frameNamePrefix, int totalFrames, float delayPerUnit, bool isLoop,
                           bool isSetRestoreOriginalFrame) {
    if (!playerSprite) {
        return;
    }

    stopCurrentAnimation();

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
        currentAction = playerSprite->runAction(animate);
    } else {
        currentAction = playerSprite->runAction(repeat);
    }
    currentAction->retain(); // 保持引用，防止被自动释放
}

// 重生动画
void Player::playRespwanAnimation() {
    playAnimation("Respawn_00-", 18, 0.05F, false, false);
}

// 播放下落动画
void Player::playDropAnimation() {
    playAnimation("drop_00-", 10, 0.15F, false, false);
}
void Player::playDropAnimation_2() {
    playAnimation("Bdrop_00-", 10, 0.15F, false, false);
}

// 播放落地动画
void Player::playLandingAnimation() {
    playAnimation("landing_00-", 6, 0.1F, false, false);
}

// 播放闲置动画
void Player::playIdleAnimation() {
    playAnimation("Idle_00-", 7, 0.1F, true, false);

    // 随机选择一种闲置动画(第二个动画要是重复的话就是一直哈气，有点奇怪了)
    // std::random_device rd;
    // std::mt19937 gen(rd());
    // std::uniform_int_distribution<> whichOne(0, 1);
    // int whichAnimation = whichOne(gen);
    // if (whichAnimation == 0) {
    //     playAnimation("Idle_00-", 7, 0.1F, true, false);
    // } else {
    //     playAnimation("Idle_01-", 10, 0.2F, true, false);
    // }
}

// 移动动画
void Player::playMoveAnimation() {
    playAnimation("Move_00-", 20, 0.04, true, false);
}

// 跳跃动画
void Player::playJumpAnimation() {
    playAnimation("jumpup_00-", 4, 0.2, false, false);
}
void Player::playJumpAnimation_2() {
    playAnimation("Bjumpup_00-", 4, 0.2, false, false);
}

// 蹲下动画
void Player::playCrouchAnimation() {
    playAnimation("crouch_00-", 7, 0.15, true, false);
}

// 死亡动画
void Player::playDyingAnimation() {
    playAnimation("death_00-", 24, 0.04, false, false);
}

// 冲刺动画
void Player::playDashAnimation() {
    playAnimation("dashmoveup_00-", 9, 0.03, false, false);
}
void Player::playDashAnimation_2() {
    playAnimation("dashup_00-", 9, 0.03, false, false);
}

// 扒在墙上动画
void Player::playHoldWallAnimation() {
    playAnimation("holdwall_00-", 7, 0.06, true, false);
}
void Player::playHoldWallAnimation_2() {
    playAnimation("Bholdwall_00-", 7, 0.06, true, false);
}
// 爬墙动画
void Player::playClimbWallUpAnimation() {
    playAnimation("holdwallup_00-", 21, 0.06, true, false);
}
void Player::playClimbWallUpAnimation_2() {
    playAnimation("Bholdwallup_00-", 21, 0.06, true, false);
}
void Player::playClimbWallDownAnimation() {
    playAnimation("holdwalldown_00-", 5, 0.06, true, false);
}
void Player::playClimbWallDownAnimation_2() {
    playAnimation("Bholdwalldown_00-", 5, 0.06, true, false);
}
