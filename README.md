# ♠️ Blackjack --- Jogo de Cartas em C++

```{=html}
<p align="center">
```
`<strong>`{=html}Projeto acadêmico desenvolvido com apoio do
ChatGPT`</strong>`{=html}`<br>`{=html} Programação em C++ • Aplicação de
terminal • C++17
```{=html}
</p>
```
```{=html}
<p align="center">
```
`<img src="https://img.shields.io/badge/C%2B%2B-17-blue?logo=c%2B%2B" alt="C++17">`{=html}
`<img src="https://img.shields.io/badge/Status-Concluído-success" alt="Status">`{=html}
`<img src="https://img.shields.io/badge/Projeto-Acadêmico-purple" alt="Projeto acadêmico">`{=html}
```{=html}
</p>
```

------------------------------------------------------------------------

## 📌 Sobre o projeto

Este projeto consiste em uma versão de terminal do **Blackjack**, também
conhecido como 21. O jogador disputa contra o computador (dealer) e
tenta chegar o mais próximo possível de 21 pontos, sem ultrapassar esse
valor.

A proposta é aplicar conceitos importantes de C++, como:

-   Estruturas (`struct`) para representar cartas e participantes.
-   Vetores (`vector`) para armazenar as cartas.
-   Funções para separar as responsabilidades do programa.
-   Laços de repetição e estruturas condicionais para controlar a
    partida.
-   Geração de números aleatórios para embaralhar o baralho.
-   Tratamento de entradas inválidas.
-   Organização do código em funções menores e reutilizáveis.

O desenvolvimento foi pensado para um nível **intermediário de
programação**, priorizando clareza, organização e facilidade de
manutenção.

## 🎯 Objetivo

Criar um jogo funcional em que o usuário possa:

1.  Iniciar uma partida.
2.  Receber duas cartas.
3.  Escolher entre comprar outra carta (*Hit*) ou parar (*Stand*).
4.  Acompanhar a pontuação da própria mão.
5.  Ver o dealer jogar seguindo as regras básicas.
6.  Conferir o resultado e iniciar uma nova rodada.

## 🕹️ Regras implementadas

-   As cartas de 2 a 10 valem seu próprio número.
-   Valete, dama e rei valem 10 pontos.
-   O ás vale 11 pontos, mas passa a valer 1 quando necessário para
    evitar que a mão ultrapasse 21.
-   O jogador perde se ultrapassar 21 pontos (*bust*).
-   O dealer compra cartas enquanto sua pontuação for menor que 17.
-   Se ninguém ultrapassar 21, vence quem tiver a maior pontuação.
-   Em caso de pontuações iguais, ocorre um empate (*push*).

> **Observação:** esta é uma versão simplificada para fins didáticos.
> Ela não implementa apostas, divisão de mãos (*split*), seguro ou todas
> as regras de cassinos.

------------------------------------------------------------------------

## 🧰 Tecnologias e requisitos

  -----------------------------------------------------------------------
  Item                                Utilização
  ----------------------------------- -----------------------------------
  Linguagem                           C++

  Padrão                              C++17

  Biblioteca padrão                   `iostream`, `vector`, `string`,
                                      `algorithm`, `random`, `limits`

  Execução                            Terminal / Console

  Compilador                          g++, MinGW ou equivalente com
                                      suporte a C++17
  -----------------------------------------------------------------------

## 🚀 Como executar

### 1. Salve o código

