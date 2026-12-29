#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct Proba
{
    unsigned int numer_proby;
    char nazwa_lazika[61];
    char nazwa_odcinka[81];

    int *pomiary;
    size_t liczba_pomiarow;

    struct Proba *next;
} Proba;

void wyswietl_proby(Proba **head)
{
    if (*head == NULL)
    {
        printf("W dzienniku nie ma zadnych prob.\n");
        return;
    }

    Proba *temp = *head;

    while (temp != NULL)
    {
        printf("PROBA NR %u\n", temp->numer_proby);
        printf("Nazwa lazika: %s\n", temp->nazwa_lazika);
        printf("Nazwa odcinka: %s\n", temp->nazwa_odcinka);
        temp = temp->next;
    }

    free(temp);
}

void stworz_probe(Proba **head, unsigned int numer, char nazwa_laz[61], char nazwa_odc[81])
{
    Proba *nowa = malloc(sizeof(Proba));
    if (nowa == NULL)
    {
        return;
    }

    Proba *temp = *head;
    while (temp != NULL)
    {
        if (temp->numer_proby == numer)
        {
            printf("Blad: Proba o numerze %d juz istnieje.\n", numer);
            temp = NULL;
            free(temp);
            return;
        }
        temp = temp->next;
    }
    free(temp);

    nowa->numer_proby = numer;
    strcpy(nowa->nazwa_lazika, nazwa_laz);
    strcpy(nowa->nazwa_odcinka, nazwa_odc);

    nowa->pomiary = NULL;
    nowa->liczba_pomiarow = 0;

    nowa->next = *head;
    *head = nowa;
}

void zmien_probe(Proba **head, unsigned int numer, int wartosc_do_zmiany, char tekst[81])
{
    if (wartosc_do_zmiany != 1 && wartosc_do_zmiany != 2)
    {
        fprintf(stderr, "Blad: wartosc_do_zmiany powinna wynosic 1 lub 2.\n");
        return;
    }

    Proba *temp = *head;

    while (temp != NULL)
    {
        if (numer == temp->numer_proby) 
        {
            //printf("wykryto probe nr %d", numer);
            if (wartosc_do_zmiany == 1)
            {
                if (strlen(tekst)<60) strcpy(temp->nazwa_lazika, tekst);
                else printf("Blad: Nazwa lazika ma miec maks. 60 znakow.\n");
            }
            else if (wartosc_do_zmiany == 2)
            {
                if (strlen(tekst)<80) strcpy(temp->nazwa_odcinka, tekst);
                else printf("Blad: Nazwa odcinka ma miec maks. 80 znakow.\n");
            }
            break;
        }
        else temp = temp->next;
    }
    if (temp == NULL) printf("Blad: Proba nr %d nie istnieje.\n", numer);
}

int main()
{
    Proba *head = NULL;
    int input, wybor, wybor2;
    char wpisana_nazwa_laz[61];
    char wpisana_nazwa_odc[81];
    char wpisana[81];

    while(true)
    {
        printf("MENU\n");
        printf("------------------\n");
        printf("1. Wyswietl caly dziennik\n");
        printf("2. Dodaj probe\n");
        printf("3. Zmien nazwe lazika lub odcinka istniejacej proby\n");
        input = scanf("%d", &wybor);
        if (input == 1)
        {
            switch(wybor)
            {
                case 1: //wyświetl cały dziennik
                    wyswietl_proby(&head);
                    break;

                case 2: //dodaj probe
                    do //wpisanie numeru proby
                    {
                        printf("Wpisz numer proby: ");
                        input = scanf("%d", &wybor);
                        if (input == 0 || wybor <= 0)
                        {
                            printf("Blad: Numer proby ma byc dodatnia liczba calkowita.\n");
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

                case 3: //zmien nazwe lazika lub odcinka istniejacej proby
                    
                    do //wpisanie numeru proby
                        {
                            printf("Wpisz numer proby: ");
                            input = scanf("%d", &wybor);
                            if (input == 0 || wybor <= 0)
                            {
                                printf("Blad: Numer proby ma byc dodatnia liczba calkowita.\n");
                                if (input == 0) while(getchar() != '\n');
                            }
                    } while(input == 0 || wybor <= 0);

                    do //wybor wartosci do zmiany
                        {
                            printf("Ktora wartosc chcesz zmienic? 1 = Nazwa lazika, 2 = Nazwa odcinka: ");
                            input = scanf("%d", &wybor2);
                            if (input == 0 || wybor2 != 1 && wybor2 != 2)
                            {
                                printf("Blad: Musisz podac liczbe 1 lub 2.\n");
                                if (input == 0) while(getchar() != '\n');
                            }
                    } while(input == 0 || wybor2 != 1 && wybor2 != 2);

                    do //wpisanie nowej nazwy
                    {
                        printf("Wpisz nowa nazwe: ");
                        input = scanf("%s", wpisana);
                        if (input == 0)
                        {
                            printf("Wystapil blad w przetwarzaniu danych wprowadzonych przez uzytkownika.\n");
                            while(getchar() != '\n');
                        }
                    }while(input == 0);

                    zmien_probe(&head, wybor, wybor2, wpisana);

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