#include <iostream>
#include <vector>

using namespace std;

int segmax(vector<int> a){
    int maxseg=0;
    int somma=0;
    int n=a.size();

    for (auto i=0; i<n ; i++){
        // 
        somma+= a[i];

        if (somma>maxseg){
            maxseg=somma;
        }
        else if (somma<=0){
            somma=0;
        }

    }

return maxseg;
}


int main (){

vector<int> a= {4,-6,3,5,-2,1,-4,6,7,-5,-2,48,3,-5,6,7,-8,9,-10,5,6,-7,8,-9,10,11,12,13,-14,15,16,17};

cout << segmax(a) << endl;

}