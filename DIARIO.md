# Diário do Mini Redis
OBS:
 g++ -std=c++17 -Wall -o mini-redis main.cpp
 ./mini-redis.exe


 g++ -std=c++17 -Wall -o mini-redis main.cpp -lws2_32
 ./mini-redis.exe servidor

https://claude.ai/artifact/5czsRBeeoLR7f5fwmyjENU 
link para artefato sobre funcionamento do redis

## 09/12/2026 - Etapa 1(loop de comandos com SET, GET e DEL em um unordered_map)
**Decisões técnicas feitas:**

-Optei por utilizar 'unordered_map' ao invés de 'map', pois o primeiro possui uma estrutura em formato de tabela hash, o que, como visto na matéria de AEDS 2, é vantajoso quanto a complexidade de busca O(1) enquanto o map possui uma estrutura de árvore rubio negra com O(log n) para buscas.



**Conceitos aprendidos:**

-> "banco.find(chave)": para buscar o valor que está na chave
-> "banco.end()": se o find não encontra, devolve um lugar depois do fim da hash
-> "it->first": chave
-> "it->second": valor
-> "banco.erase(chave)": retorna 1 se apagou e 0 se não apagou 


## 10/12/2026 - Etapa 2(tratamento de erros)
**Decisões técnicas feitas:**

-> antes: era impossível lançar erro caso a pessoa, por exemplo, digitasse apenas SET e enter, ou apenas SET chave e enter... Então, foi preciso subtituir o "cin >> comando" por uma forma de leitura por strings seguida de uma transformação para vetor. Assim partes[0] = comando, partes[1] = chave, partes[2] = valor. 
-> o DEL não precisa de tratamento caso a chave digitada não exista, porque o (Integer) 0 ou 1 já diz se existia ou não.
(Integer)1     ← linha 90: apagou do banco
(Integer)0     ← linha 91: não estava no expira

**Conceitos aprendidos:**

-> "stringstream ss(linha)" : é como um cin, mas com fila de palavras da entrada vem de uma string.


## 10/12/2026 - Etapa 3(data de expiração)
**Decisões técnicas feitas:**

-> no GET, se a chave for encontrada no mapa expira e a chave tiver vencido, deve-se apagar dos dois mapas



**Conceitos aprendidos:**

-> "unordered_map<string, chrono::steady_clock::time_point> expira;": essa linha é responsável por criar um novo mapa que expira no momento em que ela vence 

-> "expira[partes[1]] = chrono::steady_clock::now() + chrono::seconds(segundos);": esse pedaço significa que é para guardar no mapa de expirações quando somar o momento de agora + os segundos recebidos


## 12/12/2026 - Etapa 4(persistência)
**Decisões técnicas feitas:**

-> Como o banco é na memória RAM, ao desligar o computador as infos são perdidas. Então nessa etapa, criarei um arquivo que salva as informações do banco.
-> O mais natural para mim, foi pensar no formato 
" Nome: Paula
  Cidade: BH .... ", 
mas o `>>` só para em espaço ou quebra de linha.
Ele leria a chave como `"nome:"` (com os dois-pontos), e o `GET nome` não acharia nada.
Sem espaço (`nome:Paula`) é pior: a linha inteira vira a chave e os pares ficam desencontrados.
-> Agora, com a data de vencimento, no arquivo vai ter uma coluna que diz respeito a isso. Ex:
nome Paula **0**.
-> O salvarBanco converte cronômetro → calendário (porque o calendário sobrevive ao PC desligado), e o carregarBanco converte calendário → cronômetro (porque o resto do programa trabalha com o cronômetro)


**Limitação:** valores com espaço (`Paula Silva`) não funcionariam nesse formato.
Por enquanto não é problema, porque o SET também não aceita.


**Conceitos aprendidos:**

-> " ofstream arq("dados.txt") + arq << x " : escrever em arquivo 
-> " ifstream arq("dados.txt") + arq >> x " : ler em arquivo
-> "steady_clock" : mostra quanto tempo tem que ligou o PC
-> "time(nullptr)": mostra o dia de acordo com uma data fixa (desde 1 de Janeiro de 1970)



## 13/12/2026 - Etapa 5( Listas: LPUSH, LPOP, LRANGE )
**Decisões técnicas feitas:**

-> se a pessoa digitasse na entrada "SET nome Paula    +  LPUSH nome x", a chave NOME estaria no banco e na lista, por isso, foi adicionada uma conferência para verificação dessa questão.
->Cada lista tem um tamanho diferente, então gravo o tamanho antes dos valores:

    t 3 c b a

Assim o carregar sabe exatamente quantos valores ler.
Usei um arquivo separado (`listas.txt`) pra não mudar o formato do `dados.txt`, que já funcionava.

**Conceitos aprendidos:**

-> LPUSH: coloca em uma lista os valores de uma mesma categoria e imprime o tamanho da lista
-> LRANGE: mostra de forma numerada a lista de uma chave 
-> LPOP: tira o item da frente da lista


## 15/12/2026 - Etapa 6 (Rede) - em andamento
**O que é rede:**

-> Rede é o jeito de dois programas (ou computadores) conversarem, mandando dados de um pro outro. Um lado pede (o **cliente**) e o outro responde (o **servidor**).
-> Na etapa 6, o mini Redis deixa de ouvir só o teclado e passa a ouvir **outros programas**: um cliente manda "SET nome Paula" pela rede, o servidor executa e devolve "OK". Dá pra fazer tudo dentro do meu notebook, sem internet.

