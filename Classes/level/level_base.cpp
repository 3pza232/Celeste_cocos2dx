#include "level_base.h"

bool LevelBase::init() {
    if (!cocos2d::Layer::init()) {
        return false;
    }
    zoneSprite = nullptr;
    currentAction = nullptr;

    return true;
}

void LevelBase::onEnter() {
    cocos2d::Layer::onEnter();

    auto physicsWorld = this->getScene()->getPhysicsWorld();
    if (physicsWorld) {
        physicsWorld->setGravity(cocos2d::Vec2(0.0f, -980.0f));
    }

    createBackground();
    createPhysicsBodies();
}

void LevelBase::createStaticPhysicsBody(float x, float y, float width, float height, std::string nodeName) {
    auto visibleSize = cocos2d::Director::getInstance()->getVisibleSize();

    cocos2d::Vec2 points[4] = {cocos2d::Vec2(0, 0), cocos2d::Vec2(width, 0), cocos2d::Vec2(width, height),
                               cocos2d::Vec2(0, height)};

    auto platformBody = cocos2d::PhysicsBody::createPolygon(points, 4);
    platformBody->setDynamic(false);
    platformBody->setCategoryBitmask(0x02);
    platformBody->setCollisionBitmask(0x01 | 0x03);
    platformBody->setContactTestBitmask(0x01 | 0x03);

    auto platformNode = cocos2d::Node::create();
    platformNode->setPhysicsBody(platformBody);
    platformNode->setPosition(x, visibleSize.height - y);
    platformNode->setContentSize(cocos2d::Size(width, height));
    platformNode->setName(nodeName);
    addChild(platformNode);

    if (isShowDrawNode) {
        auto drawNode = cocos2d::DrawNode::create();
        drawNode->drawPolygon(points, 4, cocos2d::Color4F(0, 0, 0, 0), 2.0f, cocos2d::Color4F(1.0f, 0.5f, 0.5f, 1.0f));
        platformNode->addChild(drawNode);
    }
}

void LevelBase::createPhysicsBodyWithSprite(float x, float y, float width, float height,
                                            cocos2d::Node *&physicsBodyNode,
                                            cocos2d::PhysicsMaterial &physicsBodyMaterial,
                                            cocos2d::Sprite &dynamicBodySprite, std::string nodeName) {
    auto visibleSize = cocos2d::Director::getInstance()->getVisibleSize();

    cocos2d::Vec2 points[4] = {cocos2d::Vec2(0, 0), cocos2d::Vec2(width, 0), cocos2d::Vec2(width, height),
                               cocos2d::Vec2(0, height)};

    auto physicsBody = cocos2d::PhysicsBody::createPolygon(points, 4, physicsBodyMaterial);
    physicsBody->setDynamic(false);
    physicsBody->setGravityEnable(false);
    physicsBody->setMass(3000);
    physicsBody->setCategoryBitmask(0x03);
    physicsBody->setCollisionBitmask(0x01 | 0x02);
    physicsBody->setContactTestBitmask(0x01 | 0x02);

    physicsBodyNode = cocos2d::Node::create();
    physicsBodyNode->setPhysicsBody(physicsBody);
    physicsBodyNode->setPosition(x, visibleSize.height - y);
    physicsBodyNode->setContentSize(cocos2d::Size(width, height));
    physicsBodyNode->setName(nodeName);
    addChild(physicsBodyNode);

    if (isShowDrawNode) {
        auto drawNode = cocos2d::DrawNode::create();
        drawNode->drawPolygon(points, 4, cocos2d::Color4F(1.F, 0.5F, 0.5F, 0.2F), 2.0f,
                              cocos2d::Color4F(1.0f, 0.5f, 0.5f, 1.0f));
        physicsBodyNode->addChild(drawNode);
    }

    dynamicBodySprite.setAnchorPoint(cocos2d::Vec2(0, 0));
    dynamicBodySprite.setPosition(0, 0);
    physicsBodyNode->addChild(&dynamicBodySprite, 1);
}

void LevelBase::setPlayer(Player *player) {
    this->player = player;
}

// 创建一个领域，大抵是有用的，设想用在落石陷阱上面
void LevelBase::createZone(float x, float y, float width, float height, int bitmask, std::string nodeName,
                           cocos2d::Sprite *zoneSprite, std::string nodeSpriteName) {
    auto visibleSize = cocos2d::Director::getInstance()->getVisibleSize();

    cocos2d::Vec2 points[4] = {cocos2d::Vec2(0, 0), cocos2d::Vec2(width, 0), cocos2d::Vec2(width, height),
                               cocos2d::Vec2(0, height)};

    auto sensorBody = cocos2d::PhysicsBody::createPolygon(points, 4);
    sensorBody->setDynamic(false);
    sensorBody->setGravityEnable(false);
    sensorBody->setCategoryBitmask(bitmask);
    sensorBody->setCollisionBitmask(0x01);
    sensorBody->setContactTestBitmask(0x01);

    auto zoneNode = cocos2d::Node::create();
    zoneNode->setPhysicsBody(sensorBody);
    zoneNode->setPosition(x, visibleSize.height - y);
    zoneNode->setContentSize(cocos2d::Size(width, height));
    zoneNode->setName(nodeName);
    addChild(zoneNode);

    // 有 sprite 就设
    if (zoneSprite) {
        zoneSprite->setAnchorPoint(cocos2d::Vec2(0.5, 0.5));
        zoneSprite->setPosition(cocos2d::Vec2(width / 2.F, height / 2.F));
        this->zoneSprite = zoneSprite;
        zoneSprite->setName(nodeSpriteName);
        zoneNode->addChild(zoneSprite, 1);
    }

    if (isShowDrawNode) {
        auto drawNode = cocos2d::DrawNode::create();
        drawNode->drawPolygon(points, 4, cocos2d::Color4F(0.5, 0.5, 1.f, 0.2f), 2.0f,
                              cocos2d::Color4F(0.5f, 0.5f, 1.f, 1.0f));
        zoneNode->addChild(drawNode);
    }

    zoneNodes.emplace_back(zoneNode);
}

void LevelBase::playZoneAnimation(std::string frameNamePrefix, int totalFrames, float delayPerUnit, bool isLoop,
                                  bool isSetRestoreOriginalFrame) {
    if (currentAction) {
        currentAction = nullptr;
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

    auto animate = cocos2d::Animate::create(animation);
    auto repeat = cocos2d::RepeatForever::create(animate);

    if (!isLoop) {
        currentAction = zoneSprite->runAction(animate);
    } else {
        currentAction = zoneSprite->runAction(repeat);
    }
    currentAction->retain();
}


void LevelBase::setPhysicsCategoryBitmask(std::string nodeName, bool physicsEnabled) {
    for (auto node : zoneNodes) {
        if (node->getName() == nodeName) {
            auto physicsBody = node->getPhysicsBody();
            physicsBody->setEnabled(physicsEnabled);
        }
    }
}

void LevelBase::setNodeSpriteByName(std::string nodeSpriteName, std::string nodeName, cocos2d::Sprite *nodeSpite) {

    for (auto node : zoneNodes) {
        if (node->getName() == nodeName) {
            node->removeChildByName(nodeSpriteName);
            if (nodeSpite) {
                nodeSpite->setName(nodeSpriteName);
                nodeSpite->setAnchorPoint(cocos2d::Vec2(0.5, 0.5));
                nodeSpite->setPosition(node->getContentSize().width / 2.F, node->getContentSize().height / 2.F);
                node->addChild(nodeSpite, 1);
            }
        }
    }
}
