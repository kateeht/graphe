#include "Image.h"
#include "Pixel.h"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <queue>


using namespace std;

// Constructeur par défaut
Image::Image(): L(0), C(0){}

// Constructeur avec dimensions
Image::Image(unsigned int l, unsigned int c){
    L = l;
    C = c;
    pixels.resize(L * C);
}

// Constructeur de copie
Image::Image(const Image &img){
    L = img.L;
    C = img.C;
    pixels = img.pixels;
}

// Opérateur d'affectation
Image& Image::operator=(const Image &img){
    if (this != &img) {
        L = img.L;
        C = img.C;
        pixels = img.pixels;
    }
    return *this;
}

//  Constructeur à partir d'un fichier PPM
Image::Image (const std::string &filename): L(0), C(0){
    ouvrir(filename);
}

// Destructeur
Image::~Image(){
    // La mémoire est automatiquement gérée par std::vector   
}

// Récupère le pixel original de coordonnées (i,j).
Pixel& Image::getPix(unsigned int i, unsigned int j){
    return pixels[coord2DTo1D(i,j)];
}       

// Récupère le pixel original de coordonnées (i,j) en lecture seule.
const Pixel& Image::getPix(unsigned int i,unsigned int j) const{
    return pixels[coord2DTo1D(i,j)];
}
// Modifie la couleur d'un pixel aux coordonnées (i,j).
void Image::setPix (unsigned int i, unsigned int j,const Pixel &pix) {
    pixels[coord2DTo1D(i,j)] = pix;
}

// Voisinage
int Image::Voisin(unsigned int x, Direction dir) const{
    unsigned int i = x / C; // ligne
    unsigned int j = x % C; // colonne
    switch(dir){
        case OUEST:
            if(j>0) return coord2DTo1D(i,j-1);
            break;
        case EST:
            if(j<C-1) return coord2DTo1D(i,j+1);
            break;
        case NORD:
            if(i>0) return coord2DTo1D(i-1,j);
            break;
        case SUD:
            if(i<L-1) return coord2DTo1D(i+1,j);
            break;
        case SOURCE:
        case PUIT:
            return x; //S et P n'ont pas de voisin
        default:
            break;
    }
    return -1; // voisin n'existe pas
}

// Vérifie si un pixel a un voisin dans une direction donnée
bool Image::aVoisin(unsigned int x, Direction dir) const{
    if (dir == SOURCE || dir == PUIT){
        return true; // Tous les pixels sont connectes à Soure et Puit
    }
    return Voisin(x,dir) != -1;
}

// Acces propriétés du graphe
int Image::getIntensite(unsigned int i) const{
    return pixels[i].getIntensite();
}
void Image::setIntensite(unsigned int i, int intensite){
    pixels[i].setIntensite(intensite);
}

int Image::getCapacite(unsigned int i, Direction dir) const{
    return pixels[i].getCapacite(dir);
}

void Image::setCapacite(unsigned int i, Direction dir, int cap){
    pixels[i].setCapacite(dir, cap);
}
int Image::getFlot(unsigned int i, Direction dir) const{
    return pixels[i].getFlot(dir);
}
void Image::setFlot(unsigned int i, Direction dir, int flot){
    pixels[i].setFlot(dir, flot);
}

// Initialisation des capacités
void Image::initFlots(){
    for(unsigned int i=0; i<L*C; i++){
        for(int dir=0; dir<6; dir++){
            pixels[i].setFlot(static_cast<Direction>(dir), 0);
        }
    }
}

// Calcul des capacités
// capacite entre 2 pixels
int Image::capaciteEntrePixels(unsigned int p, unsigned int q, double sigma, int H) const{
    double Ip = pixels[p].getIntensite();
    double Iq = pixels[q].getIntensite();
    double diff = Ip - Iq;
    double sigma2 = 2.0 * sigma * sigma;
    double cap = H * exp(-(diff * diff) / sigma2);
    return static_cast<int>(lround(cap));
}

