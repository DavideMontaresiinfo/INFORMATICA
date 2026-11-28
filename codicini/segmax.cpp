#include <iostream>
#include <vector>
#include <string>
#include <random>


using namespace std;

int SommaMassima1(vector<int> B){
    auto max=0;
    auto n = B.size();
    for (auto i=0; i< n; i++){
        for (auto j =i; j<= n; ++j){
            auto somma = 0;
            for(auto k = i; k<=j ; ++k){
                somma += B[k];         

            }
            if(somma>max)
                max = somma;

        }

    } 

    return max;
}

int random(int a, int b){
    return a + rand() % (b-a+1); //restitusce numero causale fra a e b inclusi 

}

vector<int> arraycasuale(int n,int minVal= -100, int maxVal= 100 ){
    vector<int> A(n); //crea un vettore di n interi da riempire 
    for (auto i= 0; i < n; i++){
        A[i]=(random(minVal,maxVal));


    }

return A;
}

int random (int a, int b){
    static random_device rd; // ottieni un seme casuale / static 
    static mt19937 gen(rd()); // inizializza il generatore di numeri casuali
    uniform_int_distribution<int> dist(a, b); // distribuzione uniforme tra a e b
    return dist(gen);
}





void printArray(vector<int> A){
    for (auto x : A){
        cout << x << "";
    }
    cout << endl;

}

int main(){
    constexpr auto N = 10;
    vector<int> A = generaArrayCasuale(N, -100, 100);
    A[0] = 1 ;
    A[N-1] = -1;
    return 0;

}