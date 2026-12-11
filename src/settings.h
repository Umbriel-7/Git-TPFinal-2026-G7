#ifndef SETTINGS_H
#define SETTINGS_H

typedef struct {
    char aliveSymbol;
    char deadSymbol;
    int density;
    int toroidal;
} Settings;

/* Retourne un pointeur vers les paramètres courants du jeu. */
Settings *getSettings(void);

#endif
