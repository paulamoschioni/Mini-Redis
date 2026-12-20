#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

int main(){
    // 1. ligar a rede
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // 2. comprar o telefone
    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);

    // 3. o número pra onde ligar: 127.0.0.1, porta 6379
    sockaddr_in endereco;
    endereco.sin_family = AF_INET;
    endereco.sin_port = htons(6379);
    endereco.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    // 4. ligar (discar)
    if(connect(sock, (sockaddr*)&endereco, sizeof(endereco)) == SOCKET_ERROR){
        cout << "Nao consegui conectar. O servidor esta ligado?" << endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }
    cout << "Conectado ao mini Redis!" << endl;


    string linha;
    char pedaco[1024];

    while(true){
        cout << "> ";
        getline(cin, linha);
        if(linha.empty()){
            continue;                   // Enter sozinho: pergunta de novo
        }

        // mandar pro servidor, com \n no fim
        string mensagem = linha + "\n";
        send(sock, mensagem.c_str(), mensagem.size(), 0);

        // juntar os pedaços até a resposta terminar com \n
        string resposta = "";
        while(resposta.empty() || resposta.back() != '\n'){
            int n = recv(sock, pedaco, sizeof(pedaco), 0);
            if(n <= 0){
                cout << "O servidor desconectou." << endl;
                closesocket(sock);
                WSACleanup();
                return 1;
            }
            resposta += string(pedaco, n);
        }

        // mostrar (a resposta já tem o \n do fim)
        cout << resposta;

        if(linha == "QUIT" || linha == "quit" || linha == "SHUTDOWN" || linha == "shutdown"){
            break;
        }
    }

    // 5. desligar
    closesocket(sock);
    WSACleanup();
    return 0;
}