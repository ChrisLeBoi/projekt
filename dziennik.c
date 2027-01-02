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
    int liczba_pomiarow;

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

        printf("Pomiary: ");
        for (int i=0; i<temp->liczba_pomiarow; i++) printf("%d ", temp->pomiary[i]);
        printf("\n");

        temp = temp->next;
    }

    free(temp);
}

void stworz_probe(Proba **head, unsigned int numer_proby, char nazwa_laz[61], char nazwa_odc[81])
{
    Proba *nowa = malloc(sizeof(Proba));
    if (nowa == NULL)
    {
        fprintf(stderr, "Blad: Alokacja pamieci nie powiodla sie.");
        return;
    }

    Proba *temp = *head;
    while (temp != NULL)
    {
        if (temp->numer_proby == numer_proby)
        {
            printf("Blad: Proba o numerze %u juz istnieje.\n", numer_proby);
            temp = NULL;
            free(temp);
            return;
        }
        temp = temp->next;
    }
    free(temp);

    nowa->numer_proby = numer_proby;
    strcpy(nowa->nazwa_lazika, nazwa_laz);
    strcpy(nowa->nazwa_odcinka, nazwa_odc);

    nowa->pomiary = NULL;
    nowa->liczba_pomiarow = 0;

    nowa->next = *head;
    *head = nowa;
}

void zmien_probe(Proba **head, unsigned int numer_proby, int wartosc_do_zmiany, char tekst[81])
{
    if (wartosc_do_zmiany != 1 && wartosc_do_zmiany != 2)
    {
        fprintf(stderr, "Blad: wartosc_do_zmiany powinna wynosic 1 lub 2.\n");
        return;
    }

    Proba *temp = *head;

    while (temp != NULL)
    {
        if (numer_proby == temp->numer_proby) 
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
    if (temp == NULL) printf("Blad: Proba nr %u nie istnieje.\n", numer_proby);
}

void usun_probe(Proba **head, unsigned int numer_proby)
{
    Proba *temp = *head;

    if (head == NULL)
    {
        fprintf(stderr, "Blad: Przekazano nieprawidlowy adres wskaznika.");
        return;
    }

    while (temp != NULL)
    {
        if (numer_proby == temp->numer_proby)
        {
            Proba *do_usuniecia = *head;
            *head = temp->next;
            free(do_usuniecia->pomiary);
            free(do_usuniecia);
            return;
        }
        else if (temp->next != NULL && numer_proby == temp->next->numer_proby) 
        {
            Proba *do_usuniecia = temp->next;
            temp->next = temp->next->next;
            free(do_usuniecia->pomiary);
            free(do_usuniecia);
            return;
        }
        else temp = temp->next;
    }
    if (temp == NULL) printf("Blad: Proba nr %u nie istnieje.\n", numer_proby);
}

void dopisz_pomiar(Proba **head, unsigned int numer_proby, int wartosc)
{
    Proba *temp = *head;

    while (temp != NULL)
    {
        if (numer_proby == temp->numer_proby) 
        {
            int *nowa_tablica = realloc(temp->pomiary, sizeof(int)*(temp->liczba_pomiarow + 1));
            if (nowa_tablica == NULL)
            {
                fprintf(stderr, "Blad: Alokacja pamieci nie powiodla sie.\n");
                return;
            }

            temp->pomiary = nowa_tablica;
            temp->pomiary[temp->liczba_pomiarow] = wartosc;
            temp->liczba_pomiarow++;

            return;
        }
        temp = temp->next;
    }
    printf("Blad: Proba nr %u nie istnieje.\n", numer_proby);
}
    

int main()
{
    Proba *head = NULL;
    int input, wybor, wybor2;
    char wpisana[61];
    char wpisana2[81];

    while(true)
    {
        printf("MENU\n");
        printf("------------------\n");
        printf("1. Wyswietl caly dziennik\n");
        printf("2. Dodaj probe\n");
        printf("3. Zmien nazwe lazika lub odcinka istniejacej proby\n");
        printf("4. Dopisz pomiar do proby\n");
        printf("5. Usun pomiar\n");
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
                        input = scanf("%s", wpisana);
                        if (strlen(wpisana) > 60)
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
                        input = scanf("%s", wpisana2);
                        if (strlen(wpisana2) > 80)
                        {
                            printf("Blad: Nazwa odcinka ma miec maks. 80 znakow.\n");
                        }
                        else if (input == 0)
                        {
                            printf("Wystapil blad w przetwarzaniu danych wprowadzonych przez uzytkownika.\n");
                            while(getchar() != '\n');
                        }
                    }while(input == 0);

                    stworz_probe(&head, wybor, wpisana, wpisana2);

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
                        input = scanf("%s", wpisana2);
                        if (input == 0)
                        {
                            printf("Wystapil blad w przetwarzaniu danych wprowadzonych przez uzytkownika.\n");
                            while(getchar() != '\n');
                        }
                    }while(input == 0);

                    zmien_probe(&head, wybor, wybor2, wpisana2);

                    break;

                case 4: //dopisz pomiar do proby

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

                    do //wpisanie wartosci naladowania akumulatora
                    {
                            printf("Wpisz wartosc naladowania akumulatora [0-100]: ");
                            input = scanf("%d", &wybor2);
                            if (input == 0)
                            {
                                printf("Blad: Numer proby ma byc dodatnia liczba calkowita.\n");
                                while(getchar() != '\n');
                            }
                            else if (wybor2 < 0 || wybor2 > 100) printf("Blad: Wartosc akumulatora jest liczba od 0 do 100.\n");
                    } while(input == 0 || wybor2 < 0 || wybor2 > 100);

                    dopisz_pomiar(&head, wybor, wybor2);
                
                    break;

                case 5: //usun pomiar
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

                    usun_probe(&head, wybor);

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