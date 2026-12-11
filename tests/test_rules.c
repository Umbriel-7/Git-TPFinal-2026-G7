/*
 * Tests des règles du jeu — lancés avec `make test` (et par la CI GitHub).
 */

#include <stdio.h>
#include <stdlib.h>
#include "../src/grid.h"
#include "../src/rules.h"

static int failures = 0;

#define CHECK(condition, message)                    \
    do {                                             \
        if (condition) {                             \
            printf("  OK    %s\n", message);         \
        } else {                                     \
            printf("  ECHEC %s\n", message);         \
            failures++;                              \
        }                                            \
    } while (0)

/* Clignotant horizontal centré en (5, 5) : . . . / X X X / . . . */
static Cell **createBlinker(void)
{
    Cell **grid = createEmptyGrid();
    grid[5][4].status = ALIVE;
    grid[5][5].status = ALIVE;
    grid[5][6].status = ALIVE;
    return grid;
}

static void testNextState(void)
{
    printf("nextState\n");
    CHECK(nextState(DEAD, 3) == ALIVE, "une cellule morte avec 3 voisines naît");
    CHECK(nextState(DEAD, 2) == DEAD, "une cellule morte avec 2 voisines reste morte");
    CHECK(nextState(ALIVE, 2) == ALIVE, "une cellule vivante avec 2 voisines survit");
    CHECK(nextState(ALIVE, 3) == ALIVE, "une cellule vivante avec 3 voisines survit");
    CHECK(nextState(ALIVE, 1) == DEAD, "une cellule vivante avec 1 voisine meurt");
    CHECK(nextState(ALIVE, 4) == DEAD, "une cellule vivante avec 4 voisines meurt");
}

static void testCountNeighbours(void)
{
    printf("countNeighboursAlive\n");
    Cell **grid = createBlinker();
    CHECK(countNeighboursAlive(grid, 5, 5) == 2, "le centre du clignotant a 2 voisines");
    CHECK(countNeighboursAlive(grid, 5, 4) == 1, "l'extrémité du clignotant a 1 voisine");
    CHECK(countNeighboursAlive(grid, 4, 5) == 3, "la case au-dessus du centre a 3 voisines");
    CHECK(countNeighboursAlive(grid, 0, 0) == 0, "un coin vide a 0 voisine");
    freeGrid(grid);
}

static void testBlinker(void)
{
    printf("nextGeneration\n");
    Cell **grid = createBlinker();
    nextGeneration(grid);
    int vertical = grid[4][5].status == ALIVE && grid[5][5].status == ALIVE
                   && grid[6][5].status == ALIVE && grid[5][4].status == DEAD
                   && grid[5][6].status == DEAD;
    CHECK(vertical, "le clignotant horizontal devient vertical");
    nextGeneration(grid);
    int horizontal = grid[5][4].status == ALIVE && grid[5][5].status == ALIVE
                     && grid[5][6].status == ALIVE && grid[4][5].status == DEAD
                     && grid[6][5].status == DEAD;
    CHECK(horizontal, "puis redevient horizontal");
    freeGrid(grid);
}

static void testCountAliveCells(void)
{
    printf("countAliveCells\n");

    Cell **grid = createEmptyGrid();
    if (grid == NULL) {
        CHECK(grid != NULL, "la grille de test a pu être allouée");
        return;
    }

    CHECK(countAliveCells(grid) == 0, "une grille vide contient 0 cellule vivante");

    grid[0][0].status = ALIVE;
    grid[5][5].status = ALIVE;
    grid[GRID_SIZE - 1][GRID_SIZE - 1].status = ALIVE;

    CHECK(countAliveCells(grid) == 3, "la grille contient 3 cellules vivantes");
    freeGrid(grid);
}

static void testGridsAreEqual(void)
{
    printf("gridsAreEqual\n");

    Cell **grid = createEmptyGrid();
    if (grid == NULL) {
        CHECK(grid != NULL, "la grille de test a pu être allouée");
        return;
    }
    grid[0][0].status = ALIVE;

    Cell **copy = copyGrid(grid);
    if (copy == NULL) {
        CHECK(copy != NULL, "la copie de la grille a pu être allouée");
        freeGrid(grid);
        return;
    }

    CHECK(gridsAreEqual(grid, copy) == 1, "une grille et sa copie sont identiques");

    copy[GRID_SIZE - 1][GRID_SIZE - 1].status = ALIVE;
    CHECK(gridsAreEqual(grid, copy) == 0, "les grilles diffèrent après une modification");

    freeGrid(copy);
    freeGrid(grid);
}

int main(void)
{
    testNextState();
    testCountNeighbours();
    testBlinker();
    testCountAliveCells();
    testGridsAreEqual();

    if (failures > 0) {
        printf("\n%d test(s) en échec\n", failures);
        return EXIT_FAILURE;
    }
    printf("\nTous les tests passent\n");
    return EXIT_SUCCESS;
}