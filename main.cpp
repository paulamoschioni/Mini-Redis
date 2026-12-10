#include <iostream>
#include <unordered_map> 
#include <sstream>
#include <vector>
using namespace std;
unordered_map<string, string> banco;

int main(){ 
    string comando;


    while(comando != "QUIT"){
    cout << "> ";
    string buffer;
    getline(cin,buffer);
    stringstream ss(buffer);
    vector<string> partes;
    string palavra;
    while(ss >> palavra) {
        partes.push_back(palavra);
    }     

        
        if(partes.empty()){
            // linha vazia: o redis original não mostra nada
        }

        else if(partes[0] == "SET" || partes[0] == "Set" || partes[0] == "set"){
            //validando numeros de partes
            if(partes.size() != 3){
                cout << "(error) ERR wrong number of arguments for 'set' command" << endl;
            }
            else{
                banco[partes[1]] = partes[2];
                cout << "OK"<< endl;
            }
        }

        else if(partes[0] == "GET" || partes[0] == "Get" || partes[0] == "get"){
            if(partes.size() != 2){
                cout << "(error) ERR wrong number of arguments for 'get' command" << endl;
            }

            else{
                auto it = banco.find(partes[1]);
                if(it != banco.end()){
                    cout << "\"" + it->second + "\"" << endl;
                } else {
                    cout << "(nil)" << endl;
                }
            }
        }

        else if(partes[0] == "DEL" || partes[0] == "Del" || partes[0] == "del"){
            if(partes.size() != 2){
                   cout << "(error) ERR wrong number of arguments for 'del' command" << endl;
            } 
        
            else {
                    cout << "(Integer)" << banco.erase(partes[1]) << endl;
            } 
        }

        else if(partes[0] == "QUIT" || partes[0] == "Quit" || partes[0] == "quit"){
            comando = "QUIT";
            cout << "OK" << endl;
        }

        else{
            cout << "(error) err unknown command " + partes[0] << endl;
        }
 
    }        

    return 0;
}