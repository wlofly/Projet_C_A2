#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "game.h"
#define NUM_BATTLES 1000
#define MAX_TURNS 200
#define SAVE_SIGNATURE 2026
#define SAVE_SLOTS 3

static EffectType text_to_effect(const char *str)
{
    if (strcmp(str, "soin") == 0)
    {
        return HEAL;
    }
    if (strcmp(str, "poison") == 0)
    {
        return POISON;
    }
    if (strcmp(str, "boost") == 0)
    {
        return BOOST;
    }
    return ATTACK;
}

void print_monster(const Monster *m)
{
    if (m == NULL)
    {
        return;
    }

    printf("%s : PV %d/%d\n", m->name, m->hp, m->max_hp);
    printf("ATK : %d\n", m->atk);
    printf("DEF : %d\n", m->def);
    printf("SPEED : %d\n", m->speed);
    printf("Capacites :\n");

    for (int i = 0; i < m->num_abilities; i++)
    {
        printf("%s - ", m->abilities[i].name);

        switch (m->abilities[i].effect)
        {
        case ATTACK:
            printf("attaque");
            break;
        case HEAL:
            printf("soin");
            break;
        case POISON:
            printf("poison");
            break;
        case BOOST:
            printf("boost");
            break;
        default:
            printf("effet inconnu");
            break;
        }

        printf(" (%d)\n", m->abilities[i].power);
    }
}

int load_monster(const char *path, Monster *m)
{
    if (path == NULL || m == NULL)
    {
        return 0;
    }

    FILE *f = fopen(path, "r");
    if (f == NULL)
    {
        printf("Erreur : Fichier introuvable (%s)\n", path);
        return 0;
    }

    m->num_abilities = 0;
    m->num_shapes = 0;
    m->poison_turns = 0;
    m->boost_turns = 0;
    int stats_found = 0;
    int line_num = 0;
    char line[256];
    char word[32];

    while (fgets(line, sizeof(line), f) != NULL)
    {
        line_num++;

        if (sscanf(line, "%31s", word) != 1 || word[0] == '#')
        {
            continue;
        }

        if (strcmp(word, "nom") == 0)
        {
            if (sscanf(line, "nom %31[^\n]", m->name) != 1)
            {
                printf("Erreur : %s ligne %d : nom mal ecrit\n", path, line_num);
                fclose(f);
                return 0;
            }
        }
        else if (strcmp(word, "stats") == 0)
        {
            if (sscanf(line, "stats %d %d %d %d", &m->max_hp, &m->atk, &m->def, &m->speed) != 4)
            {
                printf("Erreur : %s ligne %d : stats mal ecrites\n", path, line_num);
                fclose(f);
                return 0;
            }
            m->hp = m->max_hp;
            stats_found = 1;
        }
        else if (strcmp(word, "power") == 0)
        {
            if (m->num_abilities >= MAX_ABILITIES)
            {
                printf("Erreur : %s ligne %d : trop de capacites (max %d)\n", path, line_num, MAX_ABILITIES);
                fclose(f);
                return 0;
            }

            Ability *a = &m->abilities[m->num_abilities];
            char effect[32];
            if (sscanf(line, "power %31s %31s %d", a->name, effect, &a->power) != 3)
            {
                printf("Erreur : %s ligne %d : capacite mal ecrite\n", path, line_num);
                fclose(f);
                return 0;
            }
            a->effect = text_to_effect(effect);
            m->num_abilities++;
        }
        else if (strcmp(word, "circle") == 0)
        {
            if (m->num_shapes >= MAX_SHAPES)
            {
                printf("Erreur : %s ligne %d : trop de formes (max %d)\n", path, line_num, MAX_SHAPES);
                fclose(f);
                return 0;
            }

            Shape *s = &m->shapes[m->num_shapes];
            if (sscanf(line, "circle %d %d %d %d %d %d", &s->x, &s->y, &s->a, &s->red, &s->green, &s->blue) != 6)
            {
                printf("Erreur : %s ligne %d : cercle mal ecrit\n", path, line_num);
                fclose(f);
                return 0;
            }
            s->type = 'c';
            s->b = 0;
            m->num_shapes++;
        }
        else if (strcmp(word, "rect") == 0 || strcmp(word, "line") == 0)
        {
            if (m->num_shapes >= MAX_SHAPES)
            {
                printf("Erreur : %s ligne %d : trop de formes (max %d)\n", path, line_num, MAX_SHAPES);
                fclose(f);
                return 0;
            }

            Shape *s = &m->shapes[m->num_shapes];
            if (sscanf(line, "%*s %d %d %d %d %d %d %d", &s->x, &s->y, &s->a, &s->b, &s->red, &s->green, &s->blue) != 7)
            {
                printf("Erreur : %s ligne %d : forme rect/ligne mal ecrite\n", path, line_num);
                fclose(f);
                return 0;
            }
            s->type = word[0] == 'r' ? 'r' : 'l';
            m->num_shapes++;
        }
        else
        {
            printf("Erreur : %s ligne %d : mot inconnu '%s'\n", path, line_num, word);
            fclose(f);
            return 0;
        }
    }

    if (!stats_found)
    {
        printf("Erreur : %s : aucune ligne 'stats' trouvee\n", path);
        fclose(f);
        return 0;
    }
    fclose(f);
    return 1;
}

