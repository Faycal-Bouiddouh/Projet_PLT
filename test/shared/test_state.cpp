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

    BOOST_CHECK(state.verifyMovementValidity(0, 0, atteignables));   // Première case
    BOOST_CHECK(state.verifyMovementValidity(2, 3, atteignables));   // Dernière case

    BOOST_CHECK(!state.verifyMovementValidity(3, 2, atteignables));  // Ligne et colonne inversées
    BOOST_CHECK(!state.verifyMovementValidity(2, 1, atteignables));  // Ligne et colonne de deux cases différentes
    BOOST_CHECK(!state.verifyMovementValidity(0, 0, {}));            // Aucune case atteignable
}

BOOST_AUTO_TEST_CASE(Test_State_ApplyInsertion_Moves_Column)
{
    std::mutex mutex;
    State state(mutex);
    auto& joueurs = state.getPlayers();

    joueurs[0]->move(2, 1);  // Sur la colonne 1
    joueurs[1]->move(0, 3);  // Sur une autre colonne

    BOOST_CHECK(state.applyInsertion(0, 1));  // Par le haut : la colonne descend
    BOOST_CHECK((joueurs[0]->getPosition() == std::array<int, 2>{3, 1}));
    BOOST_CHECK((joueurs[1]->getPosition() == std::array<int, 2>{0, 3}));

    BOOST_CHECK(state.applyInsertion(6, 1));  // Par le bas : la colonne remonte
    BOOST_CHECK((joueurs[0]->getPosition() == std::array<int, 2>{2, 1}));
    BOOST_CHECK((joueurs[1]->getPosition() == std::array<int, 2>{0, 3}));
}
