#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 10

struct Eintrag {
    char key[30];
    char value[30];
    int status;
};

struct Eintrag hashmap[SIZE];

int hash(char key[]) {  //Hashfunktion
    int sum = 0;
    for (int i = 0; i < strlen(key); i++) {
        sum += key[i];
    }
    return sum % SIZE;
}

void einfuegen(char key[], char value[]) {
    int index = hash(key);
    for (int i = 0; i < SIZE; i++) {
        int pos = (index+i) % SIZE;
        if (hashmap[pos].status == 0 || hashmap[pos].status == 2) {
            strcpy(hashmap[pos].key, key);
            strcpy(hashmap[pos].value, value);
            hashmap[pos].status = 1;
            printf("Gespeichert\n");
            return;
        }
        if (hashmap[pos].status == 1 && strcmp(hashmap[pos].key, key) == 0) {
            strcpy(hashmap[pos].value, value);
            printf("Aktualisiert\n");
            return;
        }
    }
    printf("Hashmap ist voll\n");
}

void suchen(char key[]) {
    int index = hash(key);
    for (int i = 0; i < SIZE; i++) {
        int pos = (index+i) % SIZE;
        if (hashmap[pos].status == 0) {
            printf("Nicht gefunden\n");
            return;
        }
        if (hashmap[pos].status == 1 && strcmp(hashmap[pos].key, key) == 0) {
            printf("Gefunden: %s %s\n", hashmap[pos].key, hashmap[pos].value);
            return;
        }
    }
    printf("Nicht gefunden\n");
}

void anzeigen() {
    for (int i = 0; i < SIZE; i++) {
        printf("%d: ", i);

        if (hashmap[i].status == 1) {
            printf("%s -> %s\n",
                   hashmap[i].key,
                   hashmap[i].value);
        } else {
            printf("Leer\n");
        }
    }
}

void loeschen(char key[]) {
    int index = hash(key);

    for (int i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;

        if (hashmap[pos].status == 0) {
            printf("Nicht gefunden!\n");
            return;
        }

        if (hashmap[pos].status == 1 &&
            strcmp(hashmap[pos].key, key) == 0) {

            hashmap[pos].status = 2;

            printf("Geloescht!\n");
            return;
            }
    }

    printf("Nicht gefunden!\n");
}

int main() {
    int auswahl;
    char key[30];
    char value[30];

    do {
        printf("\n--- HASHMAP ---\n");
        printf("1 - Einfuegen\n");
        printf("2 - Suchen\n");
        printf("3 - Anzeigen\n");
        printf("4 - Loeschen\n");
        printf("0 - Beenden\n");

        printf("Auswahl: ");
        scanf("%d", &auswahl);

        if (auswahl == 1) {
            printf("Vorname: ");
            scanf("%29s", key);

            printf("Nachname: ");
            scanf("%29s", value);

            einfuegen(key, value);
        }

        if (auswahl == 2) {
            printf("Vorname: ");
            scanf("%29s", key);

            suchen(key);
        }

        if (auswahl == 3) {
            anzeigen();
        }

        if (auswahl == 4) {
            printf("Vorname: ");
            scanf("%29s", key);

            loeschen(key);
        }

    } while (auswahl != 0);

    return 0;
}