Monster *load_all_monsters(const char *list, int *count)
{
    if (count == NULL)
    {
        return NULL;
    }
    *count = 0;

    if (list == NULL)
    {
        return NULL;
    }

    FILE *f = fopen(list, "r");
    if (f == NULL)
    {
        printf("Erreur : Impossible d'ouvrir la liste (%s)\n", list);
        return NULL;
    }

    Monster *monsters = NULL;
    char path[256];

    while (fgets(path, sizeof(path), f) != NULL)
    {
        path[strcspn(path, "\r\n")] = '\0';

        if (strlen(path) == 0)
        {
            continue;
        }

        Monster *grown = realloc(monsters, (*count + 1) * sizeof(Monster));
        if (grown == NULL)
        {
            printf("Erreur : Echec de reallocation memoire\n");
            break;
        }
        monsters = grown;

        if (load_monster(path, &monsters[*count]))
        {
            (*count)++;
        }
    }

    fclose(f);
    return monsters;
}

static int build_slot_path(int slot, char *buffer, size_t size)
{
    if (slot < 1 || slot > SAVE_SLOTS)
    {
        printf("Erreur : Emplacement invalide (%d). Choisir 1, 2 ou 3.\n", slot);
        return 0;
    }

    snprintf(buffer, size, "save%d.dat", slot);
    return 1;
}

int save_game(const Game *g, const char *path)
{
    if (g == NULL || path == NULL)
    {
        return 0;
    }

    FILE *f = fopen(path, "wb");
    if (f == NULL)
    {
        printf("Erreur : Impossible d'ouvrir '%s' en ecriture\n", path);
        return 0;
    }

    int signature = SAVE_SIGNATURE;
    if (fwrite(&signature, sizeof(signature), 1, f) != 1 ||
        fwrite(g, sizeof(Game), 1, f) != 1)
    {
        printf("Erreur : Echec d'ecriture dans '%s'\n", path);
        fclose(f);
        return 0;
    }

    fclose(f);
    return 1;
}

int load_game(Game *g, const char *path)
{
    if (g == NULL || path == NULL)
    {
        return 0;
    }

    FILE *f = fopen(path, "rb");
    if (f == NULL)
    {
        printf("Erreur : Fichier '%s' introuvable\n", path);
        return 0;
    }

    int signature = 0;
    if (fread(&signature, sizeof(signature), 1, f) != 1)
    {
        printf("Erreur : Fichier '%s' vide ou illisible\n", path);
        fclose(f);
        return 0;
    }

    if (signature != SAVE_SIGNATURE)
    {
        printf("Erreur : '%s' refuse (signature %d invalide, attendu %d)\n",
               path, signature, SAVE_SIGNATURE);
        fclose(f);
        return 0;
    }

    Game temp;
    if (fread(&temp, sizeof(Game), 1, f) != 1)
    {
        printf("Erreur : Donnees corrompues ou tronquees dans '%s'\n", path);
        fclose(f);
        return 0;
    }

    *g = temp;
    fclose(f);
    return 1;
}

int save_game_slot(const Game *g, int slot)
{
    char path[32];
    if (!build_slot_path(slot, path, sizeof(path)))
    {
        return 0;
    }
    return save_game(g, path);
}

int load_game_slot(Game *g, int slot)
{
    char path[32];
    if (!build_slot_path(slot, path, sizeof(path)))
    {
        return 0;
    }
    return load_game(g, path);
}

int append_score(const char *monster_name, int turns)
{
    if (monster_name == NULL || turns < 0)
    {
        return 0;
    }

    FILE *f = fopen(SCORES_FILE, "a");
    if (f == NULL)
    {
        printf("Erreur : Impossible d'ouvrir '%s' en ajout\n", SCORES_FILE);
        return 0;
    }

    char clean_name[MAX_SCORE_NAME];
    snprintf(clean_name, sizeof(clean_name), "%s", monster_name);
    for (size_t i = 0; clean_name[i] != '\0'; i++)
    {
        if (clean_name[i] == '\n' || clean_name[i] == '\r')
        {
            clean_name[i] = '_';
        }
    }

    if (fprintf(f, "%s %d\n", clean_name, turns) < 0)
    {
        printf("Erreur : Echec d'ecriture dans '%s'\n", SCORES_FILE);
        fclose(f);
        return 0;
    }

    fclose(f);
    return 1;
}

static int compare_scores(const void *a, const void *b)
{
    const Score *sa = (const Score *)a;
    const Score *sb = (const Score *)b;

    if (sa->turns != sb->turns)
    {
        return sa->turns - sb->turns;
    }

    return strcmp(sa->monster_name, sb->monster_name);
}

