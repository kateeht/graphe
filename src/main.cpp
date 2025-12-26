#include "Image.h"
#include <iostream>
#include "Comparaison.h"
#include <chrono>
#include <fstream>



int main(int argc, char* argv[]) {

    auto start = std::chrono::high_resolution_clock::now();

    // Paramètres par défaut
    std::string fichierEntree = "data/baboonreduced.pgm";
    std::string fichierSortie = "data/resultat.pgm";
    double sigma = 5.0;
    double alpha = 5.0;
    int H = 100;
    
    // Afficher les paramètres
    std::cout << "========================================" << std::endl;
    std::cout << "TP9 - Encrage d'une image avec 2 couleurs" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Fichier d'entrée: " << fichierEntree << std::endl;
    std::cout << "Fichier de sortie: " << fichierSortie << std::endl;
    std::cout << "Paramètres: sigma=" << sigma 
              << ", alpha=" << alpha 
              << ", H=" << H << std::endl;
    std::cout << "========================================" << std::endl;
    
    // Charger l'image
    std::cout << "\n[1/5] Chargement de l'image..." << std::endl;
    Image img(fichierEntree);
    
    // *** COPIE DE L'ORIGINALE ***
    Image imgOriginal = img;  

    // Calculer les capacités
    std::cout << "\n[2/5] Calcul des capacités..." << std::endl;
    img.calculerCapacites(sigma, alpha, H);
    
    // Initialiser les flots
    std::cout << "\n[3/5] Initialisation des flots..." << std::endl;
    img.initFlots();
    
    // Calculer le flot maximal
    std::cout << "\n[4/5] Calcul du flot maximal (Ford-Fulkerson)..." << std::endl;
    int nbIterations = img.calculerFlotMaximal();
    std::cout << ">>> Nombre total de chemins améliorants: " << nbIterations << std::endl;
    
    // Binariser l'image
    std::cout << "\n[5/5] Binarisation..." << std::endl;
    img.binariser();
    
    // Sauvegarder le résultat
    std::cout << "\nSauvegarde..." << std::endl;
    img.sauver(fichierSortie);

        
    // BONUS : générer une comparaison visuelle avant/après
    genererComparaison(imgOriginal, img, "data/comparaison.pgm");
    
    auto end = std::chrono::high_resolution_clock::now();
    double seconds = std::chrono::duration<double>(end - start).count();

    std::cout << "Temps d'exécution : " << seconds << " s" << std::endl;


    std::cout << "\n========================================" << std::endl;
    std::cout << "Terminé avec succès!" << std::endl;
    std::cout << "========================================" << std::endl;

    std::ofstream log("resultats.txt", std::ios::app);
    log << "Image=" << fichierEntree 
        << "| Sigma=" << sigma 
        << "| Alpha=" << alpha 
        << "| H=" << H 
        << "| Itérations=" << nbIterations 
        << "| Temps=" << seconds << "s" 
        << std::endl;
    log.close();

    std::cout<< "resultats enregistres dans resultats.txt"<<std::endl;
    return 0;
}