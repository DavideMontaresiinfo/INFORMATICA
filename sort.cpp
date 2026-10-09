#include<iostream>
#include<vector>

using namespace std;


//costo O(n-1 + somma da 0 a n-2 del costo del corpo del ciclo) quindi è O(n) + O(n-i) quindi O(n^2)

void selectSort(vector<int> A){
    for (int i=0; i<A.size();i++){
        auto minimo = A[i];
        auto indiceminimo = i;
        for (int j=i+1;j<A.size();j++){
           if (A[j]<minimo){
            minimo = A[j];
            indiceminimo = j;                


           } 



        }

        //manca lo scambio tra l ultimo elemento e l ultimo minimo trovato

void selectSort(vector<int>& A){ //la & serve a passare l indirizzo della cella di memoria in modo da non creare una copia dell array e risparmiare memoria
    for (int i=0; i<A.size();i++){
        auto minimo = A[i];
        auto indiceminimo = i;
        while (j<0 && A[j-1])



    }



}



int main(){





}