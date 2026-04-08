//============================================================================
// Zadanie 4_02
// 
//  Stosy i Kolejki
//
//  WCY23KY3S1   Dmytro Stefko
//============================================================================
#include <stdio.h>
#include <stdlib.h>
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

// Funkcja dodania elementu na stos
void dod(Stos** top, char data) {
    Stos* node = createNode(data);
    node->next = *top;
    *top = node;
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

// Funkcja dodajaca 
void dodaj(char* num1, char* num2, char* wynik) {
    Stos *stack1 = NULL, *stack2 = NULL, *stackWynik = NULL;

    // Wstawiamy cyfry obu liczb na odpowiednie stosy
    for (int i = 0; num1[i] != '\0'; i++) {
        dod(&stack1, num1[i]);
    }
    for (int i = 0; num2[i] != '\0'; i++) {
        dod(&stack2, num2[i]);
    }

    int carry = 0, index = 0; // Przeniesienie

    while (!pusty(stack1) || !pusty(stack2) || carry) {
        int digit1 = pusty(stack1) ? 0 : usun(&stack1) - '0';
        int digit2 = pusty(stack2) ? 0 : usun(&stack2) - '0';

        int sum = digit1 + digit2 + carry;
        carry = sum / 10; // Obliczanie przeniesienia
        dod(&stackWynik, (sum % 10) + '0'); // Wstawianie cyfry wyniku
    }

    // Zapis wyniku do tablicy
    while (!pusty(stackWynik)) {
        wynik[index++] = usun(&stackWynik);
    }
    wynik[index] = '\0'; // Zakonczenie ciagu znak�w
}

int main() {
    char num1[1500], num2[1500], wynik[3000];
    printf("Podaj pierwsza liczbe: ");
    scanf("%s", num1);
     printf("Podaj druga liczbe: ");
    scanf("%s", num2);
    dodaj(num1, num2, wynik);
    printf("Wynik dodawania: %s\n", wynik);
    return 0;
}