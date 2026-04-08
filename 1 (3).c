//============================================================================
// Zadanie 4_01
// 
//  Stosy i Kolejki
//
//  WCY23KY3S1   Dmytro Stefko
//============================================================================

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Funkcja tworzaca nowy wezel stosu
Stos* createNode(char data) {
    Stos* node = (Stos*)malloc(sizeof(Stos));
    node->data = data;
    node->next = NULL;
    return node;
}

// Struktura stosu z wykorzystaniem wskaznikow
typedef struct Stos {
    char data;
    struct Stos *next;
} Stos;

// Funkcja sprawdzania czy stos jest pusty
int pusty(Stos* top) {
    return top == NULL;
}


// Funkcja usuwania elementu ze stosu
char usun(Stos** top) {
    if (pusty(*top)) {
        return '\0';
    }
    Stos* temp = *top;
    char usuniety = temp->data;
    *top = (*top)->next;
    free(temp);
    return usuniety;
}


// Funkcja dodania elementu na stos
void dod(Stos** top, char data) {
    Stos* node = createNode(data);
    node->next = *top;
    *top = node;
}

// Funkcja zwracania elementu ze szczytu stosu
char top(Stos* top) {
    if (pusty(top)) {
        return '\0';
    }
    return top->data;
}

// Funkcja sprawdzania priorytetu
int prior(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/' || op == '%') return 2;
    return 0;
}

// Konwertacja infix na postfix
void inftopost(char* infix, char* postfix) {
    Stos* stack = NULL; // Stos operatorow
    int j = 0; // Indeks dla wyrazenia postfiksowego

    for (int i = 0; infix[i] != '\0';) {
        char element = infix[i];

        if (isalnum(element)) {
            while (isalnum(infix[i])) { // Obsluga liczb wielocyfrowych
                postfix[j++] = infix[i++];
            }
            postfix[j++] = ' '; // Separator miedzy liczbami
        } 
        else if (element == '(') {
            dod(&stack, element);
            i++;
        } 
        else if (element == ')') {
            while (!pusty(stack) && top(stack) != '(') {
                postfix[j++] = usun(&stack);
                postfix[j++] = ' '; // Separator miedzy operatorami
            }
            if (!pusty(stack) && top(stack) == '(') {
                usun(&stack); // Usuwamy '(' ze stosu
            }
            i++;
        } 
        else {
            while (!pusty(stack) && prior(top(stack)) >= prior(element)) {
                postfix[j++] = usun(&stack);
                postfix[j++] = ' '; // Separator miedzy operatorami
            }
            dod(&stack, element);
            i++;
        }
    }

    while (!pusty(stack)) {
        postfix[j++] = usun(&stack);
        postfix[j++] = ' '; // Separator miedzy operatorami
    }

    postfix[j] = '\0'; // Zakonczenie wyrazenia
}

int main() {
    char infix[1000], postfix[1000];
    printf("Notacja infiksowa: ");
     getchar(); // Czyszczenie bufora
    fgets(infix, 1000, stdin);
    infix[strcspn(infix, "\n")] = '\0'; // Usuwanie znaku nowej linii
    inftopost(infix, postfix);
    printf("Notacja postfiksowa: %s\n", postfix);
    return 0;
}
