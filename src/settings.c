#include "settings.h"

static Settings currentSettings = {
    .aliveSymbol = 'X',
    .deadSymbol = '.',
    .density = 50,
    .toroidal = 0
};

Settings *getSettings(void)
{
    return &currentSettings;
}
