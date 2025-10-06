#pragma once
#include "Entity.h"

class Player :
    public Entity
{
    friend class GameState;
    friend class BattleState;
private:
    //variables
    bool attacking;
    MoveState previousState;

    //init functions
    void initVariables();
    void initComponents();
protected:
public:
    Player(float x, float y, sf::Texture& texture_sheet);
    virtual ~Player();

    void setupMovement(MoveState movement);

    //functions
    void updateAttack();
    void updateAnimation(const float& dt);
    void update(const float& dt);
};

