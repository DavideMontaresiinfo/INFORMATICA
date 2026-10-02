#include <iostream>
#include <vector>

using namespace std;

int somma(vector<int> a, int i, int j) {
    int risultato = 0 ;
    for (int k = i; k<=j; ++k){ //ciclo che parte da k = i e arriva a k = j incrementando k per i e j fissi

        risultato  += a[k];  //= risultato + a[k];
    }
    return risultato;
}

//posso scrivere una segmax2 osservando che somma(a,i,j+i) = somma (a,i,j) + a[j+1] 
//cioè per calcolare la somma di trer numeri posso usare la somma precedente di due cifre e così via arrivo a risparmiare un n 

int segmaxl(vector<int> a){ // molto cacca perchè somma su i fino a n-1 con somma j=i fino a n-1 con un costo totale di n**3
    int maxres = 0;
    int n = a.size();
    for (int i = 0; i<n; ++i){
        for(int j = i; j<n; ++j){
            //cout << "i= " << i << " j=" << j << endl;
           //cout << somma(a, i, j) << " " << endl;

           int s = somma (a,i,j); //questo è un altro ciclo for che fa la somma di tutti gli elementi da i a j
           if (s>maxres) 
            maxres = s;
           // maxi =i ;
            //maxj =j ;
        }
    }
    return maxres; //mirestituisce come risultato della fuzione maxref
}

//se al posto di int uso auto sceglie da solo il tipo di variabile.

int main(){
    vector<int> a = {4,-6,3,5,-2,1,-4,6,7,-5};
    //cout << somma(a,2,5) <<endl;
    cout << segmaxl(a) << endl; //deve dare 9 
    return 1;
}