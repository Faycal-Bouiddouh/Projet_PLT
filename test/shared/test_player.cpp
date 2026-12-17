#include <boost/test/unit_test.hpp>
#include "../../src/shared/state/Player.h"
#include <array>
#include <memory>
#include <vector>

using namespace state;

BOOST_AUTO_TEST_CASE(Test_Player_Initialization)
{
    Player player(2, 5);

    BOOST_CHECK((player.getPosition() == std::array<int, 2>{2, 5}));
    BOOST_CHECK((player.getStarting_position() == std::array<int, 2>{2, 5}));
    BOOST_CHECK(player.getTreasureIndex() == 0);
    BOOST_CHECK(player.getTreasureList().empty());
    BOOST_CHECK(player.getCurrentTreasure() == Treasure::NONE);

    Player defaultPlayer;
    BOOST_CHECK((defaultPlayer.getPosition() == std::array<int, 2>{0, 0}));
}

BOOST_AUTO_TEST_CASE(Test_Player_Move)
{
    Player player(2, 5);

    player.move(4, 1);
    BOOST_CHECK((player.getPosition() == std::array<int, 2>{4, 1}));
    BOOST_CHECK((player.getStarting_position() == std::array<int, 2>{2, 5}));

    player.move(2, 5);
    BOOST_CHECK(player.getPosition() == player.getStarting_position());
}

BOOST_AUTO_TEST_CASE(Test_Player_AdvanceTreasure)
{
    Player player;
    player.setTreasureList({Treasure::DRAGON, Treasure::GHOST});
    BOOST_CHECK(player.getCurrentTreasure() == Treasure::DRAGON);

    player.advanceTreasure();
    BOOST_CHECK(player.getTreasureIndex() == 1);
    BOOST_CHECK(player.getCurrentTreasure() == Treasure::GHOST);

    player.advanceTreasure();
    BOOST_CHECK(player.getTreasureIndex() == 2);
    BOOST_CHECK(player.getCurrentTreasure() == Treasure::NONE);

    player.advanceTreasure();
    BOOST_CHECK(player.getTreasureIndex() == 2);

    player.setTreasureList({Treasure::BAT});
    BOOST_CHECK(player.getTreasureIndex() == 0);
    BOOST_CHECK(player.getCurrentTreasure() == Treasure::BAT);
}

BOOST_AUTO_TEST_CASE(Test_Player_Clone)
{
    Player player(2, 5);
    player.setTreasureList({Treasure::DRAGON, Treasure::GHOST});
    player.advanceTreasure();
    player.move(4, 1);

    const std::unique_ptr<Player> copy = player.clone();

    BOOST_REQUIRE(copy != nullptr);
    BOOST_CHECK((copy->getPosition() == std::array<int, 2>{4, 1}));
    BOOST_CHECK((copy->getStarting_position() == std::array<int, 2>{2, 5}));
    BOOST_CHECK(copy->getTreasureIndex() == 1);
    BOOST_CHECK(copy->getTreasureList() == player.getTreasureList());

    copy->move(0, 0);
    copy->advanceTreasure();

    BOOST_CHECK((player.getPosition() == std::array<int, 2>{4, 1}));
    BOOST_CHECK(player.getTreasureIndex() == 1);
}
