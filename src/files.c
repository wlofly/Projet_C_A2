#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"

static int text_to_effect(const char *str)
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
            if (sscanf(line, "nom %31s", m->name) != 1)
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

Monster *load_all(const char *list, int *count)
{
    FILE *f = fopen(list, "r");
    if (f == NULL)
    {
        printf("Erreur : Impossible d'ouvrir la liste (%s)\n", list);
        *count = 0;
        return NULL;
    }

    Monster *monsters = NULL;
    *count = 0;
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
            printf("Erreur : Échec de reallocation memoire\n");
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

int save_game(const Game *g, const char *path)
{
    FILE *f = fopen(path, "wb");
    if (f == NULL)
    {
        return 0;
    }
    fwrite(g, sizeof(Game), 1, f);
    fclose(f);
    return 1;
}

int load_game(Game *g, const char *path)
{
    FILE *f = fopen(path, "rb");
    if (f == NULL)
    {
        return 0;
    }
    Game temp;
    if (fread(&temp, sizeof(Game), 1, f) != 1)
    {
        fclose(f);
        return 0;
    }
    *g = temp;
    fclose(f);
    return 1;
}
