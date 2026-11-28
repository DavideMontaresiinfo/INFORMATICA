#include <iostream>
#include <vector>
#include <string>
#include <algorithm>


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

/*
long fatt(long n) {
    if (n <=1) return 1;
    else return n * fatt(n-1);
}
//77cioè se n= 4 , fatt(1)= 1 , fatt(2) = 2*fatt(1)= 2*1=2 , 
//fatt(3)= 3*fatt(2)= 3*2=6 , fatt(4)= 4*fatt(3)= 4*6=24
//quindi stacca memoria fino a fatt(4) e poi la rilibera a ritroso
//long è un tipo di dato intero a 64 bit, quindi può contenere valori molto grandi rispetto a int (che è a 32 bit).

long Fib(long n) {
    //sequenza di fibbonacci 
    vector<long> F(n+1);
    F[0]= F[1]= 1;
    for (long i=2; i<=n; i++) {
        F[i] = F[i-1] + F[i-2];
    }
    return F[n];
}

long Fib(long n) {
    if (n <= 1) return 1;
    else return Fib(n-1) + Fib(n-2);
}

*/
/*per F5 deve risovere F4 e F3 che a sua volta deve risolvere F2 e F1,
quindi la funzione si richiama più volte per calcolare i valori precedenti della sequenza di Fibonacci. 
Questo approccio è meno efficiente rispetto alla versione iterativa che utilizza un vettore per memorizzare i valorigià calcolati.
lo stack qiundi è ordinato come F5( F3( F2(F1 F0) F1) F4( F2(F1 F2) F3(F1 F2(F1 F0)))) in un albero di chiamate 
ricorsive, e ogni volta che una funzione termina, il suo valore viene restituito alla funzione chiamante.
e se si stampano i valori di n sono messi nell ordine in cui sono stati calcolati, quindi 
F5 viene calcolato per ultimo e restituisce il valore finale della sequenza di Fibonacci.
il numero di termini calcolati segue la sequenza di Fibonacci stessa, quindi il numero di termini calcolati 
cresce esponenzialmente con n.
*/

/*  
si può fare un aglroitmo di sorting attraverso un pivot dove si valuta se un elemento è maggiore o minore del pivot
 e si divide l'array in due parti, se l'elemento è minore del pivot va a sinistra, se è maggiore va a destra.
 poi si richiama la funzione ricorsivamente sulle due parti dell'array fino a quando l'array è ordinato.
 tutti gli 0 vengono quindi spostati a sinistra e tutti gli 1 a destra,
 il pivot quindi non vieni mai spostato 
*/

void selectionSort(vector<int>& A){
    for (auto i = 0; i < A.size()-1; ++i){
        // cerca il minimo in A[i.. n-1] dove n = A.size()
        auto minimo = A[i];
        auto indiceMinimo = i;
        for (auto j = i + 1; j < A.size(); ++j){
            if (minimo > A[j]){
                minimo = A[j];
                indiceMinimo = j;
            }
        }
        // scambia A[i] con minimo = A[indiceMinimo], va fatto nell'ordine giusto
        A[indiceMinimo] = A[i];
        A[i] = minimo;
    }
}

void insertionSort(vector<int>& A){
    for (auto i = 1; i < A.size(); ++i){
        auto t = A[i];
        auto j = i;
        while (j > 0 && A[j-1] > t){
            A[j] = A[j-1];
            --j;
        }
        A[j] = t;
    }
}

int Distribuzione(vector<int>& A, int sx, int px, int dx) {//mi occupo solo dell posizioni che vano da sx a dx
    
    if (px != dx)
        swap(A[px], A[dx]); // spostiamo il pivot alla fine dell'array non serve se px=dx

    int i = sx; // indice del più piccolo elemento
    int j = dx -1;

    while (i <= j) { // finché i e j non si incrociano
        while (i <= j && A[i] <= A[dx]) 
            i++; // finché l'elemento corrente è minore del pivot
                // spostiamo l'indice del più piccolo elemento a destra
        while (i <= j && A[j] > A[dx]) 
            j--; // finché l'elemento corrente è maggiore del pivot
                // spostiamo l'indice del più grande elemento a sinistra

        if (i < j) { // se i e j non si sono incrociati, scambiamo gli elementi
            swap(A[i], A[j]); 
            i++; // spostiamo l'indice del più piccolo elemento a destra
            j--; // spostiamo l'indice del più grande elemento a sinistra
        }
    }
    
    if (i != dx) {// se il pivot non è già nella posizione corretta, lo spostiamo 
        swap(A[i], A[dx]);
    return i ;   // facciamo ritornare la funzione il rango del pivot, cioè l'indice del più piccolo elemento
    }
}

