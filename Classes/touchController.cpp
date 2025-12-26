#include "touchController.h"

USING_NS_CC;

touchController *touchController::create() {
    touchController *controller = new (std::nothrow) touchController();
    if (controller && controller->init()) {
        controller->autorelease();
        return controller;
    }
    CC_SAFE_DELETE(controller);
    return nullptr;
}

bool touchController::init() {
    if (!Node::init()) {
        return false;
    }

    createButtons();
    return true;
}

void touchController::createButtons() {
    auto visibleSize = Director::getInstance()->getVisibleSize();
    auto origin = Director::getInstance()->getVisibleOrigin();

    float screenHeight = visibleSize.height;
    float screenWidth = visibleSize.width;

    float btnSize = screenHeight * 0.12f;
    float btnSpacing = btnSize * 0.2f;
    float margin = screenWidth * 0.05f;

    // 移动按钮 - 左下角
    float leftAreaX = origin.x + margin * 0.75f + btnSize * 0.75f;
    float leftAreaY = origin.y + margin * 0.5f + btnSize * 0.5f;

    // WASD
    createButton("W", Vec2(leftAreaX, leftAreaY + btnSize + btnSpacing), Size(btnSize, btnSize),
                 EventKeyboard::KeyCode::KEY_W, Color3B(100, 200, 100));

    createButton("A", Vec2(leftAreaX - btnSize - btnSpacing, leftAreaY), Size(btnSize, btnSize),
                 EventKeyboard::KeyCode::KEY_A, Color3B(100, 200, 100));

    createButton("S", Vec2(leftAreaX, leftAreaY), Size(btnSize, btnSize), EventKeyboard::KeyCode::KEY_S,
                 Color3B(100, 200, 100));

    createButton("D", Vec2(leftAreaX + btnSize + btnSpacing, leftAreaY), Size(btnSize, btnSize),
                 EventKeyboard::KeyCode::KEY_D, Color3B(100, 200, 100));

    // 动作按钮 - 右下角
    float rightAreaX = origin.x + screenWidth - margin * 0.75f - btnSize * 0.75f;
    float rightAreaY = origin.y + margin * 0.4f + btnSize * 0.25f;
    float actionSpacing = btnSize * 1.2f;

    createButton(u8"E", Vec2(rightAreaX, rightAreaY + actionSpacing * 2), Size(btnSize, btnSize),
                 EventKeyboard::KeyCode::KEY_J, Color3B(200, 100, 100));

    createButton(u8"跳", Vec2(rightAreaX, rightAreaY + actionSpacing), Size(btnSize, btnSize),
                 EventKeyboard::KeyCode::KEY_K, Color3B(200, 100, 100));

    createButton(u8"冲", Vec2(rightAreaX, rightAreaY), Size(btnSize, btnSize), EventKeyboard::KeyCode::KEY_L,
                 Color3B(200, 100, 100));

    // 功能按钮 - 上方
    float topAreaY = origin.y + screenHeight - margin - btnSize;

    // ESC - 左上角
    createButton("ESC", Vec2(origin.x + margin * 0.25F + btnSize * 0.25F, topAreaY),
                 Size(btnSize * 1.5f, btnSize * 0.8f), EventKeyboard::KeyCode::KEY_ESCAPE, Color3B(100, 100, 200));

    // F1 - 右上角
    createButton("F1", Vec2(origin.x + screenWidth - margin - btnSize, topAreaY), Size(btnSize * 1.5f, btnSize * 0.8f),
                 EventKeyboard::KeyCode::KEY_F1, Color3B(100, 100, 200));

    // ENTER - 底部中间
    createButton("ENTER", Vec2(origin.x + screenWidth / 2, origin.y + margin * 0.25F + btnSize * 0.25F),
                 Size(btnSize * 1.8f, btnSize * 0.8f), EventKeyboard::KeyCode::KEY_ENTER, Color3B(200, 200, 100));
}

void touchController::createButton(const std::string &text, const Vec2 &pos, const Size &size,
                                   EventKeyboard::KeyCode keyCode, const Color3B &color) {
    // 创建按钮背景
    auto drawNode = DrawNode::create();
    drawNode->setContentSize(size);
    drawNode->setPosition(pos);

    // 绘制圆角矩形
    float radius = 10.0f;
    Rect rect(0, 0, size.width, size.height);
    drawNode->drawSolidRect(Vec2(rect.origin.x, rect.origin.y),
                            Vec2(rect.origin.x + rect.size.width, rect.origin.y + rect.size.height),
                            Color4F(color.r / 255.0f, color.g / 255.0f, color.b / 255.0f, 0.6f));

    // 添加边框
    drawNode->drawRect(Vec2(rect.origin.x, rect.origin.y),
                       Vec2(rect.origin.x + rect.size.width, rect.origin.y + rect.size.height),
                       Color4F(1.0f, 1.0f, 1.0f, 0.5f));

    // 添加文字
    auto label = Label::createWithTTF(text, "fonts/font.ttf", size.height * 0.4f);
    if (!label) {
        label = Label::createWithSystemFont(text, "Arial", size.height * 0.4f);
    }
    label->setColor(Color3B::WHITE);
    label->setPosition(Vec2(size.width / 2, size.height / 2));
    drawNode->addChild(label);

    // 设置触摸事件
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);

    listener->onTouchBegan = [this, drawNode, keyCode](Touch *touch, Event *event) -> bool {
        Vec2 touchLocation = touch->getLocation();
        if (drawNode->getBoundingBox().containsPoint(touchLocation)) {
            drawNode->setScale(0.9f);
            drawNode->setColor(Color3B(150, 150, 150));

            // 触发按键按下
            if (_onKeyPressed) {
                _onKeyPressed(keyCode);
            }
            return true;
        }
        return false;
    };

    listener->onTouchEnded = [this, drawNode, keyCode](Touch *touch, Event *event) {
        // 恢复按钮状态
        drawNode->setScale(1.0f);
        drawNode->setColor(Color3B::WHITE);

        // 触发按键释放
        if (_onKeyReleased) {
            _onKeyReleased(keyCode);
        }
    };

    listener->onTouchCancelled = [this, drawNode, keyCode](Touch *touch, Event *event) {
        drawNode->setScale(1.0f);
        drawNode->setColor(Color3B::WHITE);

        if (_onKeyReleased) {
            _onKeyReleased(keyCode);
        }
    };

    Director::getInstance()->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, drawNode);

    this->addChild(drawNode);
}

void touchController::setKeyPressedCallback(const std::function<void(cocos2d::EventKeyboard::KeyCode)> &callback) {
    _onKeyPressed = callback;
}

void touchController::setKeyReleasedCallback(const std::function<void(cocos2d::EventKeyboard::KeyCode)> &callback) {
    _onKeyReleased = callback;
}
