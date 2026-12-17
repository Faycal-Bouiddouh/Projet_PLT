//
// Created by tompi on 08/10/2026.
//
#include "Player.h"
#include "Board.h"
#include "State.h"

#include <iostream>
#include <ostream>

using namespace std;
using namespace state;


Player::Player(int i, int j){
    position[0]=i;
    position[1]=j;
    starting_position[0]=i;
    starting_position[1]=j;
    }


std::unique_ptr<Player> Player::clone() {
    return std::make_unique<Player>(*this);
}


void Player::move(int i, int j) {
    position[0]=i;
    position[1]=j;
}

const std::array<int, 2> &Player::getStarting_position() const {
    return starting_position;
}


std::array<int, 2> Player::getPosition () {
    return position;
}

Treasure Player::getCurrentTreasure() const {
    if (treasure_index >= static_cast<int>(treasure_list.size())) {
        return NONE;
    }

    return treasure_list[treasure_index];
}

int Player::getTreasureIndex () {
    return treasure_index;
}

std::vector<Treasure> Player::getTreasureList() {
    return treasure_list;
}

void Player::setTreasureList(const std::vector<Treasure> & treasures)
{
    treasure_list = treasures;
    treasure_index = 0;
}

void Player::advanceTreasure() {
    if (treasure_index < static_cast<int>(treasure_list.size())) {
        ++treasure_index;
    }
}