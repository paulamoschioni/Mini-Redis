#include <iostream>
using namespace std;


int main(){
    string comando;

    cout << "> ";
    cin >> comando;        

    //roda enquanto tem comando != QUIT
    while(comando != "QUIT"){
        cout << comando << endl;

        cout << "> ";
        cin >> comando; 
    }     
    
    return 0;
}