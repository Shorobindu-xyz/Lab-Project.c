#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_SPINS 20
#define LAST_WINS 5

char symbols[] = {'A', 'B', 'C', 'D', '7'};

char players[MAX_PLAYERS][30];
int front = 0, rear = 0, totalPlayers = 0;

int balance = 100;
int history[MAX_SPINS];
int spinTotal = 0;

int lastWins[LAST_WINS];
int top = -1;

void addPlayer(char name[]) {
    if (totalPlayers == MAX_PLAYERS) {
        printf("Queue is full.\n");
        return;
    }

    snprintf(players[rear], 30, "%s", name);
    rear = (rear + 1) % MAX_PLAYERS;
    totalPlayers++;

    printf("%s joined the queue.\n", name);
}

int getPlayer(char name[]) {
    if (totalPlayers == 0) {
        return 0;
    }

    snprintf(name, 30, "%s", players[front]);
    front = (front + 1) % MAX_PLAYERS;
    totalPlayers--;

    return 1;
}

void showQueue() {
    if (totalPlayers == 0) {
        printf("Queue is empty.\n");
        return;
    }

    printf("\nQueue:\n");

    for (int i = 0; i < totalPlayers; i++) {
        int position = (front + i) % MAX_PLAYERS;
        printf("%d. %s\n", i + 1, players[position]);
    }
}

void saveLastWin(int amount) {
    if (top == LAST_WINS - 1) {
        for (int i = 0; i < LAST_WINS - 1; i++) {
            lastWins[i] = lastWins[i + 1];
        }
        top--;
    }

    lastWins[++top] = amount;
}

void showLastWins() {
    if (top == -1) {
        printf("No spins yet.\n");
        return;
    }

    printf("\nLast five spins:\n");

    for (int i = top; i >= 0; i--) {
        printf("Won: %d\n", lastWins[i]);
    }
}

void spin(char name[]) {
    if (balance < 10) {
        printf("Not enough balance.\n");
        return;
    }

    balance -= 10;

    char a = symbols[rand() % 5];
    char b = symbols[rand() % 5];
    char c = symbols[rand() % 5];

    int won = 0;

    printf("\n%s: [ %c | %c | %c ]\n", name, a, b, c);

    if (a == b && b == c) {
        won = (a == '7') ? 200 : 50;
        printf("Jackpot!\n");
    } else if (a == b || b == c || a == c) {
        won = 15;
        printf("Small win!\n");
    } else {
        printf("No win.\n");
    }

    balance += won;
    printf("Won: %d | Balance: %d\n", won, balance);

    if (spinTotal < MAX_SPINS) {
        history[spinTotal++] = won;
    }

    saveLastWin(won);
}

void play() {
    char name[30];

    if (!getPlayer(name)) {
        printf("No players in queue.\n");
        return;
    }

    spin(name);
    addPlayer(name);
}

void showTopWins() {
    int sorted[MAX_SPINS];

    if (spinTotal == 0) {
        printf("No spins yet.\n");
        return;
    }

    for (int i = 0; i < spinTotal; i++) {
        sorted[i] = history[i];
    }

    for (int i = 0; i < spinTotal - 1; i++) {
        for (int j = 0; j < spinTotal - i - 1; j++) {
            if (sorted[j] < sorted[j + 1]) {
                int temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    printf("\nTop wins:\n");

    int limit = spinTotal < 3 ? spinTotal : 3;

    for (int i = 0; i < limit; i++) {
        printf("%d. Won: %d\n", i + 1, sorted[i]);
    }
}

int main() {
    int choice;
    char name[30];

    srand(time(NULL));

    do {
        printf("\n===== SLOT MACHINE =====\n");
        printf("1. Add player\n");
        printf("2. Show queue\n");
        printf("3. Play turn\n");
        printf("4. Show balance\n");
        printf("5. Show last wins\n");
        printf("6. Show top wins\n");
        printf("7. Exit\n");
        printf("Choice: ");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Player name: ");
                scanf("%29s", name);
                addPlayer(name);
                break;

            case 2:
                showQueue();
                break;

            case 3:
                play();
                break;

            case 4:
                printf("Balance: %d\n", balance);
                break;

            case 5:
                showLastWins();
                break;

            case 6:
                showTopWins();
                break;

            case 7:
                printf("Thanks for playing!\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 7);

    return 0;
}
