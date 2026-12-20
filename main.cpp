#include <iostream>
#include <unordered_map>
#include <sstream>
#include <vector>
#include <chrono>
#include <fstream>
#include <ctime>
#include <deque>
#include <winsock2.h>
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

string executar(vector<string> partes) {
    if(partes.empty()){
        return "";
    }

    else if(partes[0] == "SET" || partes[0] == "Set" || partes[0] == "set"){
        if(partes.size() != 3 && partes.size() != 5){
            return "(error) ERR wrong number of arguments for 'set' command";
        }
        else if(partes.size() == 5 && partes[3] != "EX"){
            return "(error) ERR syntax error";
        }
        else if(partes.size() == 3){
            banco[partes[1]] = partes[2];
            expira.erase(partes[1]);
            listas.erase(partes[1]);
            return "OK";
        }
        else{
            int segundos = converteInteiro(partes[4]);
            if(segundos == -1){
                return "(error) ERR value is not an integer or out of range";
            } else {
                banco[partes[1]] = partes[2];
                expira[partes[1]] = chrono::steady_clock::now() + chrono::seconds(segundos);
                listas.erase(partes[1]);                    // bug 1 corrigido
                return "OK";
            }
        }
    }

    else if(partes[0] == "GET" || partes[0] == "Get" || partes[0] == "get"){
        if(partes.size() != 2){
            return "(error) ERR wrong number of arguments for 'get' command";
        }
        else if(listas.count(partes[1]) == 1){
            return "(error) WRONGTYPE Operation against a key holding the wrong kind of value";
        }
        else{
            auto venc = expira.find(partes[1]);
            if(venc != expira.end() && chrono::steady_clock::now() > venc->second){
                banco.erase(partes[1]);
                expira.erase(partes[1]);
            }
            auto it = banco.find(partes[1]);
            if(it != banco.end()){
                return "\"" + it->second + "\"";
            } else {
                return "(nil)";
            }
        }
    }

    else if(partes[0] == "DEL" || partes[0] == "Del" || partes[0] == "del"){
        if(partes.size() != 2){
            return "(error) ERR wrong number of arguments for 'del' command";
        }
        else {
            size_t apagados = banco.erase(partes[1]) + listas.erase(partes[1]);
            expira.erase(partes[1]);                       
            return "(integer) " + to_string(apagados);
        }
    }

    else if(partes[0] == "LPUSH" || partes[0] == "Lpush" || partes[0] == "lpush"){
        if(partes.size() != 3){
            return "(error) ERR wrong number of arguments for 'lpush' command";
        }
        else if(banco.count(partes[1]) == 1){             
            return "(error) WRONGTYPE Operation against a key holding the wrong kind of value";
        }
        else{
            listas[partes[1]].push_front(partes[2]);
            return "(integer) " + to_string(listas[partes[1]].size());
        }
    }

    else if(partes[0] == "LRANGE" || partes[0] == "Lrange" || partes[0] == "lrange"){
        if(partes.size() != 4) {
            return "(error) ERR wrong number of arguments for 'lrange' command";
        }
        else if(banco.count(partes[1]) == 1){
            return "(error) WRONGTYPE Operation against a key holding the wrong kind of value";
        }
        else{
            auto it = listas.find(partes[1]);
            if(it == listas.end()){
                return "(empty array)";
            }
            else{
                string resposta = "";
                for(size_t i = 0; i < it->second.size(); i++){  
                    if(i > 0){
                        resposta += "\n";                
                    }
                    resposta += to_string(i + 1) + ") \"" + it->second[i] + "\"";
                }
                return resposta;
            }
        }
    }

    else if(partes[0] == "LPOP" || partes[0] == "Lpop" || partes[0] == "lpop"){
        if(partes.size() != 2){
            return "(error) ERR wrong number of arguments for 'lpop' command";   
        }
        else if(banco.count(partes[1]) == 1){             
            return "(error) WRONGTYPE Operation against a key holding the wrong kind of value";
        }
        else{
            auto it = listas.find(partes[1]);
            if(it == listas.end()){
                return "(nil)";
            }
            else{       //lpop apaga o primeiro item
                string primeiro = it->second.front();
                it->second.pop_front();

                if(it->second.size() == 0){                 
                    listas.erase(partes[1]);
                }
                return "\"" + primeiro + "\"";
            }
        }
    }

    else{
        return "(error) err unknown command " + partes[0];
    }
}


