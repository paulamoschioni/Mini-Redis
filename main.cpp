#include <iostream>
#include <unordered_map> 
#include <sstream>
#include <vector>
#include <chrono>
#include <fstream>
#include <ctime>
#include <deque>
using namespace std;
unordered_map<string, string> banco;
unordered_map<string, chrono::steady_clock::time_point> expira;
unordered_map<string, deque<string>> listas;

void salvarListas(){
    ofstream arq("listas.txt");

    for(auto par : listas){
        arq << par.first << " " << par.second.size();

        for(size_t i = 0; i < par.second.size(); i++){
            arq << " " << par.second[i]; 
        }

        arq << endl;                                 
    }
} 


void carregarListas(){
    ifstream arq("listas.txt");
    if(!arq.is_open()){
        return;
    }

    string chave;
    size_t n;
    while(arq >> chave >> n){                         
        for(size_t i = 0; i < n; i++){       
            string valor;
            arq >> valor;
            listas[chave].push_back(valor);          
        }
    }
}


void carregarBanco(){
    //le p arquivo se ele existir
    ifstream arq("dados.txt");
    if(!arq.is_open()){
        cout << "Arquivo não existe.";
        return;
    }

    string chave, valor;
    long long data;
    while(arq >> chave >> valor >> data){
        
        if(data == 0){
            banco[chave] = valor;
        }
        else{
            long long faltam = data - time(nullptr);
            if(faltam > 0){
                banco[chave] = valor;
                expira[chave] = chrono::steady_clock::now() + chrono::seconds(faltam);
            }
        }
    }

}


void salvarBanco(){
    ofstream arq("dados.txt");

    for(auto par : banco){
       long long data = 0;
        
        auto vencData = expira.find(par.first);
        if(vencData != expira.end()){
            long long faltam = chrono::duration_cast<chrono::seconds>(vencData->second - chrono::steady_clock::now()).count();
            data = time(nullptr) + faltam;
            }

            arq << par.first << " " << par.second << " " << data << endl;
    }
}

int converteInteiro(string s){
    int tam = s.length();
    int soma = 0;
    for(int i = 0; i < tam; i++){
         if(s[i] < '0' || s[i] > '9'){    // não é dígito
            return -1;                   
        }
        int digito = s[i] - '0';
        soma = soma * 10 + digito;
    }
    return soma;
}

int main(){ 
    string comando;

    carregarBanco();
    carregarListas();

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
            if(partes.size() != 3 && partes.size() != 5){
                cout << "(error) ERR wrong number of arguments for 'set' command" << endl;
            }
            else if(partes.size() == 5 && partes[3] != "EX"){
                cout << "(error) ERR syntax error" << endl;
            }
            else if(partes.size() == 3){
                banco[partes[1]] = partes[2];
                expira.erase(partes[1]);
                listas.erase(partes[1]); 
                cout << "OK" << endl;
            }
            else{
                int segundos = converteInteiro(partes[4]);
                if(segundos == -1){
                    cout << "(error) ERR value is not an integer or out of range" << endl;
                } else {
                    banco[partes[1]] = partes[2];
                    expira[partes[1]] = chrono::steady_clock::now() + chrono::seconds(segundos);
                    cout << "OK" << endl;    
                }
            }
        }

        else if(partes[0] == "GET" || partes[0] == "Get" || partes[0] == "get"){
            if(partes.size() != 2){
                cout << "(error) ERR wrong number of arguments for 'get' command" << endl;
            }
            else if(listas.count(partes[1]) == 1){
                cout << "(error) WRONGTYPE Operation against a key holding the wrong kind of value" << endl;
            }        
            else{
            //procura a chave no expira. Se achou e ja venceu, apaga nos 2 maps
            auto venc = expira.find(partes[1]);
            if(venc != expira.end() && chrono::steady_clock::now() > venc->second){
                banco.erase(partes[1]);
                expira.erase(partes[1]);
            }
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
                    cout << "(integer) " << banco.erase(partes[1]) + listas.erase(partes[1]) << endl;
                    expira.erase(partes[1]);
                } 
        }

        else if(partes[0] == "LPUSH" ||partes[0] == "Lpush" || partes[0] == "lpush" ){
            if(partes.size() != 3){
                cout << "(error) ERR wrong number of arguments for 'lpush' command" << endl;
            }
            else if(banco.count(partes[1]) == 1){                       // a chave está no banco?
                    cout << "(error) WRONGTYPE Operation against a key holding the wrong kind of value" << endl;
            }
            else{
                listas[partes[1]].push_front(partes[2]);
                cout << "(integer) " << listas[partes[1]].size() << endl; 
            }
        }

        else if(partes[0] == "LRANGE" ||partes[0] == "Lrange" || partes[0] == "lrange"){
            if(partes.size() != 4) {
                cout << "(error) ERR wrong number of arguments for 'lrange' command" << endl;
            }
            else{
                auto it = listas.find(partes[1]);
                if(it == listas.end()){
                    cout << "(empty array)" << endl;
                }
                else if(banco.count(partes[1]) == 1){                       // a chave está no banco?
                    cout << "(error) WRONGTYPE Operation against a key holding the wrong kind of value" << endl;
                }
                else{
                    for(int i = 0; i < it->second.size(); i++){
                        cout << i + 1 << ") \"" << it->second[i] << "\"" << endl;
                    }
                }
            }

        }

        else if(partes[0] == "LPOP" ||partes[0] == "Lpop" || partes[0] == "lpop"){
            if(partes.size() != 2){
                cout << "(error) ERR wrong number of arguments for 'lrange' command" << endl;
            }
            else{
                auto it = listas.find(partes[1]);
                if(it == listas.end()){
                    cout << "(nil)" << endl;
                }
                else if(banco.count(partes[1]) == 1){                       // a chave está no banco?
                    cout << "(error) WRONGTYPE Operation against a key holding the wrong kind of value" << endl;
                }
                else{       //lpop apaga o primeiro item
                    string primeiro = it->second.front();
                    it->second.pop_front();
                    cout << "\"" << primeiro << "\"" << endl;

                    if(it->second.size() == 0){
                        listas.erase(partes[1]);
                    }
                }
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

    salvarBanco();
    salvarListas();
    return 0;
}