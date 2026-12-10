#include <boost/test/unit_test.hpp>
#include "../../src/shared/state/State.h"
#include <array>
#include <mutex>
#include <vector>

using namespace state;

BOOST_AUTO_TEST_CASE(Test_State_Initialization)
{
    std::mutex mutex;
    State state(mutex);
    const auto& joueurs = state.getPlayers();

    BOOST_REQUIRE(joueurs[0] != nullptr);
    BOOST_REQUIRE(joueurs[1] != nullptr);
    BOOST_CHECK((joueurs[0]->getPosition() == std::array<int, 2>{0, 0}));
    BOOST_CHECK((joueurs[1]->getPosition() == std::array<int, 2>{6, 6}));

    BOOST_CHECK(state.getCurrentPlayer() == 0);
    BOOST_CHECK(state.getPhase() == INSERT_PIECE);
}

BOOST_AUTO_TEST_CASE(Test_State_VerifyMovementValidity)
{
    std::mutex mutex;
    State state(mutex);
    const std::vector<std::array<int, 2>> atteignables = {{0, 0}, {0, 1}, {2, 3}};

    BOOST_CHECK(state.verifyMovementValidity(0, 0, atteignables));   
    BOOST_CHECK(state.verifyMovementValidity(2, 3, atteignables));   

    BOOST_CHECK(!state.verifyMovementValidity(3, 2, atteignables));  
    BOOST_CHECK(!state.verifyMovementValidity(2, 1, atteignables));  
    BOOST_CHECK(!state.verifyMovementValidity(0, 0, {}));            
}

BOOST_AUTO_TEST_CASE(Test_State_ApplyInsertion_Moves_Column)
{
    std::mutex mutex;
    State state(mutex);
    auto& joueurs = state.getPlayers();

    joueurs[0]->move(2, 1); 
    joueurs[1]->move(0, 3);  

    BOOST_CHECK(state.applyInsertion(0, 1));  
    BOOST_CHECK((joueurs[0]->getPosition() == std::array<int, 2>{3, 1}));
    BOOST_CHECK((joueurs[1]->getPosition() == std::array<int, 2>{0, 3}));

    BOOST_CHECK(state.applyInsertion(6, 1));  
    BOOST_CHECK((joueurs[0]->getPosition() == std::array<int, 2>{2, 1}));
    BOOST_CHECK((joueurs[1]->getPosition() == std::array<int, 2>{0, 3}));
}

BOOST_AUTO_TEST_CASE(Test_State_ApplyInsertion_Moves_Row)
{
    std::mutex mutex;
    State state(mutex);
    auto& joueurs = state.getPlayers();

    joueurs[0]->move(3, 2); 
    joueurs[1]->move(5, 0);  

    BOOST_CHECK(state.applyInsertion(3, 0));  
    BOOST_CHECK((joueurs[0]->getPosition() == std::array<int, 2>{3, 3}));
    BOOST_CHECK((joueurs[1]->getPosition() == std::array<int, 2>{5, 0}));

    BOOST_CHECK(state.applyInsertion(3, 6));  
    BOOST_CHECK((joueurs[0]->getPosition() == std::array<int, 2>{3, 2}));
    BOOST_CHECK((joueurs[1]->getPosition() == std::array<int, 2>{5, 0}));
}

BOOST_AUTO_TEST_CASE(Test_State_ApplyInsertion_Wraps_Players)
{
    std::mutex mutex;
    State state(mutex);
    auto& joueurs = state.getPlayers();

    joueurs[0]->move(6, 1);
    joueurs[1]->move(3, 0);

    BOOST_CHECK(state.applyInsertion(0, 1));
    BOOST_CHECK((joueurs[0]->getPosition() == std::array<int, 2>{0, 1}));

    BOOST_CHECK(state.applyInsertion(3, 6));
    BOOST_CHECK((joueurs[1]->getPosition() == std::array<int, 2>{3, 6}));

    BOOST_CHECK(state.applyInsertion(6, 1));
    BOOST_CHECK((joueurs[0]->getPosition() == std::array<int, 2>{6, 1}));

    BOOST_CHECK(state.applyInsertion(3, 0));
    BOOST_CHECK((joueurs[1]->getPosition() == std::array<int, 2>{3, 0}));
}

BOOST_AUTO_TEST_CASE(Test_State_ApplyInsertion_Invalid)
{
    std::mutex mutex;
    State state(mutex);
    auto& joueurs = state.getPlayers();

    joueurs[0]->move(3, 3);
    joueurs[1]->move(0, 2);

    BOOST_CHECK(!state.applyInsertion(0, 0));
    BOOST_CHECK(!state.applyInsertion(0, 2));
    BOOST_CHECK(!state.applyInsertion(3, 3));
    BOOST_CHECK(!state.applyInsertion(-1, 3));

    BOOST_CHECK((joueurs[0]->getPosition() == std::array<int, 2>{3, 3}));
    BOOST_CHECK((joueurs[1]->getPosition() == std::array<int, 2>{0, 2}));
}
