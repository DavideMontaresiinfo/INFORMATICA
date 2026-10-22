#include <iostream>
#include <vector>
using namespace std;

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
    auto vector<long> F(n+1);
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


int Distribuzione(vector<int>& A, int sx, int px, int dx) {//mi occupo solo dell posizioni che vano da sx a dx
   swap(A[px], A[dx]); // spostiamo il pivot alla fine dell'array non serve se px=dx
    int i = sx; // indice del più piccolo elemento
    int j = dx -1;
    while (i < j && A[i]< A[dx]) i++;// finché l'elemento corrente è minore del pivot
     // spostiamo l'indice del più piccolo elemento a destra
    while (i < j && A[j] > A[dx]) j--; // finché l'elemento corrente è maggiore del pivot
    if (i < j) {
        swap(A[i], A[j]); // scambiamo gli elementi
        i++;
        j--;
    }
    
}

void Quicksort(vector<int>& A, int sx, int dx) {
    if (sx < dx) {
        int pivot = dx; // scegliamo l'ultimo elemento come pivot
        int rango = Distribuzione(A, sx, pivot, dx); // indice del più piccolo elemento
        Quicksort(A, sx, rango - 1); // ordiniamo la parte sinistra
        Quicksort(A, rango + 1, dx); // ordiniamo la parte
    }
}