#include "Pixel.h"
#include <iostream>

// Constructeur par défaut
Pixel::Pixel(): intensite (0) {
    for (int i = 0; i < 6; ++i) {
        capacites[i] = 0;
        flots[i] = 0;
    }
}

// Constructeur avec intensité
Pixel::Pixel(int i): intensite (i) {
    for (int j = 0; j < 6; ++j) {
        capacites[j] = 0;
        flots[j] = 0;
    }
}   

// Intensité
int Pixel::getIntensite() const {
    return intensite;
}
void Pixel::setIntensite(int i) {
    intensite = i;
}

// Capacités
int Pixel::getCapacite(Direction dir) const {
    if (dir < 6) {
        return capacites[dir];
    } else {
        std::cerr << "Direction invalide dans getCapacite" << std::endl
                    << "Dir: " << dir << std::endl;
        return -1;
    }
}

void Pixel::setCapacite(Direction dir, int cap) {
    if (dir < 6) {
        capacites[dir] = cap;
    } else {
        std::cerr << "Direction invalide dans setCapacite" << std::endl
                    << "Dir: " << dir << std::endl;
    }
}

// Flots
int Pixel::getFlot(Direction dir) const {
    if (dir < 6) {
        return flots[dir];
    } else {
        std::cerr << "Direction invalide dans getFlot" << std::endl
                    << "Dir: " << dir << std::endl;
        return -1;
    }
}   

void Pixel::setFlot(Direction dir, int flot) {
    if (dir < 6) {
        flots[dir] = flot;
    } else {
        std::cerr << "Direction invalide dans setFlot" << std::endl
                    << "Dir: " << dir << std::endl;
    }
}

// Augmenter le flot
void Pixel::augmenterFlot(Direction dir, int val) {
    if (dir < 6) {
        flots[dir] += val;
    } else {
        std::cerr << "Direction invalide dans augmenterFlot" << std::endl
                    << "Dir: " << dir << std::endl;
    }
}

// Diminuer le flot
void Pixel::diminuerFlot(Direction dir, int val) {
    if (dir < 6) {
        flots[dir] -= val;
    } else {
        std::cerr << "Direction invalide dans diminuerFlot" << std::endl
                    << "Dir: " << dir << std::endl;
    }
}

// Vérifier si l'arc est saturé
bool Pixel::arcSature(Direction dir) const {
    if (dir < 6) {
        return flots[dir] >= capacites[dir];
    } else {
        std::cerr << "Direction invalide dans arcSature" << std::endl
                    << "Dir: " << dir << std::endl;
        return false;
    }
}

// Capacité disponible
unsigned int Pixel::capaciteDisponible(Direction dir) const {
    if (dir < 6) {
        return capacites[dir] - flots[dir];
    } else {
        std::cerr << "Direction invalide dans capaciteDisponible" << std::endl
                    << "Dir: " << dir << std::endl;
        return 0;
    }
}


// Affichage pour le débogage
void Pixel::afficher() const {
    std::cout << "Intensité: " << intensite << std::endl;
    std::cout << "Capacités: ";
    for (int i = 0; i < 6; ++i) {
        std::cout << capacites[i] << " ";
    }
    std::cout << std::endl;
    std::cout << "Flots: ";
    for (int i = 0; i < 6; ++i) {
        std::cout << flots[i] << " ";
    }
    std::cout << std::endl;
}

Direction directionOpposee(Direction dir){
    switch (dir)
    {
    case OUEST : return EST; break;
    case EST : return OUEST; break;
    case NORD : return SUD; break;
    case SUD : return NORD; break;
    default: return dir;
        break;
    }
}
