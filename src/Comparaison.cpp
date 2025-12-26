#include "Comparaison.h"
#include <fstream>
#include <iostream>


void genererComparaison(const Image& originale,
                        const Image& binaire,
                        const std::string& fichierSortie)
{
    unsigned int L1 = originale.getL(); 
    unsigned int C1 = originale.getC(); 
    unsigned int L2 = binaire.getL();
    unsigned int C2 = binaire.getC();

    if (L1 != L2 || C1 != C2) {
        std::cerr << "[Comparaison] Erreur : images de tailles différentes."
                  << std::endl;
        return;
    }

    unsigned int L = L1;
    unsigned int C = C1 + C2;  // côte à côte

    std::ofstream fichier(fichierSortie); //ofstream sert à écrire dans un fichier 
    if (!fichier) {
        std::cerr << "[Comparaison] Impossible de créer " << fichierSortie
                  << std::endl;
        return;
    }

    // Header PGM
    fichier << "P2\n"; 
    fichier << C << " " << L << "\n";
    fichier << "255\n";

    // Pour chaque ligne
    for (unsigned int i = 0; i < L; ++i) {
        // Partie gauche : originale
        for (unsigned int j = 0; j < C1; ++j) {
            unsigned int idx = originale.coord2DTo1D(i, j); //coord2DTo1D convertit des coordonnées 2D en indice 1D pour accéder au pixel dans le tableau 1D
            fichier << originale.getIntensite(idx) << " ";
        }
        // Partie droite : binaire
        for (unsigned int j = 0; j < C2; ++j) {
            unsigned int idx = binaire.coord2DTo1D(i, j);
            fichier << binaire.getIntensite(idx) << " ";
        }
        fichier << "\n";
    }

    fichier.close();
    std::cout << "[Comparaison] Image de comparaison générée dans "
              << fichierSortie << std::endl;
}
