#include <iostream>
using namespace std;
int main(){
    char c = 'X';
    int i, j;
    for(i = 0; i < 3; i++){
        for(j = 0; j < 3; j++)
        {
            cout << c << " ";
        }
        cout << endl;
    }

    return 0;
}