Score *load_sorted_scores(const char *path, int *count)
{
    if (count == NULL)
    {
        return NULL;
    }
    *count = 0;

    if (path == NULL)
    {
        return NULL;
    }

    FILE *f = fopen(path, "r");
    if (f == NULL)
    {
        return NULL;
    }

    Score *scores = NULL;
    char line[256];

    while (fgets(line, sizeof(line), f) != NULL)
    {
        Score entry;
        if (sscanf(line, "%31s %d", entry.monster_name, &entry.turns) == 2)
        {
            Score *grown = realloc(scores, (*count + 1) * sizeof(Score));
            if (grown == NULL)
            {
                printf("Erreur : Echec de reallocation memoire pour les scores\n");
                break;
            }
            scores = grown;
            scores[*count] = entry;
            (*count)++;
        }
    }

    fclose(f);

    if (*count > 1)
    {
        qsort(scores, (size_t)(*count), sizeof(Score), compare_scores);
    }

    return scores;
}

void print_top_scores(const Score *scores, int count, int limit)
{
    printf("=== Meilleurs scores ===\n");
    if (scores == NULL || count <= 0)
    {
        printf("Aucun score enregistre.\n");
        return;
    }

    int max_display = count < limit ? count : limit;
    for (int i = 0; i < max_display; i++)
    {
        printf("%d. %s - %d tours\n", i + 1, scores[i].monster_name, scores[i].turns);
    }
}

static void reset_monster(Monster *m, const Monster *base)
{
    *m = *base;
    m->hp = m->max_hp;
    m->poison_turns = 0;
    m->boost_turns = 0;
}

static void sim_attack(Monster *attacker, Monster *defender)
{
    int damage = attacker->atk - (defender->def / 2);
    if (attacker->boost_turns > 0)
    {
        damage += 6;
        attacker->boost_turns--;
    }
    if (damage < 1)
    {
        damage = 1;
    }

    defender->hp -= damage;
    if (defender->hp < 0)
    {
        defender->hp = 0;
    }
}

static int simulate_battle(const Monster *base1, const Monster *base2)
{
    Monster m1;
    Monster m2;
    reset_monster(&m1, base1);
    reset_monster(&m2, base2);

    int turn = 0;
    while (m1.hp > 0 && m2.hp > 0 && turn < MAX_TURNS)
    {
        if (m1.speed >= m2.speed)
        {
            sim_attack(&m1, &m2);
            if (m2.hp <= 0)
            {
                return 1;
            }
            sim_attack(&m2, &m1);
            if (m1.hp <= 0)
            {
                return 2;
            }
        }
        else
        {
            sim_attack(&m2, &m1);
            if (m1.hp <= 0)
            {
                return 2;
            }
            sim_attack(&m1, &m2);
            if (m2.hp <= 0)
            {
                return 1;
            }
        }
        turn++;
    }

    return (m1.hp >= m2.hp) ? 1 : 2;
}

static void test_pair(const Monster *m1, const Monster *m2)
{
    int wins_m1 = 0;

    for (int i = 0; i < NUM_BATTLES; i++)
    {
        if (simulate_battle(m1, m2) == 1)
        {
            wins_m1++;
        }
    }

    double pct1 = (wins_m1 * 100.0) / NUM_BATTLES;
    double pct2 = 100.0 - pct1;

    const char *ok1 = (pct1 >= 35.0 && pct1 <= 65.0) ? "OK" : "ADJUST";
    const char *ok2 = (pct2 >= 35.0 && pct2 <= 65.0) ? "OK" : "ADJUST";

    printf("%-12s vs %-12s | %-10s %5.1f%% (%-6s) | %-10s %5.1f%% (%-6s)\n",
           m1->name, m2->name,
           m1->name, pct1, ok1,
           m2->name, pct2, ok2);
}

int run_simulation(const char *list_path)
{
    srand((unsigned int)time(NULL));

    int num_monsters = 0;
    Monster *bestiary = load_all_monsters(list_path, &num_monsters);

    if (bestiary == NULL || num_monsters < 2)
    {
        printf("Error: unable to load at least 2 monsters from %s\n", list_path);
        free(bestiary);
        return 1;
    }

    printf("=== BALANCE BENCHMARK (%d battles / pair) ===\n\n", NUM_BATTLES);

    clock_t start = clock();

    for (int i = 0; i < num_monsters; i++)
    {
        for (int j = i + 1; j < num_monsters; j++)
        {
            test_pair(&bestiary[i], &bestiary[j]);
        }
    }

    clock_t end = clock();
    double total_time = (double)(end - start) / CLOCKS_PER_SEC;

    int num_pairs = (num_monsters * (num_monsters - 1)) / 2;
    printf("\n%d pairs (%d battles) simulated in %.4f s\n",
           num_pairs, num_pairs * NUM_BATTLES, total_time);

    free(bestiary);
    return 0;
}