//essa funcao le
void modoTeclado(){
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
        else if(partes[0] == "QUIT" || partes[0] == "Quit" || partes[0] == "quit"){
            comando = "QUIT";
            cout << "OK" << endl;
        }
        else{
            cout << executar(partes) << endl;
        }
    }

}


void modoServidor(){
    // ligar ao winsock
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    //socket() conexao
    SOCKET servidor = socket(AF_INET, SOCK_STREAM, 0);  
    cout << "Telefone criado! Numero: " << servidor << endl;

    //bind()    
    sockaddr_in endereco;
    endereco.sin_family = AF_INET;
    endereco.sin_port = htons(6379);
    endereco.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    bind(servidor, (sockaddr*)&endereco, sizeof(endereco));
    cout << "Modo servidor!" << endl;
    
    //listen() 
    listen(servidor, 1);
    cout << "Servidor ouvindo na porta 6379..." << endl;
    bool ligado = true;                         
    while(ligado){

    //accept() cliente conecta
    SOCKET cliente = accept(servidor, nullptr, nullptr);
    cout << "Cliente conectou!" << endl;

     //recv() ouvir o cliente
    char pedaco[1024];          //guarda as letras que chegaram
    string acumulado = ""; 

    bool conectado = true;      
    while(conectado){   
        int n = recv(cliente, pedaco, sizeof(pedaco), 0);       //quantas letras chegaram

        if(n <= 0){     //sem opcoes especiais
            cout << "Cliente desconectou." << endl;
            break;
        }


        acumulado += string(pedaco, n);
        size_t pos = acumulado.find('\n');      // procura um Enter
        while(conectado && pos != string::npos){            // enquanto achar um Enter...
            string linha = acumulado.substr(0, pos);   // recorta do começo até o Enter
            acumulado.erase(0, pos + 1);               // apaga do caderninho o que já recortou

            if(!linha.empty() && linha.back() == '\r'){
                linha.pop_back();                      // tira o \r que o Windows coloca
            }

            stringstream ss(linha);
            vector<string> partes;
            string palavra;
            while(ss >> palavra){
                partes.push_back(palavra);
            }

            if(!partes.empty()){
                string resposta;

                if(partes[0] == "QUIT" || partes[0] == "Quit" || partes[0] == "quit"){
                    resposta = "OK";
                    conectado = false;
                }
                else if(partes[0] == "SHUTDOWN" || partes[0] == "Shutdown" || partes[0] == "shutdown"){   //desliga servidor e  a conversa com o cliente
                    resposta = "OK";
                    conectado = false;
                    ligado = false;
                }
                else{
                    resposta = executar(partes);
                }

    resposta += "\n";
    send(cliente, resposta.c_str(), resposta.size(), 0);
    }

            pos = acumulado.find('\n');       
        }
    
    }

    closesocket(cliente);   // desliga a ligação com esse cliente
    salvarBanco();
    salvarListas();
    cout << "Dados salvos. Esperando o proximo cliente..." << endl;
    }    

    closesocket(servidor);
    WSACleanup();
}              


int main(int numArgs, char* args[]){        //numArgs = numero de argumentos no terminal 
                                            // args = string com comando digitado pelo terminal   

    carregarBanco();
    carregarListas();

    if(numArgs > 1 && (string(args[1]) == "servidor" || string(args[1]) == "Servidor" || string(args[1]) == "SERVIDOR")){
        modoServidor();
    }
    else{
        modoTeclado();
    }


    salvarBanco();
    salvarListas();
    return 0;
}
