#ifndef GAME_H
#define GAME_H

// CONSTANTS
#define MAX_NAME 32
#define MAX_ABILITIES 4
#define MAX_SHAPES 30
#define NUM_MESSAGES 5
#define MSG_SIZE 100

// TYPES
typedef enum
{
    ATTACK,
    HEAL,
    POISON,
    BOOST
} EffectType;
typedef struct
{
    char name[MAX_NAME];
    int power;
    EffectType effect;
} Ability;

typedef enum
{
    EASY,
    NORMAL,
    HARD
} AILevel;

typedef struct
{
    char type; // 'c' circle, 'r' rectangle, 'l' line
    int x, y;  // circle: center | rect: corner | line: start
    int a, b;  // circle: a = radius | rect: width, height | line: end point (a, b)

    int red, green, blue;
} Shape;
typedef struct
{
    char name[MAX_NAME];
    int hp, max_hp, atk, def, speed;
    int poison_turns; /* 0 = not poisoned */
    int boost_turns;  /* 0 = no boost */
    Ability abilities[MAX_ABILITIES];
    int num_abilities;
    Shape shapes[MAX_SHAPES];
    int num_shapes;
} Monster;
typedef struct
{
    Monster player;
    Monster opponent;
    char messages[NUM_MESSAGES][MSG_SIZE]; /* messages[0] = most recent */
    int messagei;
    int turn;
    int finished; // 0 = ongoing, 1 = over
    int winner;   // 1 = player, 2 = opponent

    AILevel ai_level;  /* 0 easy, 1 normal, 2 hard (phase 3) */
    int player_damage; /* end-of-game statistics (phase 3) */
    int opponent_damage;
} Game;

// combat.c
int compute_damage(const Monster *caster, const Monster *target, int power);
void add_message(Game *g, const char *text);
void use_ability(Game *g, Monster *caster, Monster *target, int index);
void end_of_turn(Game *g, Monster *m);
int ai_choice(const Monster *ai, const Monster *opponent);
void play_turn(Game *g, int player_choice);
void new_game(Game *g, const Monster *player, const Monster *opponent);
int ai_decide(const Game *g);

// files.c
Monster test_monster(void);
void print_monster(const Monster *m);
int load_monster(const char *path, Monster *m);
Monster *load_all_monsters(const char *list, int *count);
int save_game(const Game *g, const char *path);
int load_game(Game *g, const char *path);
#endif
