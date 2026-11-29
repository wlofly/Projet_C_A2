#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "game.h"

#define RANDOM_MIN 85
#define RANDOM_RANGE 16
#define EFFECT_TURNS 3
#define HEAL_THRESHOLD 30
#define POISON_PCT 10
#define NUM_EFFECTS 4

typedef void (*EffectFn)(Game *g, Monster *caster, Monster *target, const Ability *a);

int fight_remove_hp(Monster *m, int n)
{
    if (n > m->hp)
        n = m->hp;
    m->hp = m->hp - n;
    return n;
}

static void add_damage_stat(Game *g, const Monster *dealer, int amount)
{
    if (dealer == &g->player)
        g->player_damage += amount;
    else
        g->opponent_damage += amount;
}

int fight_check_end(Game *g)
{
    char msg[MSG_SIZE];

    if (g->opponent.hp <= 0)
    {
        g->finished = 1;
        g->winner = 1;
        snprintf(msg, sizeof(msg), "%s est K.O. !", g->opponent.name);
        add_message(g, msg);
    }
    else if (g->player.hp <= 0)
    {
        g->finished = 1;
        g->winner = 2;
        snprintf(msg, sizeof(msg), "%s est K.O. !", g->player.name);
        add_message(g, msg);
    }
    return g->finished;
}

int compute_damage(const Monster *caster, const Monster *target, int power)
{
    int atk = caster->atk;
    int def = target->def;
    int damage;

    if (caster->boost_turns > 0)
        atk = atk * 3 / 2;
    if (def < 1)
        def = 1;

    damage = power * atk / (2 * def);
    damage = damage * (RANDOM_MIN + rand() % RANDOM_RANGE) / 100;
    if (damage < 1)
        damage = 1;
    return damage;
}

void add_message(Game *g, const char *text)
{
    int i;

    for (i = NUM_MESSAGES - 1; i > 0; i--)
        strcpy(g->messages[i], g->messages[i - 1]);

    strncpy(g->messages[0], text, MSG_SIZE - 1);
    g->messages[0][MSG_SIZE - 1] = '\0';
}

static void effect_attack(Game *g, Monster *caster, Monster *target, const Ability *a)
{
    char msg[MSG_SIZE];
    int value = fight_remove_hp(target, compute_damage(caster, target, a->power));

    add_damage_stat(g, caster, value);
    snprintf(msg, sizeof(msg), "%s utilise %s : %d degats", caster->name, a->name, value);
    add_message(g, msg);
}

static void effect_heal(Game *g, Monster *caster, Monster *target, const Ability *a)
{
    char msg[MSG_SIZE];
    int value = a->power;

    (void)target;
    if (caster->hp + value > caster->max_hp)
        value = caster->max_hp - caster->hp;
    caster->hp = caster->hp + value;
    snprintf(msg, sizeof(msg), "%s utilise %s : +%d PV", caster->name, a->name, value);
    add_message(g, msg);
}

static void effect_poison(Game *g, Monster *caster, Monster *target, const Ability *a)
{
    char msg[MSG_SIZE];

    target->poison_turns = EFFECT_TURNS;
    snprintf(msg, sizeof(msg), "%s utilise %s : poison 3 tours", caster->name, a->name);
    add_message(g, msg);
}

static void effect_boost(Game *g, Monster *caster, Monster *target, const Ability *a)
{
    char msg[MSG_SIZE];

    (void)target;
    caster->boost_turns = EFFECT_TURNS;
    snprintf(msg, sizeof(msg), "%s utilise %s : attaque +50%%", caster->name, a->name);
    add_message(g, msg);
}

static const EffectFn effects[NUM_EFFECTS] = {effect_attack, effect_heal, effect_poison, effect_boost};

void use_ability(Game *g, Monster *caster, Monster *target, int index)
{
    const Ability *a;

    if (index < 0 || index >= caster->num_abilities)
    {
        add_message(g, "Ability invalide.");
        return;
    }
    a = &caster->abilities[index];

    if ((int)a->effect < 0 || (int)a->effect >= NUM_EFFECTS)
    {
        add_message(g, "Effet inconnu.");
        return;
    }
    effects[a->effect](g, caster, target, a);
}

