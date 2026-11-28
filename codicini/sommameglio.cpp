#include <iostream>
#include <vector>

using namespace std;

int segmax(vector<int> a){

    int maxres = 0;
    for (int i = 0; i < a.size(); ++i){///i scorre sugli elementi di a e sceglie da dove far partire la somma
        int totale = 0;
        for (int j = i; j < a.size(); ++j){ ///fissato l'elemento da cui partire j parte a sommare.
            totale += a[j];
            if (totale > maxres)
                maxres = totale;
        }
    }
    return maxres;

}

///i scorre sugli elementi di a e sceglie da dove far partire la somma, j somma dall elemento che indica i 
///ino alla fine dell array, totale tiene segno della somma corrente e se è maggiore di maxres allora maxres 
///diventa totale. è importante che la somma sia fatta in oridne e che non sia limitata a un 
///segmento di lunghezza fissata. con questo algoritmo l efficienza è O(n**2) e non O(n**3) come nel caso precedente.


int main (){

vector<int> a= {4,-6,3,5,-2,1,-4,6,7,-5,-2,48,3,-5,6,7,-8,9,-10,5,6,-7,8,-9,10,11,12,13,-14,15,16,17};

cout << segmax(a) << endl;


}
