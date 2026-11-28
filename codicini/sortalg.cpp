// compila con:  g++ -std=c++17 sortalg.cpp -o sortalg
//VERSIONE CON APPUNTI 
#include <iostream>
#include <vector>
#include <string>

// per creare numeri casuali
#include <random>
// per misurare i tempi di esecuzione
#include <chrono>

using namespace std;

int random(int a, int b){ // restituisce un numero random in [a..b]
    static random_device rd;  // per inizializzare il generatore
    static mt19937 gen(rd()); // static evita di creare ogni volta il generatore a ogni chiamata 
    uniform_int_distribution<int> dist(a, b);

    return dist(gen);
}

vector<int> generaArrayCasuale(int n, int minVal = -100, int maxVal = 100){  // accetta solo n > 0 oppure tutti gli argomenti
    vector<int> A(n); // vettore di n interi da riempire
    for (auto i = 0; i < n; i++){
        A[i] = random(minVal,maxVal);
    }
    return A;  // non fa la copia!
}

void printArray(const vector<int>& B){
    for (auto x : B){
        cout << x << " ";
    }
    cout << endl;
}


bool verificaordinamento(const vector<int>& A ){
     //complessità theta(n) perché scorre tutto il vettore, anche se è ordinato
    bool risultato = true;
     //elemento neutro rispetto all'operatore &&, se non ci sono elementi allora il vettore è ordinato
    for (auto i =0; i< A.size()-1; ++i){ 
        risultato = risultato && (A[i] <= A[i+1]); // se A[i] > A[i+1] allora risultato diventa false

    }
    return risultato;
}

bool verificaordinamento2(const vector<int>& A ){ 
    //complessità theta(n)
    // versione più efficiente, esce appena trova un elemento fuori posto
    for (auto i =0; i< A.size()-1; ++i){ 
        if(A[i] > A[i+1]){
            return false;
        }
    }
    return true;
}

bool verificaordinamento3(const vector<int>& A ){
    auto i= 0 ;
    while (i < A.size()-1 && A[i] <= A[i+1]) ++i;
    return i >= A.size()-1; // se i è arrivato alla fine allora il vettore è ordinato
    
}

void selectionSort(vector<int>& A){
    for (auto i=0; i < A.size(); ++i){
        // cerca ilminimo elemento tra A[i] e A[n-1] e lo scambia con A[i]
        auto minimo = i;
        auto indiceminimo = 1;
        for (auto j=i+1; j < A.size(); ++j){
            if(minimo > A[j]){
                minimo = A[j];
                indiceminimo = j;
            }
        }
        //scambio A[i] con A[indiceminimo], importante considerare che l'ordine è conta 
        A[indiceminimo] = A[i];
        A[i] = minimo;
    }
}

void insertionSort(vector<int>& A){
    for (auto i=1; i < A.size(); ++i){
        auto t= A[i]; // elemento da inserire
        auto j = i-1;  // indice dell'ultimo elemento ordinato
        while (j >= 0 && A[j] > t){ // sposta a destra gli elementi più grandi di x
            A[j+1] = A[j];
            --j;
        }
        A[j+1] = t; // inserisce x nella posizione corretta
    }
}

int main()
{
    constexpr auto N = 100;                // dimensione = numero di interi random
    vector<int> A = generaArrayCasuale(N); // vector<int> A = {4, -6, 3, 5, -2, 1, -4, 6, -3};
    if (N < 100)
        printArray(A); // questa chiamata ignorata se N è grande

    // array di puntatori a funzioni, evita di scrivere tre volte il codice per misurare i tempi
    using FuncPtr = void (*)(vector<int> &); 
    // la & indica che la funzione riceve un riferimento al vettore, gli viene quindi detto 
    //di non passargli tutto il vettore ma solo la posizione nella memoria dove si trova,
    //rispetto a segmax qui nn si usa const perchè vogliamo modificare il vettore,
    // quindi non possiamo passarlo come const

    const vector<FuncPtr> funzioni = {
        //questo è un vettore fatto di funzioni 
        insertionSort,
        selectionSort
    };
    const vector<string> complessita = {
        "quadratica al caso pessimo",
        "quadratica sempre"
    };

    for (int i = 0; i < funzioni.size(); ++i) {
        auto B = A; // copia del vettore originale
        // perchè visto che non c è const ,l algroritmo modifica il vettore, quindi se non facessimo la copia,
        // dopo il primo sort il vettore sarebbe già ordinato e i tempi sarebbero falsati

        const auto f = funzioni[i]; // sort , const davanti dice al coompilatore che non vogliamo modificare il 
        //puntatore alla funzione, ma solo usarlo per chiamare la funzione
        const auto & costo = complessita[i]; 
        // usa il riferimento, evitiamo la copia della stringa con: auto costo = complessita[i]
        //qui la & indica che non vogliamo fare la copia della stringa, ma solo prendere un riferimento
        // alla stringa originale

        auto start = chrono::steady_clock::now();  // tempo d'inizio

        f(B); // eseguiamo uno dei sort a turno sulla copia (perché?)

        auto stop = chrono::steady_clock::now();    // tempo di fine
        auto durata = chrono::duration_cast<chrono::microseconds>(stop - start);

        if (!verificaordinamento(B)) { 
            // il ! indica che vogliamo il contrario del valore di ritorno della funzione, 
            //quindi se la funzione ritorna false, il ! lo trasforma in true
            cout << "Errore in " << f << endl;
        }

        cout << "Ordinamento (tempo " << costo << "): " << " [" << durata.count() << " microsecondi]" << endl;
    }
   
    return 0;
}
