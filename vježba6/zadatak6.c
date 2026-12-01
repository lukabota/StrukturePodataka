#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct artikl {
    char naziv[50];
    int kolicina;
    float cijena;
    struct artikl *next;
};

struct racun {
    char datum[15];
    struct artikl *artikli;
    struct racun *next;
};

struct artikl* dodaj_artikl(struct artikl *head, char naziv[], int kol, float cijena) {
    struct artikl *novi = (struct artikl*)malloc(sizeof(struct artikl));
    strcpy(novi->naziv, naziv);
    novi->kolicina = kol;
    novi->cijena = cijena;
    novi->next = NULL;

    if (head == NULL || strcmp(naziv, head->naziv) < 0) {
        novi->next = head;
        return novi;
    }

    struct artikl *p = head;
    while (p->next != NULL && strcmp(p->next->naziv, naziv) < 0) {
        p = p->next;
    }

    novi->next = p->next;
    p->next = novi;
    return head;
}

struct racun* dodaj_racun(struct racun *head, struct racun *novi) {
    if (head == NULL || strcmp(novi->datum, head->datum) < 0) {
        novi->next = head;
        return novi;
    }

    struct racun *p = head;
    while (p->next != NULL && strcmp(p->next->datum, novi->datum) < 0) {
        p = p->next;
    }

    novi->next = p->next;
    p->next = novi;
    return head;
}

int main() {
    FILE *f_popis = fopen("racuni.txt", "r");
    if (f_popis == NULL) {
        printf("Ne mogu otvoriti racuni.txt\n");
        return 1;
    }

    struct racun *lista_racuna = NULL;
    char ime_datoteke[100];

    while (fscanf(f_popis, "%s", ime_datoteke) == 1) {
        FILE *f_racun = fopen(ime_datoteke, "r");
        if (f_racun == NULL) {
            printf("Greska kod otvaranja %s\n", ime_datoteke);
            continue;
        }

        struct racun *novi_r = (struct racun*)malloc(sizeof(struct racun));
        fscanf(f_racun, "%s", novi_r->datum);
        novi_r->artikli = NULL;
        novi_r->next = NULL;

        char red[200];
        fgets(red, sizeof(red), f_racun);

        while (fgets(red, sizeof(red), f_racun) != NULL) {
            char naziv[50];
            int kol;
            float cijena;

            if (sscanf(red, " %49[^,], %d, %f", naziv, &kol, &cijena) == 3) {
                novi_r->artikli = dodaj_artikl(novi_r->artikli, naziv, kol, cijena);
            }
        }

        fclose(f_racun);
        lista_racuna = dodaj_racun(lista_racuna, novi_r);
    }

    fclose(f_popis);

    struct racun *r = lista_racuna;
    while (r != NULL) {
        printf("\nRacun: %s\n", r->datum);
        struct artikl *a = r->artikli;
        while (a != NULL) {
            printf("   %s - kom: %d, cijena: %.2f\n", a->naziv, a->kolicina, a->cijena);
            a = a->next;
        }
        r = r->next;
    }

    char trazeni[50], od_dat[15], do_dat[15];
    printf("\nKoju namirnicu/artikl trazis? ");
    scanf(" %49[^\n]", trazeni);
    printf("Od datuma (YYYY-MM-DD): ");
    scanf("%s", od_dat);
    printf("Do datuma (YYYY-MM-DD): ");
    scanf("%s", do_dat);

    int suma_kom = 0;
    float suma_para = 0;

    r = lista_racuna;
    while (r != NULL) {
        if (strcmp(r->datum, od_dat) >= 0 && strcmp(r->datum, do_dat) <= 0) {
            struct artikl *a = r->artikli;
            while (a != NULL) {
                if (strcmp(a->naziv, trazeni) == 0) {
                    suma_kom += a->kolicina;
                    suma_para += a->kolicina * a->cijena;
                }
                a = a->next;
            }
        }
        r = r->next;
    }

    printf("\nKupljeno ukupno: %d\n", suma_kom);
    printf("Potroseno ukupno: %.2f\n", suma_para);

    while (lista_racuna != NULL) {
        struct racun *tmp_r = lista_racuna;
        lista_racuna = lista_racuna->next;

        struct artikl *a = tmp_r->artikli;
        while (a != NULL) {
            struct artikl *tmp_a = a;
            a = a->next;
            free(tmp_a);
        }
        free(tmp_r);
    }

    return 0;
}