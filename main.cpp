#include <iostream>
#include <unordered_map> 
using namespace std;
unordered_map<string, string> banco;

int main(){
    string comando;

    cout << "> ";
    cin >> comando;        

    //roda enquanto tem comando != QUIT
    while(comando != "QUIT"){
        if(comando == "SET"){
            string chave, valor;
            cin >> chave;
            cin >> valor;
            banco[chave] = valor;
            
            cout << "OK"<< endl;
        }

        else if(comando == "GET"){
            string chave;
            cin >> chave;

            auto it = banco.find(chave);
            if(it != banco.end()){
                cout << "\"" + it->second + "\"" << endl;
            } else {
                cout << "(nil)" << endl;
            }
        }

        else if(comando == "DEL"){
            string chave;
            cin >> chave;

            if(banco.find(chave) != banco.end()){
                cout << "(Integer)" << banco.erase(chave) << endl;
            }
            else cout << "(Integer)" << endl;
        }


        cout << "> ";
        cin >> comando; 
    }     

    return 0;
}