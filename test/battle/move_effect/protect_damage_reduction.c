#include "global.h"
#include "test/battle.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_COTTON_GUARD) == EFFECT_PROTECT_DAMAGE_REDUCTION);
    ASSUME(GetMoveCategory(MOVE_SCRATCH) == DAMAGE_CATEGORY_PHYSICAL);
    ASSUME(GetMoveCategory(MOVE_SPLASH) == DAMAGE_CATEGORY_STATUS);
    ASSUME_STAT_CHANGE(MOVE_COTTON_GUARD, spDef: +1);
}

// Cotton Guard raises Sp. Def, so physical moves are used to measure the damage reduction

SINGLE_BATTLE_TEST("Protect Damage Reduction: Cotton Guard halves damage taken this turn", s16 damage)
{
    enum Move move;
    PARAMETRIZE { move = MOVE_SPLASH; }
    PARAMETRIZE { move = MOVE_COTTON_GUARD; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move); MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(0.5), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Protect Damage Reduction: Cotton Guard only lasts for the turn it was used", s16 damage)
{
    enum Move move;
    PARAMETRIZE { move = MOVE_SPLASH; }
    PARAMETRIZE { move = MOVE_COTTON_GUARD; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move); }
        TURN { MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Protect Damage Reduction: Cotton Guard raises Sp. Def")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_COTTON_GUARD); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_COTTON_GUARD, player);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
    } THEN {
        EXPECT_GT(player->statStages[STAT_SPDEF], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Protect Damage Reduction: damage is still halved if Sp. Def can't rise any further", s16 damage)
{
    enum Move move;
    PARAMETRIZE { move = MOVE_SPLASH; }
    PARAMETRIZE { move = MOVE_COTTON_GUARD; }
    GIVEN {
        ASSUME_STAT_CHANGE(MOVE_AMNESIA, spDef: +2);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_AMNESIA); }
        TURN { MOVE(player, MOVE_AMNESIA); }
        TURN { MOVE(player, move); MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, opponent);
        HP_BAR(player, captureDamage: &results[i].damage);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPDEF], MAX_STAT_STAGE);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(0.5), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Protect Damage Reduction: Cotton Guard may fail if used consecutively")
{
    PASSES_RANDOMLY(1, (B_PROTECT_FAILURE_RATE < GEN_5 ? 2 : 3), RNG_PROTECT_FAIL);
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_COTTON_GUARD); }
        TURN { MOVE(player, MOVE_COTTON_GUARD); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_COTTON_GUARD, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_COTTON_GUARD, player);
    }
}

SINGLE_BATTLE_TEST("Protect Damage Reduction: Cotton Guard shares the consecutive use counter with Protect")
{
    PASSES_RANDOMLY(1, (B_PROTECT_FAILURE_RATE < GEN_5 ? 2 : 3), RNG_PROTECT_FAIL);
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_PROTECT); }
        TURN { MOVE(player, MOVE_COTTON_GUARD); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PROTECT, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_COTTON_GUARD, player);
    }
}

SINGLE_BATTLE_TEST("Protect Damage Reduction: Cotton Guard doesn't reduce damage from moves that ignore protection", s16 damage)
{
    enum Move move;
    PARAMETRIZE { move = MOVE_SPLASH; }
    PARAMETRIZE { move = MOVE_COTTON_GUARD; }
    GIVEN {
        ASSUME(MoveIgnoresProtect(MOVE_FEINT));
        ASSUME(GetMoveCategory(MOVE_FEINT) == DAMAGE_CATEGORY_PHYSICAL);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move); MOVE(opponent, MOVE_FEINT); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FEINT, opponent);
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}
