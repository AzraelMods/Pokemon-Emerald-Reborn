#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_WATER_SPORT) == EFFECT_WATER_SPORT);
    ASSUME(GetMoveEffect(MOVE_DAMP_SPORES) == EFFECT_WATER_SPORT);
    ASSUME(B_SPORT_TURNS >= GEN_6);
}

TO_DO_BATTLE_TEST("TODO: Write Water Sport (Move Effect) test titles")

SINGLE_BATTLE_TEST("Water Sport and Damp Spores multiply the damage of the opposing Fire Type moves by 0.66")
{
    enum Move move;
    s16 playerDmg[2];
    s16 opponentDmg[2];
    PARAMETRIZE { move = MOVE_WATER_SPORT; }
    PARAMETRIZE { move = MOVE_DAMP_SPORES; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_FIRE_PLEDGE); MOVE(opponent, MOVE_FIRE_PLEDGE); }
        TURN { MOVE(player, move); }
        TURN { MOVE(player, MOVE_FIRE_PLEDGE); MOVE(opponent, MOVE_FIRE_PLEDGE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FIRE_PLEDGE, player);
        HP_BAR(opponent, captureDamage: &opponentDmg[0]);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FIRE_PLEDGE, opponent);
        HP_BAR(player, captureDamage: &playerDmg[0]);

        ANIMATION(ANIM_TYPE_MOVE, move, player);
        MESSAGE("Fire's power was weakened!");

        ANIMATION(ANIM_TYPE_MOVE, MOVE_FIRE_PLEDGE, player);
        HP_BAR(opponent, captureDamage: &opponentDmg[1]);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FIRE_PLEDGE, opponent);
        HP_BAR(player, captureDamage: &playerDmg[1]);
    } THEN {
        // The user's own Fire moves are not affected
        EXPECT_EQ(opponentDmg[0], opponentDmg[1]);
        EXPECT_MUL_EQ(playerDmg[0], Q_4_12(0.66), playerDmg[1]);
    }
}

SINGLE_BATTLE_TEST("Water Sport and Damp Spores last for 5 turns and the end message mentions the move used")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_WATER_SPORT; }
    PARAMETRIZE { move = MOVE_DAMP_SPORES; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move); }
        TURN { MOVE(player, MOVE_SPLASH); }
        TURN { MOVE(player, MOVE_SPLASH); }
        TURN { MOVE(player, MOVE_SPLASH); }
        TURN { MOVE(player, MOVE_SPLASH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        if (move == MOVE_WATER_SPORT)
            MESSAGE("Your team's Water Sport wore off!");
        else
            MESSAGE("Your team's Damp Spores wore off!");
    }
}

SINGLE_BATTLE_TEST("Water Sport and Damp Spores fail if the user's side already has the effect")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_WATER_SPORT; }
    PARAMETRIZE { move = MOVE_DAMP_SPORES; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move); }
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        MESSAGE("But it failed!");
    }
}

SINGLE_BATTLE_TEST("Water Sport and Damp Spores can be set by both sides and each only weakens the other side's Fire moves")
{
    s16 playerDmg[2];
    s16 opponentDmg[2];
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_FIRE_PLEDGE); MOVE(opponent, MOVE_FIRE_PLEDGE); }
        TURN { MOVE(player, MOVE_WATER_SPORT); MOVE(opponent, MOVE_DAMP_SPORES); }
        TURN { MOVE(player, MOVE_FIRE_PLEDGE); MOVE(opponent, MOVE_FIRE_PLEDGE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FIRE_PLEDGE, player);
        HP_BAR(opponent, captureDamage: &opponentDmg[0]);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FIRE_PLEDGE, opponent);
        HP_BAR(player, captureDamage: &playerDmg[0]);

        ANIMATION(ANIM_TYPE_MOVE, MOVE_WATER_SPORT, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DAMP_SPORES, opponent);

        ANIMATION(ANIM_TYPE_MOVE, MOVE_FIRE_PLEDGE, player);
        HP_BAR(opponent, captureDamage: &opponentDmg[1]);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FIRE_PLEDGE, opponent);
        HP_BAR(player, captureDamage: &playerDmg[1]);
    } THEN {
        EXPECT_MUL_EQ(opponentDmg[0], Q_4_12(0.66), opponentDmg[1]);
        EXPECT_MUL_EQ(playerDmg[0], Q_4_12(0.66), playerDmg[1]);
    }
}
