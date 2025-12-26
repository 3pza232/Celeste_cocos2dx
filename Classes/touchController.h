#pragma once

#include "cocos2d.h"

class touchController : public cocos2d::Node {
public:
    static touchController *create();
    virtual bool init() override;

    void setKeyPressedCallback(const std::function<void(cocos2d::EventKeyboard::KeyCode)> &callback);
    void setKeyReleasedCallback(const std::function<void(cocos2d::EventKeyboard::KeyCode)> &callback);

private:
    void createButtons();
    void createButton(const std::string &text, const cocos2d::Vec2 &pos, const cocos2d::Size &size,
                      cocos2d::EventKeyboard::KeyCode keyCode, const cocos2d::Color3B &color);

    std::function<void(cocos2d::EventKeyboard::KeyCode)> _onKeyPressed;
    std::function<void(cocos2d::EventKeyboard::KeyCode)> _onKeyReleased;
};