void QuicksortDeterministico(vector<int>& A, int sx, int dx) {
    if (sx < dx) {
        int pivot = dx; // scegliamo l'ultimo elemento come pivot
        int rango = Distribuzione(A, sx, pivot, dx); // indice del più piccolo elemento
        QuicksortDeterministico(A, sx, rango - 1); // ordiniamo la parte sinistra attraverso 
                                                    //la ricorsione
        QuicksortDeterministico(A, rango + 1, dx); // ordiniamo la parte
    }
}


void QuicksortDeterministico(vector<int>& A) { // wrapper
    QuicksortDeterministico(A, 0, A.size()-1);
}


void QuicksortRandom(vector<int>& A, int sx, int dx) {
    QuicksortDeterministico(A, 0, A.size()-1); // per ora usiamo lo stesso algoritmo deterministico
}

void QuickSortRandom(vector<int>& A, int sx, int dx) { //più di tutti è stabile e veloce, ma non è deterministico
    if (sx < dx) {
        int pivot = random(sx, dx); 
        // cout << "---> sx = " << sx << " dx = " << dx << "valore pivot = " << A[pivot] << endl;
        // cout << "prima: ";
        // stampaArray(A, sx, dx);
        int rango = Distribuzione(A, sx, pivot, dx);
        // cout << "dopo: ";
        // stampaArray(A, sx, dx);
        QuickSortRandom(A, sx, rango - 1); // magia dell'induzione/ricorsione
        QuickSortRandom(A, rango + 1, dx);
    }
}

void QuickSortRandom(vector<int>& A) { // wrapper
    QuickSortRandom(A, 0, A.size()-1);
}

void insertionSort(vector<int>& A){
    for (auto i = 1; i < A.size(); ++i){
        auto t = A[i];
        auto j = i;
        while (j > 0 && A[j-1] > t){
            A[j] = A[j-1];
            --j;
        }
        A[j] = t;
    }
}

void QuickSortT(vector<int>& A, int sx, int dx, int L) {
    if (dx -sx +1 > L) { // se la sezione è piccola, usiamo l'insertion sort
        insertionSort(A);
    }
    else { // altrimenti, usiamo il quicksort randomizzato
        int pivot = random(sx, dx);
        int rango = Distribuzione(A, sx, pivot, dx);
        QuickSortT(A, sx, rango - 1, L);
        QuickSortT(A, rango + 1, dx, L);
    }
}


void HybridSort(vector<int>& A, int sx, int dx, const int L) {
    int L = 10; // soglia per l'insertion sort
    QuickSortT(A, sx, dx, L);
    insertionSort(A);
    
}



int main() {
    using FuncPtr = void (*)(vector<int> &);
    const vector<string> tipi = {"casuale", "ordinato", "inverso"};

    const vector<FuncPtr> funzioni = {
        insertionSort,
        selectionSort,
        QuicksortDeterministico,
        QuicksortRandom,
        HybridSort
    };
    const vector<string> nomi = {
        "Insertion Sort",
        "Selection Sort",
        "Quicksort Deterministico",
        "Quicksort Randomizzato",
        "Hybrid Sort"
    };

    const vector<string> complessita = {
        "insertion sort quadratico al caso pessimo",
        "selection sort quadratico sempre         ",
        "quicksort quadratico al caso pessimo     ",
        "quicksort randomizzato con complessità attesa O(n log n)",
        "hybrid sort con quicksort e insertion sort"
    };


}

/*l insertion sort è molto efficace se l'array è già ordinato, ma molto male se è disordinato. per un ordinamento
 efficiente, si può prendere un quicksort con sezionamenti al massimo lunghi L, quando L è sufficientemente piccolo
 la sezione è quasi ordinata quindi si prende l'insertion sort per finire di ordinare la sezione */
