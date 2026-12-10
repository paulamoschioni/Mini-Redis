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





**Conceitos aprendidos:**

-> "stringstream ss(linha)" : é como um cin, mas com fila de palavras da entrada vem de uma string.
