<div align="center">

# 🗄️ Mini-Redis

**Um banco de dados chave-valor em memória, inspirado no Redis, construído do zero em C++.**

Servidor TCP próprio · Strings com expiração (TTL) · Listas · Persistência em disco · Respostas no estilo do `redis-cli`

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Windows](https://img.shields.io/badge/Windows-Winsock2-0078D6?style=for-the-badge&logo=windows&logoColor=white)
![TCP](https://img.shields.io/badge/Rede-TCP%20%2F%20porta%206379-DC382D?style=for-the-badge&logo=redis&logoColor=white)
![License](https://img.shields.io/badge/licen%C3%A7a-MIT-green?style=for-the-badge)

</div>

---

## 📌 Sobre o projeto

O **Mini-Redis** é uma reimplementação educacional do núcleo do [Redis](https://redis.io/): um banco de dados que guarda tudo na memória RAM e responde a comandos de texto. O objetivo foi entender, na prática, **como um banco de dados funciona por dentro**: estruturas de dados, tempo de expiração, gravação em disco e comunicação em rede via sockets.

Tudo foi escrito **sem bibliotecas externas**, apenas com a biblioteca padrão do C++ e a API de sockets do Windows (Winsock2). O projeto foi construído em **6 etapas incrementais**, cada uma documentada no [diário de desenvolvimento](DIARIO.md) com as decisões técnicas tomadas e os conceitos aprendidos.

```text
> SET nome Paula
OK
> GET nome
"Paula"
> SET sessao abc123 EX 30
OK
> LPUSH cidades bh
(integer) 1
> LPUSH cidades sp
(integer) 2
> LRANGE cidades 0 -1
1) "sp"
2) "bh"
> GET cidades
(error) WRONGTYPE Operation against a key holding the wrong kind of value
```

---

## ✨ Funcionalidades

| Recurso | Descrição |
|---|---|
|  **Strings** | `SET`, `GET` e `DEL` com busca em tempo médio **O(1)** |
|  **Expiração (TTL)** | `SET chave valor EX segundos`: a chave some sozinha depois do prazo |
|  **Listas** | `LPUSH`, `LPOP` e `LRANGE` sobre uma `deque` |
|  **Persistência** | Os dados sobrevivem ao desligamento do programa (e do PC), incluindo o tempo de expiração restante |
|  **Servidor TCP** | Escuta na porta **6379** (a mesma do Redis real) e atende clientes pela rede |
|  **Cliente próprio** | `cliente.cpp`, um cliente de linha de comando no estilo do `redis-cli` |
|  **Tratamento de erros** | Número errado de argumentos, sintaxe inválida, TTL não numérico, comando desconhecido e `WRONGTYPE` |
|  **Testes automatizados** | Teste de regressão por comparação de saída (*golden file*) em PowerShell |

---

## 🧾 Comandos suportados

| Comando | Exemplo | Resposta |
|---|---|---|
| `SET chave valor` | `SET nome Paula` | `OK` |
| `SET chave valor EX s` | `SET token xyz EX 60` | `OK` |
| `GET chave` | `GET nome` | `"Paula"` ou `(nil)` |
| `DEL chave` | `DEL nome` | `(integer) 1` se apagou, `(integer) 0` se não existia |
| `LPUSH chave valor` | `LPUSH fila a` | `(integer) <tamanho da lista>` |
| `LPOP chave` | `LPOP fila` | `"a"` ou `(nil)` |
| `LRANGE chave inicio fim` | `LRANGE fila 0 -1` | Lista numerada `1) "..."` ou `(empty array)` |
| `QUIT` | `QUIT` | Encerra a sessão do cliente |
| `SHUTDOWN` | `SHUTDOWN` | Salva os dados e desliga o servidor (modo servidor) |

> Os comandos aceitam maiúsculas, minúsculas ou só a inicial maiúscula (`SET`, `set`, `Set`).

---

## 🏗️ Arquitetura

O coração do projeto é a função `executar()`, que recebe um comando já quebrado em palavras e **devolve** a resposta como `string`, sem imprimir nada. Assim a mesma lógica atende duas "portas de entrada" diferentes:

```mermaid
flowchart LR
    T["⌨️ Modo teclado<br/>getline → cout"] --> E
    C["💻 cliente.cpp / telnet"] -- "TCP :6379" --> S["🌐 Modo servidor<br/>recv → send"]
    S --> E["⚙️ executar(partes)"]
    E --> B[("banco<br/>unordered_map&lt;string,string&gt;")]
    E --> X[("expira<br/>unordered_map&lt;string,time_point&gt;")]
    E --> L[("listas<br/>unordered_map&lt;string,deque&gt;")]
    B & X -. salvarBanco .-> D["📄 dados.txt"]
    L -. salvarListas .-> F["📄 listas.txt"]
```

### Ciclo de vida do servidor

![Fluxo do servidor](image.png)

1. **`WSAStartup` → `socket` → `bind` → `listen`**: prepara o servidor na porta 6379 (somente `127.0.0.1`).
2. **`accept`**: aguarda um cliente se conectar.
3. **`recv`**: o TCP entrega um *fluxo de bytes*, não mensagens. Um comando pode chegar picado ou grudado no próximo, então os pedaços são acumulados num buffer e recortados a cada `\n` (o `\r` do Windows é descartado).
4. **`executar` → `send`**: cada linha completa vira um comando, e a resposta volta ao cliente.
5. Quando o cliente sai, o servidor **salva os dados em disco** e volta a esperar o próximo cliente.

---

## 🚀 Como executar

**Pré-requisitos:** Windows + compilador `g++` com suporte a C++17 (ex.: [MinGW-w64](https://www.mingw-w64.org/)).

### 1. Compilar

```powershell
g++ -std=c++17 -Wall -o mini-redis main.cpp -lws2_32
g++ -std=c++17 -Wall -o cliente cliente.cpp -lws2_32
```

### 2a. Modo teclado (local, um terminal só)

```powershell
.\mini-redis
```

### 2b. Modo servidor + cliente (dois terminais)

```powershell
# Terminal 1: sobe o servidor na porta 6379
.\mini-redis servidor

# Terminal 2: conecta o cliente
.\cliente
```

```text
Conectado ao mini Redis!
> SET linguagem C++
OK
> GET linguagem
"C++"
> SHUTDOWN
OK
```

> Também é possível conectar com `telnet 127.0.0.1 6379`.

---

## 🧪 Testes

A pasta [`testes/`](testes/) contém um teste de regressão de ponta a ponta:

- [`entrada.txt`](testes/entrada.txt): roteiro com casos felizes e de erro (argumentos faltando, comando inexistente, `WRONGTYPE`, TTL inválido, lista esvaziada etc.)
- [`saida.txt`](testes/saida.txt): as respostas geradas pelo programa
- [`rodar.ps1`](testes/rodar.ps1): apaga os dados anteriores, "digita" a entrada no `mini-redis.exe` e compara a saída com o resultado esperado, apontando qualquer diferença

```powershell
cd testes
.\rodar.ps1
```

---

## 📁 Estrutura do projeto

```text
Mini-Redis/
├── main.cpp          # Banco de dados: comandos, persistência, modo teclado e servidor TCP
├── cliente.cpp       # Cliente TCP de linha de comando
├── DIARIO.md         # Diário de desenvolvimento: decisões e aprendizados de cada etapa
├── image.png         # Diagrama do fluxo do servidor
├── dados.txt         # Persistência das strings (gerado automaticamente)
├── listas.txt        # Persistência das listas (gerado automaticamente)
└── testes/
    ├── entrada.txt   # Roteiro de comandos de teste
    ├── saida.txt     # Saída gerada
    └── rodar.ps1     # Script de teste de regressão
```

---

## 🗺️ Etapas de desenvolvimento

| # | Etapa | O que foi construído |
|---|---|---|
| 1 | **Núcleo** | Loop de comandos com `SET`, `GET` e `DEL` em uma tabela hash |
| 2 | **Robustez** | Leitura por linha + `stringstream` para validar argumentos e devolver erros no padrão do Redis |
| 3 | **Expiração** | `SET ... EX` com `chrono::steady_clock` e remoção preguiçosa |
| 4 | **Persistência** | Gravação e leitura em arquivo, convertendo cronômetro ↔ timestamp Unix |
| 5 | **Listas** | `LPUSH`, `LPOP`, `LRANGE` com `deque` e verificação de tipo |
| 6 | **Rede** | Refatoração para `executar()`, servidor TCP com Winsock e cliente próprio |

---

## ⚠️ Limitações conhecidas e próximos passos

Por ser um projeto de estudo, alguns pontos foram simplificados de propósito:

- [ ] **Valores com espaço** (`"Paula Silva"`) ainda não são suportados, nem no parser nem no formato de arquivo
- [ ] **`LRANGE`** recebe `inicio` e `fim`, mas por enquanto sempre retorna a lista inteira
- [ ] **Um cliente por vez**: o servidor atende conexões em sequência; o próximo passo seria usar `select()` ou threads para atender vários ao mesmo tempo
- [ ] **Protocolo**: usa texto puro terminado em `\n`, e não o protocolo RESP do Redis
- [ ] **Portabilidade**: a camada de rede usa Winsock (Windows); uma versão com sockets POSIX rodaria em Linux/macOS
- [ ] Novos comandos: `EXISTS`, `TTL`, `RPUSH`, `INCR`, `KEYS`

---

## 📚 O que aprendi

- **Estruturas de dados na prática:** tabela hash vs. árvore balanceada, `deque` para inserção e remoção no início em O(1)
- **Tempo em sistemas:** diferença entre relógio monotônico (`steady_clock`) e relógio de parede (`time`), e por que isso importa para persistência
- **Redes:** cliente/servidor, IP e porta, sockets, o ciclo `socket → bind → listen → accept → recv/send → close`, e o fato de o TCP ser um **fluxo de bytes** que precisa de um delimitador de mensagem
- **Design de software:** separar a lógica (`executar`) da entrada/saída para reaproveitar código e facilitar testes
- **Testes de regressão** com arquivos de entrada e saída esperada

O raciocínio completo de cada etapa está no **[DIARIO.md](DIARIO.md)**.

---

## 👩‍💻 Autora

**Paula Moschioni**, estudante de Ciência da Computação

[![GitHub](https://img.shields.io/badge/GitHub-paulamoschioni-181717?style=flat-square&logo=github)](https://github.com/paulamoschioni)

---

<div align="center">

Distribuído sob a licença MIT. Veja [LICENSE](LICENSE) para mais detalhes.

</div>
