#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Jungle Healing restores 10% of the user's max HP and raises its Attack")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { HP(50); MaxHP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_JUNGLE_HEALING); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_JUNGLE_HEALING, player);
        HP_BAR(player);
    } THEN {
        EXPECT_EQ(player->hp, 60);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
    }
}

DOUBLE_BATTLE_TEST("Jungle Healing raises only the user's Attack")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { HP(50); MaxHP(100); }
        PLAYER(SPECIES_WYNAUT) { HP(50); MaxHP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_JUNGLE_HEALING); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_JUNGLE_HEALING, playerLeft);
    } THEN {
        EXPECT_EQ(playerLeft->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(playerRight->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}
