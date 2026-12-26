/*
 * 12_grafi.cpp
 * Codice dei lucidi 12_Grafi.pptx
 *
 * Compilazione: g++ -std=c++17 -Wall -Wextra -pedantic 12_grafi.cpp -o 12_grafi
 * Esecuzione:   ./12_grafi
 *
 * Il main esegue gli esempi dei lucidi senza richiedere file di input.
 * Per provare altri grafi si possono usare leggiGrafo(),
 * leggiGrafoOrientato() e leggiGrafoPesato() al posto dei caricamenti.
 * I file contengono N M e poi M righe u v, oppure u v peso.
 * I nodi sono numerati da 0 a N-1; non sono previsti cappi o duplicati.
 *
 * Come nei lucidi, (u,v) indica anche un arco non orientato quando
 * il contesto e' non orientato. La classificazione a quattro tipi e
 * DFS_mod riguardano invece soltanto grafi orientati.
 */

#include <algorithm>
#include <cmath>     // isfinite, per controllare i pesi letti da file
#include <fstream>   // ifstream, lettura da file
#include <iostream>
#include <string>
#include <limits>
#include <list>      // coda FIFO della BFS
#include <queue>     // priority_queue di Dijkstra
#include <utility>   // pair
#include <vector>    // liste di adiacenza
#include <sstream>   // stringstream, per leggere N e M da file
#include <unordered_map>
using namespace std;


/*** LETTURA DA FILE: STESSO FORMATO DI grafi.cpp ***/

vector<string> nome ; //identificatore in stringa nodo 
unordered_map <string, int> ; //stringa nodo in identifictore

int N, M; //numero nodi e archi


// Dijkstra richiede pesi finiti non negativi e somme rappresentabili.
bool leggiGrafoPesato(const char* nomeFile, bool orientato = false) {
    ifstream inputcsv(nomeFile);
    string linea;

    N = M = 0;
    bool intestazione = true;
    getline(inputcsv, linea); //salta la prima riga di intestazione
    while(getline(inputcsv, linea)) { //legge una linea alla volt da nomefile
        M++;
        stringstream lineacsv(linea);
        string campo;

        getline(lineacsv, campo, ','); //nodo 1
        if (id.count(campo) == 0) {
            id(campo) = N++;
            nome.push_back(campo);
        
        }
        cout << campo << "" << id(campo) << "" << nome(id(campo)) << endl;
        getline(lineacsv, campo, ','); //nodo 2 
         if (id.count(campo) == 0) {
            id(campo) = N++;
            nome.push_back(campo);
        
        }
        cout << campo << "" << id(campo) << "" << nome(id(campo)) << endl;
        getline(lineacsv, campo, ','); //nodo 3
        double peso = stod(campo); //converte stringa in double
        cout << peso << endl << endl;
        


    }

    return true;
}


int main() {

    leggiGrafoPesato("dati/rurale_estratto.csv");

    return 0;
}