Crie um arquivo chamado `main.cpp` e copie o código disponível na seção
[Código-fonte](#-código-fonte).

### 2. Compile

Com o compilador g++ instalado, execute:

``` bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o blackjack
```

### 3. Execute

No Linux ou macOS:

``` bash
./blackjack
```

No Windows (Prompt de Comando ou PowerShell):

``` powershell
.\blackjack.exe
```

------------------------------------------------------------------------

## 🧠 Organização da solução

O programa foi dividido em pequenas funções para facilitar a leitura e
evitar concentrar toda a lógica dentro de `main()`.

  -----------------------------------------------------------------------
  Função / estrutura                  Responsabilidade
  ----------------------------------- -----------------------------------
  `Card`                              Armazena o valor e o naipe de uma
                                      carta.

  `createDeck()`                      Cria as 52 cartas do baralho.

  `shuffleDeck()`                     Embaralha as cartas.

  `drawCard()`                        Retira uma carta do baralho.

  `calculateScore()`                  Calcula a pontuação considerando a
                                      regra flexível do ás.

  `showHand()`                        Exibe as cartas de um participante.

  `dealerTurn()`                      Executa a jogada automática do
                                      dealer.

  `playRound()`                       Controla uma rodada completa.

  `readChoice()`                      Lê e valida a opção digitada pelo
                                      jogador.

  `main()`                            Exibe o menu e permite jogar
                                      novamente.
  -----------------------------------------------------------------------

### Decisão importante: cálculo do ás

O ás pode valer 11 ou 1. Para resolver isso sem criar várias condições
espalhadas pelo programa, a função `calculateScore()` inicialmente
considera todos os ases como 11. Se a pontuação ultrapassar 21, ela
reduz o valor de um ás em 10 pontos (de 11 para 1), repetindo o processo
enquanto for necessário.

Essa abordagem deixa a regra concentrada em um único lugar e torna o
cálculo mais fácil de testar.

------------------------------------------------------------------------

## 💻 Código-fonte

Crie o arquivo `main.cpp` com o conteúdo abaixo:

``` cpp
#include <algorithm>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <vector>

using namespace std;

// Representa uma carta do baralho.
struct Card {
    string value;
    string suit;
};

// Cria um gerador aleatório reutilizável.
mt19937& randomGenerator() {
    static random_device rd;
    static mt19937 generator(rd());
    return generator;
}

// Retorna o valor numérico de uma carta.
int getCardValue(const Card& card) {
    if (card.value == "A") {
        return 11;
    }

    if (card.value == "J" || card.value == "Q" ||
        card.value == "K") {
        return 10;
    }

    return stoi(card.value);
}

// Monta um baralho padrão com 52 cartas.
vector<Card> createDeck() {
    const vector<string> values = {
        "A", "2", "3", "4", "5", "6", "7",
        "8", "9", "10", "J", "Q", "K"
    };

    const vector<string> suits = {
        "Copas", "Ouros", "Paus", "Espadas"
    };

    vector<Card> deck;

    for (const string& suit : suits) {
        for (const string& value : values) {
            deck.push_back({value, suit});
        }
    }

    return deck;
}

// Embaralha as cartas usando a biblioteca <random>.
void shuffleDeck(vector<Card>& deck) {
    shuffle(deck.begin(), deck.end(), randomGenerator());
}

// Compra uma carta e a remove do baralho.
Card drawCard(vector<Card>& deck) {
    Card card = deck.back();
    deck.pop_back();
    return card;
}

// Calcula a pontuação, ajustando o ás de 11 para 1 quando necessário.
int calculateScore(const vector<Card>& hand) {
    int score = 0;
    int aces = 0;

    for (const Card& card : hand) {
        score += getCardValue(card);

        if (card.value == "A") {
            aces++;
        }
    }

    // Cada ajuste reduz a pontuação em 10 pontos.
    while (score > 21 && aces > 0) {
        score -= 10;
        aces--;
    }

    return score;
}

// Exibe as cartas e a pontuação de uma mão.
void showHand(const string& owner, const vector<Card>& hand) {
    cout << "\n" << owner << ": ";

    for (const Card& card : hand) {
        cout << "[" << card.value << " de " << card.suit << "] ";
    }

    cout << "\nPontuacao: " << calculateScore(hand) << "\n";
}

// Lê uma opção do usuário e evita que entradas inválidas
// deixem o fluxo do programa em um estado incorreto.
char readChoice() {
    char choice;

    while (true) {
        cout << "\nDeseja comprar uma carta (C) ou parar (P)? ";
        cin >> choice;

        // Descarta caracteres restantes na linha.
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada invalida. Tente novamente.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 'C' || choice == 'c' ||
            choice == 'P' || choice == 'p') {
            return choice;
        }

        cout << "Opcao invalida. Digite C ou P.\n";
    }
}

// O dealer compra cartas até atingir pelo menos 17 pontos.
void dealerTurn(vector<Card>& dealerHand, vector<Card>& deck) {
    cout << "\n--- Vez do dealer ---\n";

    while (calculateScore(dealerHand) < 17 && !deck.empty()) {
        Card newCard = drawCard(deck);
        dealerHand.push_back(newCard);

        cout << "Dealer comprou: "
             << newCard.value << " de " << newCard.suit << "\n";
    }

    showHand("Dealer", dealerHand);
}

// Executa uma rodada completa de Blackjack.
void playRound() {
    vector<Card> deck = createDeck();
    shuffleDeck(deck);

    vector<Card> playerHand;
    vector<Card> dealerHand;

    // Distribuição inicial: duas cartas para cada participante.
    playerHand.push_back(drawCard(deck));
    dealerHand.push_back(drawCard(deck));
    playerHand.push_back(drawCard(deck));
    dealerHand.push_back(drawCard(deck));

    cout << "\n========== NOVA RODADA ==========\n";

    showHand("Sua mao", playerHand);

    // A segunda carta do dealer fica oculta durante a jogada do jogador.
    cout << "\nDealer: [" << dealerHand[0].value
         << " de " << dealerHand[0].suit
         << "] [carta oculta]\n";

    // Turno do jogador.
    while (calculateScore(playerHand) < 21) {
        char choice = readChoice();

        if (choice == 'P' || choice == 'p') {
            break;
        }

        Card newCard = drawCard(deck);
        playerHand.push_back(newCard);

        cout << "\nVoce comprou: " << newCard.value
             << " de " << newCard.suit << "\n";

        showHand("Sua mao", playerHand);
    }

    int playerScore = calculateScore(playerHand);

    // Se o jogador estourou, o dealer não precisa jogar.
    if (playerScore > 21) {
        cout << "\nVoce ultrapassou 21 pontos. Fim de rodada!\n";
        showHand("Dealer", dealerHand);
        cout << "\nResultado: voce perdeu.\n";
        return;
    }

    // Turno do dealer.
    dealerTurn(dealerHand, deck);

    int dealerScore = calculateScore(dealerHand);

    cout << "\n========== RESULTADO ==========\n";

    if (dealerScore > 21) {
        cout << "O dealer ultrapassou 21. Voce venceu!\n";
    } else if (playerScore > dealerScore) {
        cout << "Parabens! Voce venceu!\n";
    } else if (playerScore < dealerScore) {
        cout << "O dealer venceu. Tente novamente!\n";
    } else {
        cout << "Empate! Ninguem venceu esta rodada.\n";
    }

    cout << "Sua pontuacao: " << playerScore << "\n";
    cout << "Pontuacao do dealer: " << dealerScore << "\n";
}

// Ponto de entrada do programa.
int main() {
    char playAgain;

    cout << "=====================================\n";
    cout << "          BLACKJACK - 21             \n";
    cout << "=====================================\n";
    cout << "Chegue o mais perto possivel de 21!\n";

    do {
        playRound();

        cout << "\nDeseja jogar novamente? (S/N): ";
        cin >> playAgain;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

    } while (playAgain == 'S' || playAgain == 's');

    cout << "\nObrigado por jogar! Ate a proxima.\n";

    return 0;
}
```

------------------------------------------------------------------------

## 🔍 Exemplo de execução

A saída pode variar porque as cartas são embaralhadas aleatoriamente. Um
exemplo de interação seria:

``` text
=====================================
          BLACKJACK - 21
=====================================
Chegue o mais perto possivel de 21!

========== NOVA RODADA ==========

Sua mao: [10 de Copas] [7 de Paus]
Pontuacao: 17

Dealer: [8 de Ouros] [carta oculta]

Deseja comprar uma carta (C) ou parar (P)? P

--- Vez do dealer ---

Dealer comprou: 9 de Espadas

Dealer: [8 de Ouros] [6 de Copas] [9 de Espadas]
Pontuacao: 23

========== RESULTADO ==========
O dealer ultrapassou 21. Voce venceu!
Sua pontuacao: 17
Pontuacao do dealer: 23

Deseja jogar novamente? (S/N): N

Obrigado por jogar! Ate a proxima.
```

## 📚 Conceitos de programação aplicados

### 1. Estruturas (`struct`)

A estrutura `Card` agrupa duas informações relacionadas: o valor e o
naipe da carta. Isso evita trabalhar com dados separados e facilita a
manipulação do baralho.

### 2. Vetores (`vector`)

O `vector<Card>` armazena as cartas do baralho e as mãos dos
participantes. Diferentemente de um array de tamanho fixo, o vetor
permite remover cartas conforme elas são compradas.

### 3. Referências

Algumas funções recebem vetores por referência, como
`shuffleDeck(vector<Card>& deck)`. Assim, a função altera o próprio
vetor original, sem precisar criar uma cópia.

Já `const vector<Card>&` permite consultar os dados sem copiá-los e sem
permitir alterações acidentais.

### 4. Funções

A lógica foi separada por responsabilidade. Por exemplo,
`calculateScore()` cuida apenas da pontuação, enquanto `dealerTurn()`
controla a jogada do dealer. Essa divisão deixa o código mais organizado
e facilita futuras melhorias.

### 5. Biblioteca `<random>`

O embaralhamento utiliza `mt19937` e `shuffle()`, recursos da biblioteca
padrão do C++. Isso evita depender de uma implementação manual de
embaralhamento.

### 6. Validação de entrada

A função `readChoice()` verifica se o usuário digitou uma opção aceita.
Quando ocorre uma falha de leitura, o estado de `cin` é corrigido com
`clear()` e o restante da linha é descartado com `ignore()`.

------------------------------------------------------------------------

## 🧪 Possíveis melhorias futuras

O projeto pode evoluir com novas funcionalidades:

-   [ ] Criar um sistema de fichas e apostas.
-   [ ] Implementar a opção de dobrar a aposta (*Double Down*).
-   [ ] Implementar divisão de mãos (*Split*).
-   [ ] Criar um placar de vitórias, derrotas e empates.
-   [ ] Adicionar níveis de dificuldade para o dealer.
-   [ ] Separar o projeto em arquivos `.h` e `.cpp`.
-   [ ] Criar testes automatizados para o cálculo de pontuação.
-   [ ] Desenvolver uma interface gráfica.

## 📝 Considerações finais

O desenvolvimento deste jogo foi uma oportunidade de praticar a
construção de uma aplicação em C++ com regras, fluxo de execução e
interação com o usuário.

Mais do que implementar o funcionamento do Blackjack, o foco foi
organizar o código em funções, representar os elementos do jogo com
estruturas e utilizar recursos da biblioteca padrão para resolver
problemas comuns, como o embaralhamento e o cálculo da pontuação.

O ChatGPT foi utilizado como ferramenta de apoio durante o planejamento,
estruturação e desenvolvimento da solução. O código deve ser revisado,
compilado e testado pelo estudante para garantir o entendimento de cada
parte da implementação.

------------------------------------------------------------------------

```{=html}
<p align="center">
```
Desenvolvido para fins acadêmicos e de aprendizado em C++.
```{=html}
</p>
```
