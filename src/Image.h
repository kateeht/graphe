#ifndef _IMAGE_H
#define _IMAGE_H
#include <string>
#include "Pixel.h"
#include <fstream>
#include <iostream>
#include <vector>
/**
 * @class Image
 * @brief Classe représentant une image comme un graphe de pixels.
 * L'image est stockée dans un tableau 1D de taille L*C
 * Le pixel (i,j) est à l'indice i*C + j
 */
class Image{
  private:
    std::vector<Pixel> pixels;  ///< le tableau 1D de pixels
    unsigned int L; //lignes (hauteur)
    unsigned int C; // colonnes (largeur)

    // methode BFS pour Ford - Fulkerson
    bool chercherCheminAmeliorant (int pred[], Direction dir[]); 
    int calculerCapaciteMinimale (const int pred[], const Direction dir[], int pixelArrivee);
    void augmenterFlotSurChemin (const int pred[], const Direction dir[],int pixelArrivee ,int x);
    void partitionnerPixel();

    //Calcul des capacites
    int capaciteEntrePixels (unsigned int p,unsigned int q, double sigma, int H) const;
    int capaciteSourceVersPixel (unsigned int p, double alpha) const;
    int capacitePixelVersPuit (unsigned p, double alpha) const;

  public:

    // Constructeur par défaut.
        Image();
    // Constructeur avec dimensions.
        Image(unsigned int l, unsigned int c);
    // Constructeur à partir d'un fichier PPM.
        Image (const std::string &filename);
    // Constructeur de copie    
        Image (const Image &img);
    // Opérateur d'affectation
        Image& operator=(const Image &img);
    // Destructeur.
        ~Image();

    // Access aux pixels
        unsigned int getL() const{ return L; }
        unsigned int getC() const{ return C; }
        unsigned int size() const{ return L*C; }
    // Conversion coordonnées 2D <-> indice 1D
        unsigned int coord2DTo1D(unsigned int i, unsigned int j) const{ return i*C + j; }
        unsigned int indiceLigne(unsigned int i) const { return i / C;}
        unsigned int indiceColonne (unsigned int i) const { return i % C;}


    //Récupère le pixel original de coordonnées (i,j).
      Pixel& getPix(unsigned int i, unsigned int l);
    // Récupère le pixel original de coordonnées (x,y) en lecture seule.
      const Pixel&  getPix(unsigned int i,unsigned int l) const; 
    
    // Modifie la couleur d'un pixel aux coordonnées (x,y).
        void setPix (unsigned int i, unsigned int l,const Pixel &pix) ;

    // Voisinage
        int Voisin(unsigned int x, Direction dir) const;
        bool aVoisin(unsigned int x, Direction dir) const;
    
        // Acces propriétés du graphe
        int getIntensite(unsigned int i) const;
        void setIntensite(unsigned int i, int intensite);
        int getCapacite(unsigned int i, Direction dir) const;
        void setCapacite(unsigned int i, Direction dir, int cap);
        int getFlot(unsigned int i, Direction dir) const;
        void setFlot(unsigned int i, Direction dir, int flot);
    
    // capacités
        void calculerCapacites(double sigma, double alpha, int H);
        void initFlots();
    
    // Flot maximal 
        int calculerFlotMaximal(); 
    
    // Binarisation
        void binariser(); //apres flot maximal -> 0 ou 255
    
    // I/O
    // Sauvegarde l'image dans un fichier au format PPM.
        void sauver(const std::string& filename) const;
    // Charge une image à partir d'un fichier PPM.
        void ouvrir(const std::string& filename);
        void afficher()const;
        
};
#endif