int Image::capaciteSourceVersPixel(unsigned int p, double alpha) const{
    double Ip = pixels[p].getIntensite();
    double cap = - alpha * log((0.0000000001 + Ip) / 255.0000000002);
    return static_cast<int>(lround(cap));
}

int Image::capacitePixelVersPuit (unsigned p, double alpha) const{
    double Ip = pixels[p].getIntensite();
    double cap = - alpha * log((255.0000000001 - Ip) / 255.0000000002);
    return static_cast<int>(lround(cap));
}

void Image::calculerCapacites(double sigma, double alpha, int H){
    // À implémenter : calcul des capacités en fonction des intensités des pixels
    // et des paramètres sigma, alpha, H
    // Capacite vers voisins
    for (unsigned int i = 0; i < L*C ; i++){
        // capacite vers voisins
        if (aVoisin(i,OUEST)){
            int v = Voisin(i,OUEST);
            setCapacite(i,OUEST,capaciteEntrePixels(i,v,sigma,H));
        }
        if (aVoisin(i,EST)){
            int v = Voisin(i,EST);
            setCapacite(i,EST,capaciteEntrePixels(i,v,sigma,H));
        }
        if (aVoisin(i,NORD)){
            int v = Voisin(i,NORD);
            setCapacite(i,NORD,capaciteEntrePixels(i,v,sigma,H));
        }
        if (aVoisin(i,SUD)){
            int v = Voisin(i,SUD);
            setCapacite(i,SUD,capaciteEntrePixels(i,v,sigma,H));
        }
        // capacites Source et Puit
        setCapacite(i,SOURCE,capaciteSourceVersPixel(i,alpha));
        setCapacite(i,PUIT, capacitePixelVersPuit(i,alpha));
    }
}


void Image::sauver(const string &filename) const
{
    ofstream fichier(filename.c_str());
    if (!fichier) {
        cerr << "Erreur: impossible de créer " << filename << endl;
        return;
    }

    fichier << "P2\n" << C << " " << L <<"\n255\n" << endl;
    //Ecrire les intensites
    for (unsigned int i = 0; i < L; i++)
    {
        for (unsigned int j = 0; j < C; j++)
        {
            fichier << pixels[coord2DTo1D(i,j)].getIntensite()<<" ";
            if (j < C-1) fichier<<" ";
        }
        fichier << endl; //  Ajouter un saut de ligne après chaque ligne de pixels
    }
    fichier.close();
    cout << "Sauvegarde de l'image " << filename << " ... OK\n";
}

