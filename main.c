#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
        printf("LAZIK NR %d\n", temp->numer_lazika);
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

    stworz_probe(&head, 5, "Gkgdfkgdfks", "ghdfkhgfkirtiryi");
    stworz_probe(&head, 1, "Bruh", "Hurb");
    printf("%d, %s, %s", head->numer_lazika, head->nazwa_lazika, head->nazwa_odcinka);
    wyswietl_proby(&head);
    return 0;
}