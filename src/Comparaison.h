#ifndef _COMPARAISON_H
#define _COMPARAISON_H

#include <string>
#include "Image.h"

/**
 * @brief Génère une image PGM de comparaison :
 *        à gauche l'image originale,
 *        à droite l'image binarisée.
 */
void genererComparaison(const Image& originale,
                        const Image& binaire,
                        const std::string& fichierSortie);

#endif // _COMPARAISON_H