**Decisões técnicas feitas:**

-> 6a (refatoração): antes, cada comando fazia o trabalho E o cout juntos. No servidor, a resposta tem que voltar pro cliente pela rede, e não aparecer na tela do servidor. Então criei a função `string executar(vector<string> partes)`, que **devolve** a resposta com `return` em vez de imprimir. Assim cada comando é escrito uma vez só e serve tanto pro teclado (cout) quanto pra rede (send). Não reescrevi nada: foi recortar o bloco de if/else do main, colar no executar e trocar cada cout por return.
-> O QUIT ficou fora do executar, no main, porque ele precisa encerrar o while, e uma função não consegue dar break num loop que está fora dela.
-> O executar precisa ficar **abaixo** do converteInteiro, porque no C++ uma função só enxerga as que foram escritas acima dela.
-> Bugs corrigidos durante a 6a:
   - SET com EX não apagava a lista (faltava o listas.erase).
   - A mensagem de erro do LPOP dizia 'lrange'.
   - LRANGE e LPOP numa chave de string respondiam "(empty array)" e "(nil)" em vez de WRONGTYPE, porque a checagem do banco vinha depois da do listas. Troquei a ordem dos if.
   - O for do LRANGE usava int i (warning); troquei por size_t.
-> 6b (próximo passo): separar o loop do teclado numa função `modoTeclado()` e criar uma `modoServidor()`. São duas "portas de entrada" para os comandos:
   - modo teclado: eu digito no mesmo terminal, o comando chega pelo getline e a resposta sai no cout.
   - modo servidor: outro programa (telnet, e depois o meu cliente.cpp) manda o comando pela rede, ele chega pelo recv e a resposta volta pelo send. A janela do servidor não recebe nada do teclado, só fica esperando conexão na porta 6379.
   - Mantive o modo teclado pra continuar tendo um jeito fácil de testar, sem precisar abrir dois terminais. Os dois usam o mesmo executar.

**Conceitos aprendidos:**

-> Cliente: quem pede. Servidor: quem atende e responde.
-> IP: identifica qual computador ("127.0.0.1" = este mesmo computador).
-> Porta: identifica qual programa dentro do computador (o Redis usa a 6379). É como prédio (IP) e apartamento (porta).
-> Socket: a "ponta" da conexão que o programa usa pra mandar e receber dados (o telefone).
-> TCP: as regras que garantem que os dados chegam inteiros e na ordem. Mas ele entrega um **fluxo de bytes**, não mensagens: um comando pode chegar grudado no outro ou picado. Por isso o fim de cada comando é marcado pelo "\n".
-> Roteiro do servidor: socket() (comprar o telefone) → bind() (ligar no ramal) → listen() (deixar pronto pra tocar) → accept() (atender) → recv()/send() (ouvir/falar) → close() (desligar).
-> No Windows, essas funções vêm da biblioteca Winsock (#include <winsock2.h>), que precisa do WSAStartup no começo e do -lws2_32 na hora de compilar.
-> "return" sai da função na hora: o que estiver depois dele não roda (por isso no DEL e no LPOP as limpezas vieram pra antes do return).
-> "to_string(n)": transforma número em string, porque o + de string não funciona com número.



## 10/12/2026 - Etapa 6(Redes)
**Decisões técnicas feitas:**

-> a função executar (por que existe e como foi feita), por que o QUIT ficou no main, os 4 bugs corrigidos e a ideia das duas "portas de entrada" (modoTeclado e modoServidor), incluindo o motivo de manter o modo teclado.
-> com "int main(int argc, char* argv[])" o programa, pela chamada no terminal escolhe modo teclado ou modo servidor. 
      .\mini-redis            → modo teclado
      .\mini-redis servidor   → modo servidor
-> para o servidor, o fluxo de comandos recebidos, ao invés de chegar como várias linhas, chega em caixinhas assim:
S E T   b   1 \r \n S E T   c   2 \r \n G E T   a \r \n
              ↑                    ↑               ↑
          fim do 1º            fim do 2º       fim do 3º

\r é como um lixo que deve ser descartado 
\n é o sinal de fim do comando


**Conceitos aprendidos:**

-> IP: endereço de um computador
-> porta: diz qual programa dentro do computador
-> socket: liga um programa a outro programa. Manda dados por ele com "send" e recebe com "recv"
-> TCP: regras que garantem que os dados cheguem inteiros e na ordem

-> socket() : cria a "ponte entre 2 programas"
-> bind() : prende ele numa porta
-> listen() : começa a aceitar conexões
-> accept() : espera e aceita um cliente 
-> recv()/send() : recebe/ manda dados
-> closesoket() : encerra a conexão
-> send(sock, mensagem.c_str(), mensagem.size(), 0) : envia uma mensagem para um servidor, o tamanho da mensagem e a quantidade de caractéres especiais
-> WSACleanup() : limpa WSA (Windows Socekts Api)


-> Fluxo da função "modoServidor":
   1- espera conexões
   2- recebe os dados aos pedaços, porque o TCP é um fluxo de bytes, quando um cliente conecta
   3- acumula numa string e executa cada comando 4- Antes de adicionar a rede, eu separei a lógica dos comandos numa função executar, pra usar a mesma lógica no teclado e na rede.
   ![fluxo do servidor](image.png)