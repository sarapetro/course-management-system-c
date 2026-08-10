#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENDE 50


typedef struct {
    int id;
    char username[50];
    char password[50];
    char roli[20]; // "administrator", "mesues", "nxenes"
} Perdorues;

typedef struct {
    int idKurs; //identifikues per cdo kurs
    int idMesues; //id mesuesit qe jep kete kurs
    char emriKurs[50];
    char pershkrim[100];
    char lendet[MAX_LENDE][50];
    int nrLendet;
} Kurs;

typedef struct {
    int idNxenes;
    int idKurs;
     int tickLendeve[MAX_LENDE]; // 1 nëse është përfunduar, 0 nëse jo
    int progres; // përqindja e përfundimit
} Regjistrim;

//Prototipet e funksioneve:
void krijoAdministratorin();
void kontrolloSkedarin();
int gjeneroID();
int gjeneroIDKurs();
int ekzistonUsername(const char *username);
void shfaqPerdoruesit();
void shfaqMesuesit();
void shfaqTeGjithaKurset();
void shtoPerdorues(); 
void fshiRegjistrimetENxenesit(int idNxenes);
void fshiKursetEMesuesit(int idMesues);
void fshiPerdorues();
void modifikoPerdorues();
void shtoKursAdmin();
void shtoKursMesues(int idMesues);
void fshiKursAdmin();
void fshiKursMesues(int idMesues);
void modifikoKursAdmin();
void modifikoKursMesues(int idMesues);
int zgjedhRolinDheLogIn();
void regjistroNxenesNeKurs(int idNxenes);
void tickLende(int idNxenes);
void shfaqProgresin(int idNxenes);
int kaVetemAdmin(void);
void menuAdmin();
void menuMesues(int idMesues);
void menuNxenes(int idNxenes);


/* ======= Funksionet per perdoruesit ======= */

void krijoAdministratorin() {  //Funksioni i krijimit te Admin
    FILE *fp = fopen("perdorues.dat", "wb");
    if (fp == NULL) {
        printf("Gabim në krijimin e skedarit!\n");
        exit(1);
    }

    Perdorues admin;
    admin.id = 1;
    strcpy(admin.roli, "administrator");

    printf("Sistemi nuk ka administrator.\n");
    printf("Krijo administratorin:\n");
    printf("Vendos username: ");
    scanf("%49s", admin.username);
    printf("Vendos password: ");
    scanf("%49s", admin.password);

    fwrite(&admin, sizeof(Perdorues), 1, fp);
    fclose(fp);

    printf("Administratori u krijua me sukses!\n");
}

/* ======= Funksione shtes =======*/
//Kontroll nese ekziston administratori
void kontrolloSkedarin() {  
    FILE *fp = fopen("perdorues.dat", "rb");
    if (fp == NULL) {
        krijoAdministratorin();
    } else {
        fclose(fp);
    }
}

// Gjenero id per perdoruesit automatikisht
int gjeneroID() { 
    FILE *fp = fopen("perdorues.dat", "rb");
    if (fp == NULL) {
        return 1;
    }

    Perdorues p;
    int maxID = 0;
    while (fread(&p, sizeof(Perdorues), 1, fp)) {
        if (p.id > maxID) {
            maxID = p.id;
        }
    }

    fclose(fp);
    return maxID + 1;
}
// Gjenero ID per kurse
int gjeneroIDKurs() {
    FILE *fp = fopen("kurse.dat", "rb");
    if (fp == NULL) {
        return 1; // Nese skedari nuk ekziston, fillon ID nga 1
    }

    Kurs k;
    int maxID = 0;

    while (fread(&k, sizeof(Kurs), 1, fp)) {
        if (k.idKurs > maxID) {
            maxID = k.idKurs;
        }
    }

    fclose(fp);
    return maxID + 1;
}


