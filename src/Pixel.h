#ifndef _PIXEL_H
#define _PIXEL_H

    /**
 * @struct Pixel
 * @brief Structure représentant un pixel dans le graphe d'image.
 * chauque pixel stocke:
 * - son intensité lumineuse (0..255)
 * - 6 capacités (O, E, N, S, S (source), P (puits))
 * - 6 flots (O, E, N, S, S (source), P (puits))
 */

/** @brief Énumération pour représenter les directions du pixel */
 enum Direction {
    OUEST=0, // gauche (j-1)
    EST=1,  // droite (j+1)
    NORD=2, // haut (i-1)
    SUD=3,  // bas (i+1)
    SOURCE=4, // Arc depuis la source S (haut)
    PUIT=5 // Arc vers le puits P (bas)
};
/**
 * @brief représente un noeud (pixel) du graphe avec 6 arcs sortants
 */
class Pixel {
    private:
        int intensite; ///< Intensité lumineuse (0..255)
        int capacites[6]; ///< Capacités des 6 arcs sortants
        int flots[6]; ///< Flots des 6 arcs sortants


    public:
    /**
     * @brief Constructeur par défaut :
     * pixel noir et flots/capacites nuls
     */

    Pixel();
     /**
     * @brief Constructeur avec intensite.
     * @param i Valeur de la intensite.
     */
    Pixel(int i);

    /** @brief Renvoie l'intensité du pixel */
    int getIntensite() const;
    void setIntensite(int i);

    /** @brief Renvoie la capacité dans une direction donnée */
    int getCapacite(Direction dir) const;

    /** @brief Définit la capacité dans une direction donnée */
    void setCapacite(Direction dir,int cap);

    /** @brief Renvoie le flot dans une direction donnée */
    int getFlot(Direction dir) const;

    /** @brief Définit le flot dans une direction donnée */
    void setFlot(Direction dir, int flot);

    /**
     * @brief Augmente le flot dans une direction donnée de la valeur spécifiée
     * @param dir Direction dans laquelle augmenter le flot
     * @param val Valeur à ajouter au flot existant
     */
    void augmenterFlot (Direction dir, int val);

    /**
     * @brief Diminue le flot dans une direction donnée de la valeur spécifiée
     */
    void diminuerFlot (Direction dir, int val);

    /** 
     * @brief Vérifie si l'arc dans une direction donnée est saturé
     */
    bool arcSature(Direction dir) const;

    unsigned int capaciteDisponible(Direction dir) const;


    /** @brief Affiche les informations du pixel (pour le débogage)
     */
    void afficher() const;
};

Direction directionOpposee (Direction dir);

#endif // _PIXEL_H
