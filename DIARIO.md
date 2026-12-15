# Diário do Mini Redis
OBS:
 g++ -std=c++17 -Wall -o mini-redis main.cpp
 ./mini-redis.exe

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
