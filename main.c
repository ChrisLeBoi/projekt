#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct Proba
{
    unsigned int numer_lazika;
    char nazwa_lazika[61];
    char nazwa_odcinka[81];

    int *pomiary;
    size_t liczba_pomiarow;

    struct Proba *next;
} Proba;

void wyswietl_proby(Proba **head)
{
    Proba *temp = *head;
    while (temp != NULL)
    {
        printf("LAZIK NR %u\n", temp->numer_lazika);
        printf("Nazwa lazika: %s\n", temp->nazwa_lazika);
        printf("Nazwa odcinka: %s\n", temp->nazwa_odcinka);
        temp = temp->next;
    }
    free(temp);
}

void stworz_probe(Proba **head, unsigned int numer, char nazwa[61], char nazwa_odc[81])
{
    Proba *nowa = malloc(sizeof(Proba));
    if (nowa == NULL)
    {
        return;
    }

    Proba *temp = *head;
    while (temp != NULL)
    {
        if (temp->numer_lazika == numer)
        {
            printf("Blad: Lazik o numerze %d juz istnieje.\n", numer);
            temp = NULL;
            free(temp);
            return;
        }
        temp = temp->next;
    }
    free(temp);

    nowa->numer_lazika = numer;
    strcpy(nowa->nazwa_lazika, nazwa);
    strcpy(nowa->nazwa_odcinka, nazwa_odc);

    nowa->pomiary = NULL;
    nowa->liczba_pomiarow = 0;

    nowa->next = *head;
    *head = nowa;
}  

int main()
{
    Proba *head = NULL;
    int input, wybor;
    char wpisana_nazwa_laz[61];
    char wpisana_nazwa_odc[81];

    /*stworz_probe(&head, 5, "Gkgdfkgdfks", "ghdfkhgfkirtiryi");
    stworz_probe(&head, 1, "Bruh", "Hurb");
    stworz_probe(&head, 3, "AAAAAGDFGDDDHDDFHDFHDFHDGFHDGHFDFDSFDSFDSFDS", "BBBBB");
    printf("%d, %s, %s", head->numer_lazika, head->nazwa_lazika, head->nazwa_odcinka);
    wyswietl_proby(&head);*/

    while(true)
    {
        printf("MENU\n");
        printf("------------------\n");
        printf("1. Wyswietl caly dziennik\n");
        printf("2. Dodaj probe\n");
        input = scanf("%d", &wybor);
        if (input == 1)
        {
            switch(wybor)
            {
                case 1: //wyświetl cały dziennik
                    wyswietl_proby(&head);
                    break;
                case 2: //dodaj probe
                    do //wpisanie numeru lazika
                    {
                        printf("Wpisz numer lazika: ");
                        input = scanf("%d", &wybor);
                        if (input == 0 || wybor <= 0)
                        {
                            printf("Blad: Numer lazika ma byc dodatnia liczba calkowita.\n");
                            if (input == 0) while(getchar() != '\n');
                        }
                    }while(input == 0 || wybor <= 0);

                    do //wpisanie nazwy lazika
                    {
                        printf("Wpisz nazwe lazika (maks. 60 znakow): ");
                        input = scanf("%s", wpisana_nazwa_laz);
                        if (strlen(wpisana_nazwa_laz) > 60)
                        {
                            printf("Blad: Nazwa lazika ma miec maks. 60 znakow.\n");
                        }
                        else if (input == 0)
                        {
                            printf("Wystapil blad w przetwarzaniu danych wprowadzonych przez uzytkownika.\n");
                            while(getchar() != '\n');
                        }
                    }while(input == 0);

                    do //wpisanie nazwy odcinka
                    {
                        printf("Wpisz nazwe odcinka (maks. 80 znakow): ");
                        input = scanf("%s", wpisana_nazwa_odc);
                        if (strlen(wpisana_nazwa_odc) > 80)
                        {
                            printf("Blad: Nazwa odcinka ma miec maks. 80 znakow.\n");
                        }
                        else if (input == 0)
                        {
                            printf("Wystapil blad w przetwarzaniu danych wprowadzonych przez uzytkownika.\n");
                            while(getchar() != '\n');
                        }
                    }while(input == 0);

                    stworz_probe(&head, wybor, wpisana_nazwa_laz, wpisana_nazwa_odc);

                    break;
                default:
                    printf("Nie ma takiej opcji.\n");
                    break;
            }
        }
        else
        {
            printf("Nie ma takiej opcji.\n");
            while(getchar() != '\n');
        }
    }
    return 0;
}