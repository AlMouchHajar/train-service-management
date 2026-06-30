#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structures

typedef struct {
    int jj, mm, aa;
} date;

typedef struct {
    int hours, minutes;
} heur;

typedef struct {
    int matricule;
    int CIN;
    char nationalite[20];
    char nom_complet[30];
    date date_naissance;
} etu_prof;

typedef struct {
    int nmr_exam;
    int note;
    etu_prof etudiant;
} copie;

typedef struct {
    date date_epreuve;
    heur time;
    char matiere[20];
    char ens_resp[30];
    int ncopie;
    copie* listecopies;
} epreuve;

typedef struct {
    char filiere[30];
    int s; // semestre
    int nepreuve;
    epreuve* listeepreuve;
} examen;

typedef struct {
    char RS[30];
    date date_creation;
    char vp[60];
    int capacite;
    examen* listexamen;
} etablissement;

typedef struct {
    etablissement* etab[20];
    int cont;
} STR_UH2;

// Fonctions

etu_prof creer_etu_prof() {
    etu_prof q;
    printf("\nEntrer le nom complet : ");
    scanf(" %[^\n", q.nom_complet);
    printf("Entrer le matricule : ");
    scanf("%d", &q.matricule);
    printf("Entrer le CIN : ");
    scanf("%d", &q.CIN);
    printf("Entrer la nationalite : ");
    scanf("%s", q.nationalite);
    printf("Entrer la date de naissance (jj/mm/aaaa) : ");
    scanf("%d/%d/%d", &q.date_naissance.jj, &q.date_naissance.mm, &q.date_naissance.aa);
    return q;
}

copie creer_copie() {
    copie c;
    printf("\nNumero d'exam : ");
    scanf("%d", &c.nmr_exam);
    printf("Note : ");
    scanf("%d", &c.note);
    c.etudiant = creer_etu_prof();
    return c;
}

epreuve creer_epreuve() {
    epreuve e;
    printf("\nDate de l'epreuve (jj/mm/aaaa) : ");
    scanf("%d/%d/%d", &e.date_epreuve.jj, &e.date_epreuve.mm, &e.date_epreuve.aa);
    printf("Heure (hh mm) : ");
    scanf("%d %d", &e.time.hours, &e.time.minutes);
    printf("Matiere : ");
    scanf("%s", e.matiere);
    printf("Enseignant responsable : ");
    scanf("%s", e.ens_resp);
    printf("Nombre de copies : ");
    scanf("%d", &e.ncopie);

    e.listecopies = malloc(e.ncopie * sizeof(copie));
    for (int i = 0; i < e.ncopie; i++) {
        e.listecopies[i] = creer_copie();
    }

    return e;
}

examen creer_examen() {
    examen ex;
    printf("\nFiliere : ");
    scanf("%s", ex.filiere);
    printf("Semestre : ");
    scanf("%d", &ex.s);
    printf("Nombre d'epreuves : ");
    scanf("%d", &ex.nepreuve);

    ex.listeepreuve = malloc(ex.nepreuve * sizeof(epreuve));
    for (int i = 0; i < ex.nepreuve; i++) {
        ex.listeepreuve[i] = creer_epreuve();
    }

    return ex;
}

etablissement creer_etablissement() {
    etablissement e;
    printf("\nNom de l'etablissement : ");
    scanf("%s", e.RS);
    printf("Date de creation (jj/mm/aaaa) : ");
    scanf("%d/%d/%d", &e.date_creation.jj, &e.date_creation.mm, &e.date_creation.aa);
    printf("Localisation (Ville,Pays) : ");
    scanf("%s", e.vp);
    printf("Capacite (nombre d'examens) : ");
    scanf("%d", &e.capacite);

    e.listexamen = malloc(e.capacite * sizeof(examen));
    for (int i = 0; i < e.capacite; i++) {
        e.listexamen[i] = creer_examen();
    }

    return e;
}

void saisi(STR_UH2* a, int n) {
    for (int i = 0; i < n; i++) {
        a->etab[a->cont++] = malloc(sizeof(etablissement));
        *(a->etab[a->cont - 1]) = creer_etablissement();
    }
}

void saisir() {
    STR_UH2 a = { .cont = 0 };
    int n;
    printf("Entrer le nombre d'etablissements a ajouter : ");
    scanf("%d", &n);
    saisi(&a, n);
}

int main() {
    saisir();
    return 0;
}
