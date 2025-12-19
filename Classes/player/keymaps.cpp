#include "audio/include/AudioEngine.h"
#include "player.h"

void Player::onKeyPressed(cocos2d::EventKeyboard::KeyCode keyCode) {
    switch (keyCode) {
        case cocos2d::EventKeyboard::KeyCode::KEY_A:
            isMovingLeft = true;
            break;
        case cocos2d::EventKeyboard::KeyCode::KEY_D:
            isMovingRight = true;
            break;
        case cocos2d::EventKeyboard::KeyCode::KEY_W:
            faceToUp = true;
            break;
        case cocos2d::EventKeyboard::KeyCode::KEY_S:
            isTryCrouch = true;
            break;
        case cocos2d::EventKeyboard::KeyCode::KEY_J:
            isTryHoldWall = true;
            isTryTalkWithOldWoman = true;
            break;
        case cocos2d::EventKeyboard::KeyCode::KEY_K:
            isTryJumping = true;
            break;
        case cocos2d::EventKeyboard::KeyCode::KEY_L:
            if (canDash && playerState != PlayerState::CROUCH) {
                cocos2d::AudioEngine::play2d("music/dash.mp3", false);
                playerState = PlayerState::DASH;
                canDash = false;
                dashTimer = 0;
            }
            break;
        case cocos2d::EventKeyboard::KeyCode::KEY_ENTER:
            isExiting = true;
            break;
        default:
            break;
    }
}

void Player::onKeyReleased(cocos2d::EventKeyboard::KeyCode keyCode) {
    switch (keyCode) {
        case cocos2d::EventKeyboard::KeyCode::KEY_A:
            isMovingLeft = false;
            break;
        case cocos2d::EventKeyboard::KeyCode::KEY_D:
            isMovingRight = false;
            break;
        case cocos2d::EventKeyboard::KeyCode::KEY_W:
            faceToUp = false;
            climbingUp = false;
            break;
        case cocos2d::EventKeyboard::KeyCode::KEY_S:
            isTryCrouch = false;
            climbingDown = false;
            moveSpeed = 300.0f;
            jumpVelocity = 450.0f;
            break;
        case cocos2d::EventKeyboard::KeyCode::KEY_J:
            isTryHoldWall = false;
            isTryTalkWithOldWoman = false;
            break;
        default:
            break;
    }
}
