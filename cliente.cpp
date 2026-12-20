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

    // (a conversa entra aqui na parte 2)

    // 5. desligar
    closesocket(sock);
    WSACleanup();
    return 0;
}