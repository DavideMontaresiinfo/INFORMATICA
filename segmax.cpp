#include <iostream>
#include <vector>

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

void printArray(vector<int> A){
    for (auto x : A){
        cout << x << "";
    }
    cout << endl;

}

int main(){

    vector<int> B = arraycasuale(-11, 10, 10);

    cout << SommaMassima1(B) << endl;
    
    return 0;

}