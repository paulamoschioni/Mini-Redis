# Diário do Mini Redis

## 09/12/2026 - Etapa 1(loop de comandos com SET, GET e DEL em um unordered_map)
**Desafio técnico encontrado:**

-Optei por utilizar 'unordered_map' ao invés de 'map', pois o primeiro possui uma estrutura em formato de tabela hash, o que, como visto na matéria de AEDS 2, é vantajoso quanto a complexidade de busca O(1) enquanto o map possui uma estrutura de árvore rubio negra com O(log n) para buscas.



**Conceitos aprendidos:**

-> "banco.find(chave)": para buscar o valor que está na chave
-> "banco.end()": se o find não encontra, devolve um lugar depois do fim da hash
-> "it->first": chave
-> "it->second": valor
-> "banco.erase(chave)": retorna 1 se apagou e 0 se não apagou 