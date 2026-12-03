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
