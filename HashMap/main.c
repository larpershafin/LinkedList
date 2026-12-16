
#include <stdio.h>
#include <string.h>

#define SIZE 10

struct Eintrag {
    char name[50];
    char verein[50];
    char position[30];
    int nummer;
    char nationalitaet[40];
    int status;
};

struct Eintrag hashmap[SIZE];

void eingabe(char text[], int groesse) {
    fgets(text, groesse, stdin);
    text[strcspn(text, "\n")] = '\0';
}

int hash(char name[]) {
    int sum = 0;
    for (int i = 0; i < strlen(name); i++) {
        sum = sum + name[i];
    }
    return sum % SIZE;
}

void einfuegen(char name[], char verein[], char position[], int nummer, char nationalitaet[]) {

    int index = hash(name);
    int deleted = -1;
    for (int i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;
        if (hashmap[pos].status == 1 &&
            strcmp(hashmap[pos].name, name) == 0) {
            strcpy(hashmap[pos].verein, verein);
            strcpy(hashmap[pos].position, position);
            hashmap[pos].nummer = nummer;
            strcpy(hashmap[pos].nationalitaet, nationalitaet);
            printf("\nSpieler aktualisiert!\n");
            return;
        }
        if (hashmap[pos].status == 2 && deleted == -1) {
            deleted = pos;
        }
        if (hashmap[pos].status == 0) {
            if (deleted != -1) {
                pos = deleted;
            }
            strcpy(hashmap[pos].name, name);
            strcpy(hashmap[pos].verein, verein);
            strcpy(hashmap[pos].position, position);
            hashmap[pos].nummer = nummer;
            strcpy(hashmap[pos].nationalitaet, nationalitaet);
            hashmap[pos].status = 1;
            printf("\nSpieler gespeichert!\n");
            return;
        }
    }

    if (deleted != -1) {
        strcpy(hashmap[deleted].name, name);
        strcpy(hashmap[deleted].verein, verein);
        strcpy(hashmap[deleted].position, position);
        hashmap[deleted].nummer = nummer;
        strcpy(hashmap[deleted].nationalitaet, nationalitaet);
        hashmap[deleted].status = 1;
        printf("\nSpieler gespeichert!\n");
    } else {
        printf("\nHashmap ist voll!\n");
    }
}

void suchen(char name[]) {
    int gefunden = 0;
    printf("\n--- SUCHERGEBNISSE ---\n");
    for (int i = 0; i < SIZE; i++) {
        if (hashmap[i].status == 1 && strstr(hashmap[i].name, name) != NULL) {
            printf("\nName: %s\n", hashmap[i].name);
            printf("Verein: %s\n", hashmap[i].verein);
            printf("Position: %s\n", hashmap[i].position);
            printf("Rueckennummer: %d\n", hashmap[i].nummer);
            printf("Nationalitaet: %s\n", hashmap[i].nationalitaet);
            gefunden = 1;
            }
    }
    if (gefunden == 0) {
        printf("Spieler nicht gefunden!\n");
    }
}

void anzeigen() {
    printf("\n========== ALLE SPIELER ==========\n");
    for (int i = 0; i < SIZE; i++) {
        printf("\nIndex %d: ", i);
        if (hashmap[i].status == 1) {
            printf("\nName: %s\n", hashmap[i].name);
            printf("Verein: %s\n", hashmap[i].verein);
            printf("Position: %s\n", hashmap[i].position);
            printf("Rueckennummer: %d\n", hashmap[i].nummer);
            printf("Nationalitaet: %s\n",
                   hashmap[i].nationalitaet);
        } else {
            printf("Leer\n");
        }
    }
}

void loeschen(char name[]) {
    int index = hash(name);
    for (int i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;
        if (hashmap[pos].status == 0) {
            printf("\nSpieler nicht gefunden!\n");
            return;
        }

        if (hashmap[pos].status == 1 &&
            strcmp(hashmap[pos].name, name) == 0) {
            hashmap[pos].status = 2;
            printf("\nSpieler geloescht!\n");
            return;
        }
    }

    printf("\nSpieler nicht gefunden!\n");
}

int main() {
    int auswahl;
    int nummer;
    char name[50];
    char verein[50];
    char position[30];
    char nationalitaet[40];

    do {
        printf("\n========== FUSSBALL HASHMAP ==========\n");
        printf("1 - Spieler einfuegen\n");
        printf("2 - Spieler suchen\n");
        printf("3 - Alle Spieler anzeigen\n");
        printf("4 - Spieler loeschen\n");
        printf("0 - Beenden\n");
        printf("Auswahl: ");

        scanf("%d", &auswahl);
        getchar();

        if (auswahl == 1) {
            printf("\nName: ");
            eingabe(name, 50);

            printf("Verein: ");
            eingabe(verein, 50);

            printf("Position: ");
            eingabe(position, 30);

            printf("Rueckennummer: ");
            scanf("%d", &nummer);
            getchar();

            printf("Nationalitaet: ");
            eingabe(nationalitaet, 40);
            einfuegen(name, verein, position,
                      nummer, nationalitaet);
        }

        if (auswahl == 2) {
            printf("\nSpielername suchen: ");
            eingabe(name, 50);
            suchen(name);
        }

        if (auswahl == 3) {
            anzeigen();
        }

        if (auswahl == 4) {
            printf("\nSpielername loeschen: ");
            eingabe(name, 50);
            loeschen(name);
        }
    } while (auswahl != 0);
    printf("\nProgramm beendet!\n");
    return 0;
}