// Kontrollon qe usernamet mos te jen te njejta
int ekzistonUsername(const char *username) {
    FILE *fp = fopen("perdorues.dat", "rb");
    if (fp == NULL) {
        return 0;
    }

    Perdorues p;
    while (fread(&p, sizeof(Perdorues), 1, fp)) {
        if (strcmp(p.username, username) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}
// Shfaq te gjithe perdoruesit me ID, username dhe rolin 
void shfaqPerdoruesit()
{
    FILE *fp = fopen("perdorues.dat", "rb");
    if (fp == NULL) {
        printf("Gabim ne hapjen e perdorues.dat!\n");
        return; }

    Perdorues p;
    printf("\n--- LISTA E PERDORUESVE ---\n");
    printf("%-4s %-15s %s\n", "ID", "Username", "Roli");
    while (fread(&p, sizeof p, 1, fp))
        printf("%-4d %-15s %s\n", p.id, p.username, p.roli);

    fclose(fp);
}
//Shfaq mesuesit
void shfaqMesuesit() {
    FILE *fp = fopen("perdorues.dat", "rb");
    if (fp == NULL) {
        printf("Gabim në hapjen e skedarit të përdoruesve!\n");
        return;
    }

    Perdorues p;
    printf("\n---Lista e mesuesve ekzistues---\n");
    while (fread(&p, sizeof(Perdorues), 1, fp)) {
        if (strcmp(p.roli, "mesues") == 0) {
            printf("ID: %d Username: %s\n", p.id, p.username);
        }
    }

    fclose(fp);
}
//shfaq t gjitha kurset
void shfaqTeGjithaKurset() {
    FILE *fp = fopen("kurse.dat", "rb");
    if (fp == NULL) {
        printf("Gabim ne hapjen e skedarit te kurseve!\n");
        return;
    }

    Kurs k;
    printf("\n--- Lista e Kurseve ---\n");
    while (fread(&k, sizeof(Kurs), 1, fp)) {
        printf("ID: %d | Kursi: %s\n", k.idKurs, k.emriKurs);
    }

    fclose(fp);
}

/* ======= Funksionet per perdoruesit ======= */

// Shto perdorues
void shtoPerdorues() {
    FILE *fp = fopen("perdorues.dat", "ab");
    if (fp == NULL) {
        printf("Gabim ne hapjen e skedarit!\n");
        return;
    }

    Perdorues p;
    p.id = gjeneroID();

    int zgjedhje;
    printf("Shto perdorues\n");
    printf("\nZgjidh rolin e perdoruesit:\n");
    printf("1. Mesues\n");
    printf("2. Nxenes\n");
    printf("Zgjedhja: ");
    scanf("%d", &zgjedhje);

    if (zgjedhje == 1) {
        strcpy(p.roli, "mesues");
    } else if (zgjedhje == 2) {
        strcpy(p.roli, "nxenes");
    } else {
        printf("Zgjedhje e pavlefshme!\n");
        fclose(fp);
        return;
    }

    do {
        printf("Vendos username: ");
        scanf("%49s", p.username);

        if (ekzistonUsername(p.username)) {
            printf("Ky username ekziston! Provo nje tjeter.\n");
        }
    } while (ekzistonUsername(p.username));

    printf("Vendos password: ");
    scanf("%49s", p.password);

    fwrite(&p, sizeof(Perdorues), 1, fp);
    fclose(fp);

    printf("\nPerdoruesi u shtua me sukses!\n");
}


//Fshirja kaskad nxenes-rregjistrim
void fshiRegjistrimetENxenesit(int idNxenes) {
    FILE *fp = fopen("regjistrime.dat", "rb");
    FILE *fpTemp = fopen("temp.dat", "wb");

    if (fp == NULL || fpTemp == NULL) {
        printf("Gabim ne hapjen e skedarit te regjistrimeve!\n");
        return;
    }

    Regjistrim r; // struktura qe ruan id e nxenesit dhe id e kursit

    while (fread(&r, sizeof(Regjistrim), 1, fp)) {
        if (r.idNxenes != idNxenes) {
            fwrite(&r, sizeof(Regjistrim), 1, fpTemp);
        }
    }

    fclose(fp);
    fclose(fpTemp);

    remove("regjistrime.dat");
    rename("temp.dat", "regjistrime.dat");

    printf("Te gjitha regjistrimet e nxenesit u fshine.\n");
}
 //Fshirja kaskad mesues-kurs
 void fshiKursetEMesuesit(int idMesues) {
    FILE *fp = fopen("kurse.dat", "rb");
    FILE *fpTemp = fopen("temp.dat", "wb");

    if (fp == NULL || fpTemp == NULL) {
        printf("Gabim ne hapjen e skedarit te kurseve!\n");
        return;
    }

    Kurs k; // struktura qe ruan id, emer kursi, idMesues

    while (fread(&k, sizeof(Kurs), 1, fp)) {
        if (k.idMesues != idMesues) {
            fwrite(&k, sizeof(Kurs), 1, fpTemp);
        }
    }

    fclose(fp);
    fclose(fpTemp);

    remove("kurse.dat");
    rename("temp.dat", "kurse.dat");

    printf("Te gjitha kurset e mesuesit u fshine.\n");
}
//Fshi perdorues {
void fshiPerdorues () {
    shfaqPerdoruesit();
    int id;
    printf("\nVendos ID e perdoruesit per te fshire: ");
    scanf("%d", &id);

    FILE *fp = fopen("perdorues.dat", "rb");
    FILE *fpTemp = fopen("temp.dat", "wb");
    if (fp == NULL || fpTemp == NULL) {
        printf("Gabim ne hapjen e skedarit!\n");
        return;
    }

    Perdorues p;
    int ekziston = 0;

    while (fread(&p, sizeof(Perdorues), 1, fp)) {
        if (p.id != id) {
            fwrite(&p, sizeof(Perdorues), 1, fpTemp);
        } else {
            ekziston = 1;
            if (strcmp(p.roli, "nxenes") == 0) {
                fshiRegjistrimetENxenesit(id);
            } else if (strcmp(p.roli, "mesues") == 0) {
                fshiKursetEMesuesit(id);
            }
        }
    }

    fclose(fp);
    fclose(fpTemp);

    remove("perdorues.dat");
    rename("temp.dat", "perdorues.dat");

    if (ekziston) {
        printf("\nPerdoruesi u fshi me sukses!\n");
    } else {
        printf("\nPerdoruesi me ID te dhene nuk ekziston!\n");
    }
}

// Modifiko perdorues
void modifikoPerdorues() {
    shfaqPerdoruesit();
    int id;
    printf("\nVendos ID e perdoruesit per te modifikuar: ");
    scanf("%d", &id);

    FILE *fp = fopen("perdorues.dat", "rb+");
    if (fp == NULL) {
        printf("Gabim ne hapjen e skedarit!\n");
        return;
    }

    Perdorues p;
    int gjetur = 0;

    while (fread(&p, sizeof(Perdorues), 1, fp)) {
        if (p.id == id) {
            printf("\nPerdoruesi aktual:\n");
            printf("Username: %s\n", p.username);
            printf("Password: %s\n", p.password);
            printf("Roli: %s\n", p.roli);

            printf("\nVendos username te ri: ");
            scanf("%s", p.username);

            printf("Vendos password te ri: ");
            scanf("%s", p.password);

            printf("Vendos rolin e ri (administrator/mesues/nxenes): ");
            scanf("%s", p.roli);

            fseek(fp, -sizeof(Perdorues), SEEK_CUR);
            fwrite(&p, sizeof(Perdorues), 1, fp);

            gjetur = 1;
            printf("\nPerdoruesi u modifikua me sukses!\n");
            break;
        }
    }

    if (!gjetur) {
        printf("\nPerdoruesi me ID te dhene nuk ekziston!\n");
    }

    fclose(fp);
}



// ======= Funksionet per kurset =======

 // Shto kurs nga administratori
void shtoKursAdmin()
{
    FILE *fp = fopen("kurse.dat", "ab");
    if (fp == NULL) {
        printf("Gabim ne hapjen e skedarit per kurset!\n");
        return;
    }

    Kurs k;
    k.idKurs = gjeneroIDKurs();

    printf("\n-- Shto kurs --\n");
    printf("Emri i kursit: ");
    scanf(" %[^\n]", k.emriKurs);

    printf("Pershkrimi (max %zu kar.): ", sizeof k.pershkrim - 1);
    scanf(" %[^\n]", k.pershkrim);

    shfaqMesuesit();
    printf("ID e mesuesit: ");
    scanf("%d", &k.idMesues);

    printf("Sa lende shton? (1-%d): ", MAX_LENDE);
    scanf("%d", &k.nrLendet);

    if (k.nrLendet < 1 || k.nrLendet > MAX_LENDE) {
        printf("Numer i pavlefshem lendes!\n");
        fclose(fp);
        return;
    }

    for (int i = 0; i < k.nrLendet; ++i) {
        printf("Emri i lendes %d: ", i + 1);
        scanf(" %[^\n]", k.lendet[i]);
    }

    fwrite(&k, sizeof k, 1, fp);
    fclose(fp);

    printf("\nKursi u shtua me sukses (ID mesuesi: %d)!\n", k.idMesues);
}

// Shto kurs nga mesuesi
void shtoKursMesues(int idMesues)
{
    FILE *fp = fopen("kurse.dat", "ab");
    if (fp == NULL) { printf("Gabim ne hapjen e skedarit per kurset!\n"); return; }

    Kurs k;
    k.idKurs   = gjeneroIDKurs();
    k.idMesues = idMesues;   

    printf("\n-- Shto kurs (nga mesuesi) --\n");

    printf("Emri i kursit: ");
    scanf(" %[^\n]", k.emriKurs);

    printf("Pershkrimi (max %zu kar.): ", sizeof k.pershkrim - 1);
    scanf(" %[^\n]", k.pershkrim);

    printf("Sa lende do shtosh? (1-%d): ", MAX_LENDE);
    scanf("%d", &k.nrLendet);

    if (k.nrLendet < 1 || k.nrLendet > MAX_LENDE) {
        printf("Numer i pavlefshem lendes!\n");
        fclose(fp);
        return;
    }

    for (int i = 0; i < k.nrLendet; ++i) {
        printf("Emri i lendes %d: ", i + 1);
        scanf(" %[^\n]", k.lendet[i]);
    }

    fwrite(&k, sizeof k, 1, fp); // E ruajme ne skedar
    fclose(fp);

    printf("\nKursi u shtua me sukses!\n");
}

//Fshi kurse nga administratori
void fshiKursAdmin()
{
    shfaqTeGjithaKurset();          /* shfaq listen perpara fshirjes */

    FILE *fp     = fopen("kurse.dat", "rb");
    FILE *fpTemp = fopen("temp.dat",  "wb");
    if (!fp || !fpTemp) {
        printf("Gabim ne hapjen e skedareve!\n");
        return;
    }

    int idFshi;
    printf("\nVendos ID e kursit qe deshiron te fshish: ");
    scanf("%d", &idFshi);

    Kurs k;
    int  gjetur = 0;

    while (fread(&k, sizeof k, 1, fp)) {
        if (k.idKurs == idFshi) {
            gjetur = 1;           /* mos e kopjo kete rekord ne temp */
            continue;
        }
        fwrite(&k, sizeof k, 1, fpTemp);
    }

    fclose(fp);
    fclose(fpTemp);

    remove("kurse.dat");
    rename("temp.dat", "kurse.dat");

    if (gjetur)
        printf("Kursi u fshi me sukses.\n");
    else
        printf("Nuk u gjet asnje kurs me ate ID.\n");
}

// Fshi kurse nga mesuesi
void fshiKursMesues(int idMesues)
{
    FILE *fp = fopen("kurse.dat", "rb");
    if (!fp) {
        printf("Gabim ne hapjen e skedarit te kurseve!\n");
        return;
    }

    Kurs k;
    int kaKurse = 0;

    printf("\n--- Kurset e tua ---\n");
    while (fread(&k, sizeof k, 1, fp)) {
        if (k.idMesues == idMesues) {
            printf("ID: %d | Kursi: %s\n", k.idKurs, k.emriKurs);
            kaKurse = 1;
        }
    }
    fclose(fp);

    if (!kaKurse) {
        printf("Nuk ke kurse per te fshire.\n");
        return;
    }

    int idFshi;
    printf("\nVendos ID e kursit qe deshiron te fshish: ");
    scanf("%d", &idFshi);

    FILE *fpRead = fopen("kurse.dat", "rb");
    FILE *fpTemp = fopen("temp.dat", "wb");
    if (!fpRead || !fpTemp) {
        printf("Gabim ne hapjen e skedareve!\n");
        return;
    }

    int gjetur = 0;

    while (fread(&k, sizeof k, 1, fpRead)) {
        if (k.idKurs == idFshi && k.idMesues == idMesues) {
            gjetur = 1;      /* mos e kopjo kete rekord */
            continue;
        }
        fwrite(&k, sizeof k, 1, fpTemp);
    }

    fclose(fpRead);
    fclose(fpTemp);

    remove("kurse.dat");
    rename("temp.dat", "kurse.dat");

    if (gjetur)
        printf("Kursi u fshi me sukses.\n");
    else
        printf("Nuk u gjet kurs me ate ID ose nuk te perket ty.\n");
}

// Modifiko kurs nga administratori
void modifikoKursAdmin()
{
    shfaqTeGjithaKurset();

    FILE *fpIn  = fopen("kurse.dat", "rb");
    FILE *fpTmp = fopen("temp.dat", "wb");
    if (!fpIn || !fpTmp) {
        printf("Gabim ne hapjen e skedareve!\n");
        return;
    }

    int idMod;
    printf("\nID e kursit per modifikim: ");
    scanf("%d", &idMod);

    Kurs k;
    int  gjetur = 0;
    char pergj[4];

    while (fread(&k, sizeof k, 1, fpIn))
    {
        if (k.idKurs == idMod) {
            gjetur = 1;

            /*  Ndrysho emrin */
            printf("Emri aktual: %s\n", k.emriKurs);
            printf("Ndrysho emrin? (po/jo): ");
            scanf("%3s", pergj);
            if (!strcmp(pergj, "po")) {
                printf("Emri i ri: ");
                scanf(" %[^\n]", k.emriKurs);
            }

            /*  Ndrysho pershkrimin */
            printf("Pershkrimi aktual: %s\n", k.pershkrim);
            printf("Ndrysho pershkrimin? (po/jo): ");
            scanf("%3s", pergj);
            if (!strcmp(pergj, "po")) {
                printf("Pershkrimi i ri: ");
                scanf(" %[^\n]", k.pershkrim);
            }

            /* Shto lende */
            printf("Shto lende? (po/jo): ");
            scanf("%3s", pergj);
            if (!strcmp(pergj, "po")) {
                int sa;
                printf("Sa lende te reja? ");
                scanf("%d", &sa);
                if (k.nrLendet + sa > MAX_LENDE) {
                    printf("Tejkalon kufirin (%d) – s'u shtuan lende.\n", MAX_LENDE);
                } else {
                    for (int i = 0; i < sa; ++i) {
                        printf("Emri i lendes se re %d: ", i + 1);
                        scanf(" %[^\n]", k.lendet[k.nrLendet]);
                        k.nrLendet++;
                    }
                }
            }

            /* Fshi lende */
            printf("Fshi lende? (po/jo): ");
            scanf("%3s", pergj);
            while (!strcmp(pergj, "po") && k.nrLendet > 0) {
                for (int j = 0; j < k.nrLendet; ++j)
                    printf("%d) %s\n", j + 1, k.lendet[j]);

                int idx;
                printf("Indeks per fshirje (0 dalje): ");
                scanf("%d", &idx);

                if (idx == 0) break;
                if (idx < 1 || idx > k.nrLendet) {
                    printf("Indeks i pavlefshem!\n");
                } else {
                    for (int j = idx - 1; j < k.nrLendet - 1; ++j)
                        strcpy(k.lendet[j], k.lendet[j + 1]);
                    k.nrLendet--;
                    printf("Lenda u fshi.\n");
                }

                if (k.nrLendet > 0) {
                    printf("Fshi lende tjeter? (po/jo): ");
                    scanf("%3s", pergj);
                }
            }
        }

        fwrite(&k, sizeof k, 1, fpTmp);   /* ruan rekordin (me ose pa ndryshim) */
    }

    fclose(fpIn);
    fclose(fpTmp);
    remove("kurse.dat");
    rename("temp.dat", "kurse.dat");

    if (gjetur)
        printf("Kursi u modifikua me sukses!\n");
    else
        printf("Kursi me ate ID nuk u gjet.\n");
}

// Modifiko kurs nga mesuesi
void modifikoKursMesues(int idMesues)
{
    /* 1. Shfaq kurset e mesuesit */
    FILE *fp = fopen("kurse.dat", "rb");
    if (!fp) { printf("Gabim ne hapjen e kurse.dat!\n"); return; }

    Kurs k; int ka = 0;
    printf("\n--- Kurset e tua ---\n");
    while (fread(&k, sizeof k, 1, fp))
        if (k.idMesues == idMesues) {
            printf("ID: %d | %s\n", k.idKurs, k.emriKurs);
            ka = 1;
        }
    fclose(fp);
    if (!ka) { printf("Nuk ke kurse per te modifikuar.\n"); return; }

    int idMod;
    printf("\nID e kursit qe do modifikosh: ");
    scanf("%d", &idMod); getchar();           /* konsumon '\n' */

    FILE *in  = fopen("kurse.dat", "rb");
    FILE *out = fopen("temp.dat",  "wb");
    if (!in || !out) { printf("Gabim ne skedare!\n"); return; }

    int  gjetur = 0;
    char pergj[4];

    while (fread(&k, sizeof k, 1, in))
    {
        if (k.idKurs == idMod && k.idMesues == idMesues) {
            gjetur = 1;

            /* Ndrysho emrin  */
            printf("Emri aktual: %s\n", k.emriKurs);
            printf("Ndrysho emrin? (po/jo): ");
            scanf("%3s", pergj); getchar();
            if (!strcmp(pergj, "po")) {
                printf("Emri i ri: ");
                scanf(" %[^\n]", k.emriKurs);
            }

            /*  Ndrysho pershkrimin  */
            printf("Pershkrimi aktual: %s\n", k.pershkrim);
            printf("Ndrysho pershkrimin? (po/jo): ");
            scanf("%3s", pergj); getchar();
            if (!strcmp(pergj, "po")) {
                printf("Pershkrimi i ri: ");
                scanf(" %[^\n]", k.pershkrim);
            }

            /*  Shto lende  */
            printf("Shto lende? (po/jo): ");
            scanf("%3s", pergj); getchar();
            if (!strcmp(pergj, "po")) {
                int sa;
                printf("Sa lende te reja? ");
                scanf("%d", &sa); getchar();
                if (k.nrLendet + sa > MAX_LENDE)
                    printf("Tejkalon kufirin %d. S'u shtuan lende.\n", MAX_LENDE);
                else
                    for (int i = 0; i < sa; ++i) {
                        printf("Emri i lendes se re %d: ", i + 1);
                        scanf(" %[^\n]", k.lendet[k.nrLendet]);
                        k.nrLendet++;
                    }
            }

            /*  Fshi lende  */
            printf("Fshi lende? (po/jo): ");
            scanf("%3s", pergj); getchar();
            while (!strcmp(pergj, "po") && k.nrLendet > 0) {
                for (int j = 0; j < k.nrLendet; ++j)
                    printf("%d) %s\n", j + 1, k.lendet[j]);

                int idx;
                printf("Indeks per fshirje (0 dalje): ");
                scanf("%d", &idx); getchar();

                if (idx == 0) break;
                if (idx < 1 || idx > k.nrLendet) {
                    printf("Indeks i pavlefshem!\n");
                } else {
                    for (int j = idx - 1; j < k.nrLendet - 1; ++j)
                        strcpy(k.lendet[j], k.lendet[j + 1]);
                    k.nrLendet--;
                    printf("Lenda u fshi.\n");
                }
                if (k.nrLendet > 0) {
                    printf("Fshi lende tjeter? (po/jo): ");
                    scanf("%3s", pergj); getchar();
                }
            }
        }

        fwrite(&k, sizeof k, 1, out);   /* ruaj rekordin (me ose pa ndryshim) */
    }

    fclose(in); fclose(out);
    remove("kurse.dat");
    rename("temp.dat", "kurse.dat");

    if (gjetur)
        printf("Kursi u modifikua me sukses!\n");
    else
        printf("Nuk u gjet kurs qe te perket ose ID e pavlefshme.\n");
}




/* ======= Funksion per Login qe kthen ID ======= */
int zgjedhRolinDheLogIn() {
    FILE *fp = fopen("perdorues.dat", "rb");
    if (fp == NULL) {
        printf("Gabim ne hapjen e skedarit per login!\n");
        return 0;
    }

    char roli[20], username[50], password[50];
    int zgjedhje;

    printf("\nZgjidh rolin për login:\n");
    printf("1. Administrator\n");
    printf("2. Mesues\n");
    printf("3. Nxenes\n");
    printf("Zgjedhja: ");
    scanf("%d", &zgjedhje);

    if (zgjedhje == 1) strcpy(roli, "administrator");
    else if (zgjedhje == 2) strcpy(roli, "mesues");
    else if (zgjedhje == 3) strcpy(roli, "nxenes");
    else {
        printf("Zgjedhje e pavlefshme!\n");
        fclose(fp);
        return 0;
    }

    printf("Vendos username: ");
    scanf("%49s", username);
    printf("Vendos password: ");
    scanf("%49s", password);

    Perdorues p;
    while (fread(&p, sizeof(Perdorues), 1, fp)) {
        if (strcmp(p.roli, roli) == 0 &&
            strcmp(p.username, username) == 0 &&
            strcmp(p.password, password) == 0) {
            fclose(fp);
            return p.id;  // Kthen ID-n e perdoruesit qe beri login
        }
    }

    fclose(fp);
    printf("\nGabim ne login! Provo perseri.\n");
    return 0;  // login deshtoi
}

/* ===== Funksioni per regjistrimin e nxenesit ne kurs ===== */
void regjistroNxenesNeKurs(int idNxenes)
{
    shfaqTeGjithaKurset();

    FILE *fpK = fopen("kurse.dat", "rb");
    if (!fpK) {
        printf("Gabim ne hapjen e kurse.dat!\n");
        return;
    }

    Kurs k;
    int idZgjedhur;
    printf("\nVendos ID e kursit ku do te regjistrohesh: ");
    scanf("%d", &idZgjedhur);

    // Kontrollojme nese nxenesi eshte regjistruar me pare ne kete kurs 
    FILE *fpReg = fopen("regjistrime.dat", "rb");
    if (fpReg) {
        Regjistrim r;
        while (fread(&r, sizeof r, 1, fpReg))
            if (r.idNxenes == idNxenes && r.idKurs == idZgjedhur) {
                printf("\nJe i regjistruar tashme ne kete kurs!\n");
                fclose(fpReg);
                fclose(fpK);
                return;
            }
        fclose(fpReg);
    }

    // Gjejme kursin per te marre numrin e lendeve 
    int nrLendet = 0;
    while (fread(&k, sizeof k, 1, fpK))
        if (k.idKurs == idZgjedhur) {
            nrLendet = k.nrLendet;
            break;
        }
    fclose(fpK);

    if (nrLendet == 0) {
        printf("Kursi nuk u gjet ose nuk ka lende.\n");
        return;
    }

    // Krijojme regjistrimin
    Regjistrim r;
    r.idNxenes = idNxenes;
    r.idKurs   = idZgjedhur;
    r.progres  = 0;
    for (int i = 0; i < MAX_LENDE; ++i) r.tickLendeve[i] = 0;

    FILE *fpRegShkruaj = fopen("regjistrime.dat", "ab");
    if (!fpRegShkruaj) {
        printf("Gabim ne hapjen e regjistrime.dat!\n");
        return;
    }

    fwrite(&r, sizeof r, 1, fpRegShkruaj);
    fclose(fpRegShkruaj);

    printf("\nU regjistrove me sukses ne kursin me ID %d!\n", idZgjedhur);
}


/* ===== Ticko lendet dhe perditeso progresin ===== */
void tickLende(int idNxenes)
{
    FILE *fpReg = fopen("regjistrime.dat", "rb+");
    FILE *fpK   = fopen("kurse.dat",      "rb");
    if (!fpReg || !fpK) {
        printf("Gabim ne hapjen e skedareve.\n");
        if (fpReg) fclose(fpReg);
        if (fpK)   fclose(fpK);
        return;
    }

    shfaqTeGjithaKurset();
    int idKurs;
    printf("\nVendos ID e kursit per te shenuar lendet e perfunduara: ");
    scanf("%d", &idKurs);

    Regjistrim r;
    long pos;
    int gjetur = 0;

    while ((pos = ftell(fpReg)), fread(&r, sizeof r, 1, fpReg))
        if (r.idNxenes == idNxenes && r.idKurs == idKurs) {
            gjetur = 1;

            Kurs k;
            rewind(fpK);
            while (fread(&k, sizeof k, 1, fpK))
                if (k.idKurs == idKurs) {

                    printf("\n--- Lendet e kursit ---\n");
                    for (int i = 0; i < k.nrLendet; ++i)
                        printf("%d. %s [%c]\n",
                               i + 1, k.lendet[i],
                               r.tickLendeve[i] ? 'X' : ' ');

                    int n, nrTick = 0;
                    printf("\nVendos numrin e lendeve qe ke perfunduar (0 per dalje): ");
                    scanf("%d", &n);

                    for (int i = 0; i < n; ++i) {
                        int idx;
                        printf("Indeks i lendes (1-%d): ", k.nrLendet);
                        scanf("%d", &idx);
                        if (idx >= 1 && idx <= k.nrLendet)
                            r.tickLendeve[idx - 1] = 1;
                    }

                    for (int i = 0; i < k.nrLendet; ++i)
                        if (r.tickLendeve[i]) nrTick++;

                    r.progres = (nrTick * 100) / k.nrLendet;
                    fseek(fpReg, pos, SEEK_SET);
                    fwrite(&r, sizeof r, 1, fpReg);

                    printf("\nProgresi u perditesua: %d%%\n", r.progres);
                    break;
                }
            break;
        }

    if (!gjetur)
        printf("\nNuk u gjet regjistrimi ne kete kurs.\n");

    fclose(fpReg);
    fclose(fpK);
}

/* ===== Shfaq progresin ===== */
void shfaqProgresin(int idNxenes)
{
    FILE *fp  = fopen("regjistrime.dat", "rb");
    FILE *fpK = fopen("kurse.dat",       "rb");
    if (!fp || !fpK) {
        printf("Gabim ne hapjen e skedareve.\n");
        if (fp)  fclose(fp);
        if (fpK) fclose(fpK);
        return;
    }

    Regjistrim r;
    Kurs k;

    printf("\n--- Progresi juaj ne kurse ---\n");

    while (fread(&r, sizeof r, 1, fp))
        if (r.idNxenes == idNxenes) {
            rewind(fpK);
            while (fread(&k, sizeof k, 1, fpK))
                if (k.idKurs == r.idKurs) {
                    printf("Kursi: %s | Progresi: %d%%\n",
                           k.emriKurs, r.progres);
                    break;
                }
        }

    fclose(fp);
    fclose(fpK);
}

// Kontrollon nese admini eshte perdoruesi i vetem(atehere ai do te shtoje perdorues te tjere)
int kaVetemAdmin(void)
{
    FILE *fp = fopen("perdorues.dat", "rb");
    if (!fp) return 1;                 /* nese skedari mungon */

    int count = 0;
    Perdorues p;
    while (fread(&p, sizeof p, 1, fp))
        count++;

    fclose(fp);
    return (count <= 1);               /* vetem admini */
}


/* ======= Funksionet per menute ======= */
void menuAdmin() {
    int zgjedhje;
    do {
        printf("\n--- MENU ADMINISTRATOR ---\n");
        printf("1. Menaxho perdoruesit\n");
        printf("2. Menaxho kurset\n");
        printf("3. Log out\n");
        printf("Zgjedhja: ");
        scanf("%d", &zgjedhje);

        switch (zgjedhje) {
            case 1:
           printf("\n--- Menaxhim i perdoruesve ---\n");
           printf("1.Shto perdorues\n");
           printf("2. Fshi perdorues\n");
           printf("3. Modifiko perdorues\n");
           printf("Zgjedhja: ");
           int opsion;
           scanf("%d", &opsion);
            if (opsion == 1) {
               shtoPerdorues();
            } else if (opsion == 2) {
               fshiPerdorues();
            } else if (opsion ==3) {
               modifikoPerdorues();
            } else {
              printf("Zgjedhje e pavlefshme!\n");
            }
                break;
            case 2:
           printf("\n--- Menaxhim i kurseve ---\n");
           printf("1.Shto kurs\n");
           printf("2. Fshi kurs\n");
           printf("3. Modifiko kurs\n");
           printf("Zgjedhja: ");
           int opsion2;
           scanf("%d", &opsion2);
            if (opsion2 == 1) {
               shtoKursAdmin();
            } else if (opsion2 == 2) {
               fshiKursAdmin();
            } else if (opsion2 ==3) {
               modifikoKursAdmin();
            } else {
              printf("Zgjedhje e pavlefshme!\n");
            }
                break;
            case 3:
                printf("Duke dale nga llogaria...\n");
                break;
            default:
                printf("Zgjedhje e pavlefshme!\n");
        }
    } while (zgjedhje != 3);
}

void menuMesues(int idMesues) {
    int zgjedhje;
    do {
        printf("\n--- MENU MESUES ---\n");
        printf("1. Menaxho kurset\n");
        printf("2. Log out\n");
        printf("Zgjedhja: ");
        scanf("%d", &zgjedhje);

        switch (zgjedhje) {
            case 1:
           printf("\n--- Menaxhimi i kurseve ---\n");
           printf("1.Shto kurs\n");
           printf("2. Fshi kurs\n");
           printf("3. Modifiko kurs\n");
           printf("Zgjedhja: ");
           int opsion;
           scanf("%d", &opsion);
            if (opsion == 1) {
                shtoKursMesues(idMesues);
            } else if (opsion == 2) {
               fshiKursMesues(idMesues);
            } else if (opsion ==3) {
               modifikoKursMesues(idMesues);
            } else {
              printf("Zgjedhje e pavlefshme!\n");
            }
                break;
            case 2:
                printf("Duke dale nga llogaria...\n");
                break;
            default:
                printf("Zgjedhje e pavlefshme!\n");
        }
    } while (zgjedhje != 2);
}

void menuNxenes(int idNxenes) {
    int zgjedhje;
    do {
        printf("\n--- MENU NXENES ---\n");
        printf("1. Regjistrohu ne kurs\n");
        printf("2. Ticko lendet e perfunduara\n");
        printf("3.Shfaq progresin\n");
        printf("4. Log out\n");
        printf("Zgjedhja: ");
        scanf("%d", &zgjedhje);

        switch (zgjedhje) {
            case 1:
                regjistroNxenesNeKurs(idNxenes);
                break;
            case 2:
                 tickLende(idNxenes);
                break;
            case 3:
                shfaqProgresin(idNxenes);
                break;
            case 4:
                printf("Duke dale nga llogaria...\n");
                break;
            default:
                printf("Zgjedhje e pavlefshme!\n");
        }
    } while (zgjedhje != 4);
}



/* ======= Main Programi ======= */
int main(void)
{ remove("perdorues.dat");
    remove("kurse.dat");
    remove("regjistrime.dat");
    kontrolloSkedarin();               // krijon adminin nese mungon

    if (kaVetemAdmin()) {   
        char pergjigje[5];

        do {
            shtoPerdorues();           // admini shton te tjeret
            printf("\nShto perdorues tjeter? (po/jo): ");
            scanf("%4s", pergjigje);
        } while (strcmp(pergjigje, "po") == 0);

        do {
            shtoKursAdmin();           // admini shton kurset
            printf("\nShto kurs tjeter? (po/jo): ");
            scanf("%4s", pergjigje);
        } while (strcmp(pergjigje, "po") == 0);
    }

// LOGIN derisa të jete i sakte
    int idPerdoruesi;
    do {
        idPerdoruesi = zgjedhRolinDheLogIn();   
    } while (idPerdoruesi == 0);

// Hapen menute perkatese
    FILE *fp = fopen("perdorues.dat", "rb");
    if (!fp) { puts("Gabim në perdorues.dat"); return 0; }

    Perdorues p;
    while (fread(&p, sizeof p, 1, fp)) {
        if (p.id == idPerdoruesi) {
            if      (!strcmp(p.roli, "administrator"))
                menuAdmin();
            else if (!strcmp(p.roli, "mesues"))
                menuMesues(idPerdoruesi);
            else if (!strcmp(p.roli, "nxenes"))
                menuNxenes(idPerdoruesi);
            break;                      
        }
    }
    fclose(fp);

    puts("\nProgrami u mbyll. Mirupafshim!");
    return 0;
}