void Image::ouvrir(const string &filename)
{
    ifstream fichier(filename.c_str());
    if (!fichier) {
        cerr << "Erreur : impossible d'ouvrir " << filename << endl;
        return;
    }
    string format;
    fichier >> format ; // Lire correctement l'en-tête
    if (format != "P2"){
        cerr << "Format non supporté" << endl;
        return;
    }

    unsigned int maxval;
    fichier >> C >> L>> maxval;
    pixels.resize(L*C);
    for (unsigned int i = 0; i < L; i++) {
        for (unsigned int j = 0; j < C; j++) {
            int g;
            fichier >> g;
            pixels[coord2DTo1D(i,j)].setIntensite(g);
        }
    }
    fichier.close();
    cout << "Lecture de l'image " << filename << " ... OK\n";
}
//BFS
bool Image::chercherCheminAmeliorant(int pred[], Direction dir[]){
    enum Couleur { BLANC, GRIS, NOIR };
    
    // structures pour le BFS
    Couleur color[L*C];
    int dist [L*C];

    //initialisation: 
    for (unsigned int i = 0; i <L*C; i++){
        color[i] = BLANC; //colorie(u, blanc)
        pred[i] = -1; // set_pere (u,nil)
        dist[i] = -1; // set_dist(u, infini)
        dir[i]= OUEST;
    }
    // "colorie(s,gris); set_père(s,nil); set_dist(s,0)"
    // "initialise_file_vide(F); enfile(F,s)"

    queue<int> F; //File pour BFS

    //pixels avec capacite dispo depuis Source
    for (unsigned int i = 0; i < L*C; i++){
        int capDispo = getCapacite(i,SOURCE) - getFlot(i,SOURCE);
        if (capDispo > 0){
            color[i] = GRIS; // "colorie(s,gris)
            pred[i] = -2; //set_père(s,nil)
            dist[i] = 0; // set_dist(s,0)
            F.push(i); //enfile(F,s)
        }
    }
    if (F.empty()){
        return false;
    }
    // "tant que non est-vide(F) faire"
    while (!F.empty()){
        int u = F.front(); // "u <- tête(F)
        F.pop(); // défile(F)

        // Verifier si u atteindre PUIT
        int capVersPuit = getCapacite(u,PUIT) - getFlot(u,PUIT);
        if (capVersPuit > 0){
            return true; // chemin trouve
        }
        // pour tout noeud v successeur de u faire
        Direction ordreDir[] = { NORD, SUD, EST, OUEST };
        
        for(unsigned int k = 0; k < 4; k++){
            Direction d = ordreDir[k];
            if (!aVoisin(u,d)) continue;

            int v = Voisin(u,d);
            if (v == -1) continue;

            // si couleur(v)=blanc alors
            if (color[v] == BLANC){
                // Vérifier arc non saturé dans graphe résiduel
                // // Capacité résiduelle = Cap(u,v) - F(u,v) + F(v,u)
                int capDir = getCapacite(u,d);
                int flotDir = getFlot(u,d);
                int flotRetour = getFlot(v,directionOpposee(d));

                int capResiduelle = capDir - flotDir + flotRetour;

                if (capResiduelle > 0){
                    color[v] = GRIS;    //colorie(v, gris)
                    pred[v] = u;    // set_père(v, u)
                    dist[v] = dist[u] + 1;  // set_dist(v, u.dist + 1)
                    dir[v] = d;
                    F.push(v);  // enfile(F, v)

                }
            }
        }
        color[u] = NOIR; //colorie(u,noir)
    }
    return false;
}

int Image:: calculerCapaciteMinimale(const int pred[], const Direction dir[], int pixelArrivee){
    int x = 1e9;
    
    //Capacite arc vers PUIT
    int capVersPuit = getCapacite(pixelArrivee, PUIT) - getFlot(pixelArrivee,PUIT);
    x = min(x,capVersPuit);

    // Remonter le chemin
    int tmp = pixelArrivee;

    while (pred[tmp] != -2){ // -2 = SOURCE
        int predec = pred[tmp]; 
        Direction d = dir[tmp];
        Direction dirOpp = directionOpposee(d);

        // Capacite residuelle
        int capDir = getCapacite(predec,d);
        int flotDir = getFlot(predec,d);
        int flotRetour = getFlot(tmp,dirOpp);

        int capDispo = capDir - flotDir + flotRetour;
        x = min(x,capDispo);

        tmp = predec;
    }

    // Capacité arc depuis SOURCE
    int CapS = getCapacite(tmp,SOURCE) - getFlot(tmp, SOURCE);
    x = min(x,CapS);

    return x;
}

void Image::augmenterFlotSurChemin(const int pred[], const Direction dir[], int pixelArrivee, int x){
    //augmenter flot vers PUIT
    int newFlot = getFlot(pixelArrivee,PUIT) + x;
    setFlot(pixelArrivee, PUIT, newFlot);

    // Remonter le chemin
    int tmp = pixelArrivee;

    while (pred[tmp] != -2){  // -2 = SOURCE
        int predec = pred[tmp];
        Direction d = dir[tmp];
        Direction dirOpp = directionOpposee(d);

        int flotDir = getFlot(predec,d);
        int capDir = getCapacite(predec,d);

        // Gestion satueation + arc inverse
        if (flotDir + x <= capDir){
            // Cas simple: pas de dépassement
            setFlot(predec,d,flotDir + x);
        }else{
            // saturation: reporter excédent sur arc inverse
            setFlot(predec,d,capDir);

            int excedent = flotDir + x - capDir;
            int flotRetour = getFlot(tmp,dirOpp);
            setFlot(tmp,dirOpp, flotRetour - excedent);
        }

        tmp = predec;
    }

    // Augmenter flot depuis SOURCE
    int flotS = getFlot(tmp,SOURCE);
    setFlot(tmp,SOURCE,flotS + x);
}