void end_of_turn(Game *g, Monster *m)
{
    char msg[MSG_SIZE];
    int loss;

    if (m->poison_turns > 0)
    {
        loss = m->max_hp * POISON_PCT / 100;
        if (loss < 1)
            loss = 1;
        loss = fight_remove_hp(m, loss);
        if (m == &g->player)
            g->opponent_damage += loss;
        else
        {
            g->player_damage += loss;
        }
        snprintf(msg, sizeof(msg), "%s perd %d PV (poison)", m->name, loss);
        snprintf(msg, sizeof(msg), "%s perd %d PV (poison)", m->name, loss);
        add_message(g, msg);

        m->poison_turns--;
        if (m->poison_turns == 0)
        {
            snprintf(msg, sizeof(msg), "%s n'est plus empoisonne", m->name);
            add_message(g, msg);
        }
    }

    if (m->boost_turns > 0)
    {
        m->boost_turns--;
        if (m->boost_turns == 0)
        {
            snprintf(msg, sizeof(msg), "Le boost de %s est termine", m->name);
            add_message(g, msg);
        }
    }
}

int ai_choice(const Monster *ai, const Monster *opponent)
{
    int i;
    int heal = -1, poison = -1, boost = -1;
    int best = -1, best_power = -1;

    for (i = 0; i < ai->num_abilities; i++)
    {
        switch (ai->abilities[i].effect)
        {
        case ATTACK:
            if (ai->abilities[i].power > best_power)
            {
                best_power = ai->abilities[i].power;
                best = i;
            }
            break;
        case HEAL:
            if (heal == -1)
                heal = i;
            break;
        case POISON:
            if (poison == -1)
                poison = i;
            break;
        case BOOST:
            if (boost == -1)
                boost = i;
            break;
        }
    }

    if (heal != -1 && ai->hp * 100 < ai->max_hp * HEAL_THRESHOLD)
        return heal;

    if (poison != -1 && opponent->poison_turns == 0 && rand() % 2 == 0)
        return poison;

    if (best != -1)
        return best;

    if (poison != -1)
        return poison;
    if (boost != -1)
        return boost;
    return 0;
}

static int ai_random(const Monster *ai)
{
    if (ai->num_abilities <= 0)
        return 0;
    return rand() % ai->num_abilities;
}

static int ai_hard(const Game *g)
{
    int i, score;
    int best = 0, best_score = INT_MIN;

    for (i = 0; i < g->opponent.num_abilities; i++)
    {
        Game trial = *g;
        use_ability(&trial, &trial.opponent, &trial.player, i);
        score = trial.opponent.hp - trial.player.hp;
        if (score > best_score)
        {
            best_score = score;
            best = i;
        }
    }
    return best;
}

int ai_decide(const Game *g)
{
    switch (g->ai_level)
    {
    case EASY:
        return ai_random(&g->opponent);
    case HARD:
        return ai_hard(g);
    default:
        return ai_choice(&g->opponent, &g->player);
    }
}

void new_game(Game *g, const Monster *player, const Monster *opponent)
{
    int i;

    g->player = *player;
    g->opponent = *opponent;

    g->player.hp = g->player.max_hp;
    g->player.poison_turns = 0;
    g->player.boost_turns = 0;
    g->opponent.hp = g->opponent.max_hp;
    g->opponent.poison_turns = 0;
    g->opponent.boost_turns = 0;

    for (i = 0; i < NUM_MESSAGES; i++)
        g->messages[i][0] = '\0';

    g->turn = 1;
    g->finished = 0;
    g->winner = 0;
    g->ai_level = 1;
    g->player_damage = 0;
    g->opponent_damage = 0;

    add_message(g, "Le combat commence !");
}

void play_turn(Game *g, int player_choice)
{
    Monster *order[2];
    int choices[2];
    int ai_pick, player_first, i;
    Monster *target;

    if (g->finished)
        return;
    if (player_choice < 0 || player_choice >= g->player.num_abilities)
    {
        add_message(g, "Ability invalide.");
        return;
    }

    ai_pick = ai_decide(g);

    if (g->player.speed != g->opponent.speed)
        player_first = g->player.speed > g->opponent.speed;
    else
        player_first = rand() % 2;

    if (player_first)
    {
        order[0] = &g->player;
        order[1] = &g->opponent;
        choices[0] = player_choice;
        choices[1] = ai_pick;
    }
    else
    {
        order[0] = &g->opponent;
        order[1] = &g->player;
        choices[0] = ai_pick;
        choices[1] = player_choice;
    }

    for (i = 0; i < 2; i++)
    {
        target = (order[i] == &g->player) ? &g->opponent : &g->player;
        use_ability(g, order[i], target, choices[i]);
        if (fight_check_end(g))
            return;
    }

    for (i = 0; i < 2; i++)
    {
        end_of_turn(g, order[i]);
        if (fight_check_end(g))
            return;
    }

    g->turn++;
}
