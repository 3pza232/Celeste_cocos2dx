#include "player.h"

// 创建玩家物理实体
void Player::createPhysicsBody(float width, float height) {
    if (!playerSprite)
        return;

    cocos2d::PhysicsMaterial material;
    material.density = 1.F;
    material.restitution = 0.1F;
    material.friction = 0.F; // 若是有力就可抓住墙 TODO 有摩擦力反而会使跳跃状态改变

    cocos2d::Vec2 points[4] = {cocos2d::Vec2(0, 0), cocos2d::Vec2(width, 0), cocos2d::Vec2(width, height),
                               cocos2d::Vec2(0, height)};

    auto physicsBody = cocos2d::PhysicsBody::createPolygon(points, 4, material);
    physicsBody->setDynamic(true);
    physicsBody->setMass(40.F);
    physicsBody->setGravityEnable(false);
    physicsBody->setRotationEnable(false);         // 是否旋转
    physicsBody->setCategoryBitmask(0x01);         // 碰撞类别
    physicsBody->setCollisionBitmask(0x02 | 0x03); // 碰撞掩码(会与碰撞类别为括号内的物体发生碰撞)
    physicsBody->setContactTestBitmask(0x02);      // 监听碰撞

    // 创建物理节点
    physicsBodyNode = cocos2d::Node::create();
    physicsBodyNode->setPhysicsBody(physicsBody);

    playerSprite->setAnchorPoint(cocos2d::Vec2(0.5, 0.5));
    playerSprite->setPosition(width / 2, height / 2);
    physicsBodyNode->addChild(playerSprite);

    // 调试绘制框
    if (isShowDrawNode) {
        auto drawNode = cocos2d::DrawNode::create();
        drawNode->drawPolygon(points, 4, cocos2d::Color4F(0, 1, 0, 0.3f), 2.0f, cocos2d::Color4F(0, 1, 0, 1.0f));
        physicsBodyNode->addChild(drawNode);
    }
}

cocos2d::Node *Player::getPhysicsBodyNode() const {
    return physicsBodyNode;
}