int Image::calculerFlotMaximal(){
    int pred[L*C];
    Direction dir[L*C];
    int cpt = 0; //compteur

    while(true){
        //chercher chemin ameliorant
        if (!chercherCheminAmeliorant(pred,dir)){
            break; //flot maximal atteint
        }

        //trouver pixe d'arrivee
        int pixelArrivee = -1;
        for (unsigned int i = 0; i < L*C; i++){
            if (pred[i] != -1){
                int capVersPuit = getCapacite(i,PUIT) - getFlot(i,PUIT);
                if (capVersPuit > 0){
                    pixelArrivee = i;
                    break;
                }
            }
        }
        if (pixelArrivee == -1) break;

        // calculer valeur
        int x = calculerCapaciteMinimale(pred,dir,pixelArrivee);
        if (x <= 0) break;

        //augmenter le flot
        augmenterFlotSurChemin(pred,dir,pixelArrivee,x);
        cpt++;

        //afficher progression
        if (cpt % 10000 == 0){
            cout<<"chemins trouves: "<<cpt<<endl;
        }
    }
    cout<<"Flot maximal atteint: "<<cpt<<"iteration"<<endl;
    return cpt;
}

void Image::partitionnerPixel(){
    bool connectSource[L*C];
    for (unsigned int i = 0; i < L*C; i++){
        connectSource[i] = false;
    }
    queue<int> file;

    //Pixels encore connectes a SOURCE (arc non sature)
    for (unsigned int i = 0; i < L*C ; i++){
        if (getFlot(i,SOURCE) < getCapacite(i,SOURCE)){
            file.push(i);
            connectSource[i] = true;
        }
    }

    //BFS pour trouver tous les pixels atteignables depuis SOURCE
    while(!file.empty()){
        int tmp = file.front();
        file.pop();

        Direction d[] = { NORD, SUD, EST, OUEST};

        for (unsigned int k = 0; k < 4; k++){
            if (!aVoisin(tmp,d[k])) continue;

            int voisin = Voisin(tmp, d[k]);
            if (voisin == -1 || connectSource[voisin]) continue;

            // Arc non sature
            if (getFlot(tmp,d[k]) < getCapacite(tmp,d[k])){
                connectSource[voisin] = true;
                file.push(voisin);
            }
        }
    }
    int nbNoirs = 0;
    int nbBlancs = 0;

    for (unsigned int i = 0; i < L*C ; i++){
        if (connectSource[i]){
            setIntensite(i,0);  //NOIR
            nbNoirs++;
        }else{
            setIntensite(i,255);    //BLANC
            nbBlancs++;
        }
    }
    cout<<"Partition: "<<nbNoirs<<" pixels noirs, "<<nbBlancs<<" pixels blancs"<<endl;
}

void Image::binariser(){
    cout<<"Binarisation..."<<endl;
    partitionnerPixel();
    cout<<"Binarisation fini"<<endl;
}

void Image::afficher()const{
    cout<<"Image "<<L<<"x"<<C<<" pixels"<<endl;
    for (unsigned int i = 0; i < L && i < 10; i++) {  // Afficher max 10 lignes
        for (unsigned int j = 0; j < C && j < 10; j++) {
            cout << pixels[coord2DTo1D(i, j)].getIntensite() << " ";
        }
        cout << endl;
    }
    if (L > 10 || C > 10) {
        cout << "..." <<endl;
    }
}





