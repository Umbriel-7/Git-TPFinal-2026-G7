/*
 * Game of Life — programme principal
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "grid.h"
#include "rules.h"
#include "display.h"
#include "settings.h"

int main(void)
{
    srand((unsigned int) time(NULL));

    Cell **grid = createRandomGrid();
    if (grid == NULL) {
        fprintf(stderr, "Erreur : impossible d'allouer la grille.\n");
        return EXIT_FAILURE;
    }

    int generation = 0;
    int option = -1;

    printGrid(grid, generation);

    while (option != 0) {
        printMenu();
        option = askInt("Votre choix : ");

        switch (option) {
            case 0:
                printf("Au revoir !\n");
                break;
            case 1:
                if (nextGeneration(grid) != 0) {
                    fprintf(stderr, "Erreur : mémoire insuffisante.\n");
                    option = 0;
                    break;
                }
                generation++;
                printGrid(grid, generation);
                break;
            case 5: {
                Settings *s = getSettings();
                int subOption = -1;
                while (subOption != 0) {
                    printf("\n--- Paramètres ---\n");
                    printf("1 - Changer les symboles (actuels : '%c' / '%c')\n", s->aliveSymbol, s->deadSymbol);
                    printf("2 - Nouvelle grille aléatoire (densité actuelle : %d%%)\n", s->density);
                    printf("3 - Activer / désactiver les bords toriques (actuel : %s)\n", s->toroidal ? "Activé" : "Désactivé");
                    printf("0 - Retour\n");
                    subOption = askInt("Votre choix : ");

                    if (subOption == 1) {
                        char buf[32];
                        printf("Symbole cellule vivante : ");
                        if (fgets(buf, sizeof(buf), stdin) != NULL && buf[0] != '\n') {
                            s->aliveSymbol = buf[0];
                        }
                        printf("Symbole cellule morte : ");
                        if (fgets(buf, sizeof(buf), stdin) != NULL && buf[0] != '\n') {
                            s->deadSymbol = buf[0];
                        }
                        printGrid(grid, generation);
                    } else if (subOption == 2) {
                        int d = askInt("Nouvelle densité (0 à 100) : ");
                        if (d < 0) d = 0;
                        if (d > 100) d = 100;
                        s->density = d;

                        Cell **newGrid = createRandomGrid();
                        if (newGrid != NULL) {
                            freeGrid(grid);
                            grid = newGrid;
                            generation = 0;
                            printGrid(grid, generation);
                        } else {
                            fprintf(stderr, "Erreur : mémoire insuffisante.\n");
                        }
                    } else if (subOption == 3) {
                        s->toroidal = !s->toroidal;
                        printf("Bords toriques : %s\n", s->toroidal ? "Activé" : "Désactivé");
                    } else if (subOption != 0) {
                        printf("Option inconnue.\n");
                    }
                }
                break;
            }
            default:
                printf("Option inconnue.\n");
                break;
        }
    }

    freeGrid(grid);
    return EXIT_SUCCESS;
}
