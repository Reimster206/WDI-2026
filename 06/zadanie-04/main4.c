#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PILKARZY   20
#define MAX_DRUZYN      4
#define MAX_MECZOW      6
#define MAX_W_DRUZYNIE  5
#define DL_NAZWY       32
#define DL_POWODU      64

typedef enum { TRAMPKARZ, JUNIOR, SENIOR } kategoria;
typedef enum { ZAPLANOWANY, ROZEGRANY, ODWOLANY } stan_meczu;
typedef enum { WYGRANA, PRZEGRANA, REMIS } rezultat;

typedef struct {
    char imie[DL_NAZWY];
    char nazwisko[DL_NAZWY];
    int wiek;
    kategoria kat;
    int druzyna;
    int uzywany;
} pilkarz;

typedef struct {
    char nazwa[DL_NAZWY];
    kategoria kat;
    int pilkarze[MAX_W_DRUZYNIE];
    int liczba;
    int uzywana;
} druzyna;

typedef struct {
    int d1, d2;
    stan_meczu stan;
    union {
        struct { int g1, g2; } wynik;
        char powod[DL_POWODU];
    } dane;
    int uzywany;
} mecz;

typedef struct {
    kategoria kat;
    int druzyny[MAX_DRUZYN];
    int liczba_druzyn;
    int mecze[MAX_MECZOW];
    int liczba_meczow;
    int utworzona;
    int wygenerowana;
} liga;

static pilkarz g_pilkarze[MAX_PILKARZY];
static druzyna g_druzyny[MAX_DRUZYN];
static mecz    g_mecze[MAX_MECZOW];
static liga    g_liga;

static const char *nazwa_kategorii(kategoria k) {
    switch (k) {
        case TRAMPKARZ: return "TRAMPKARZ";
        case JUNIOR:    return "JUNIOR";
        default:        return "SENIOR";
    }
}

static const char *nazwa_stanu(stan_meczu s) {
    switch (s) {
        case ZAPLANOWANY: return "ZAPLANOWANY";
        case ROZEGRANY:   return "ROZEGRANY";
        default:          return "ODWOLANY";
    }
}

static const char *nazwa_rezultatu(rezultat r) {
    switch (r) {
        case WYGRANA:   return "WYGRANA";
        case PRZEGRANA: return "PRZEGRANA";
        default:        return "REMIS";
    }
}

static int wiek_poprawny(int wiek) {
    return wiek >= 10;
}

static kategoria kategoria_z_wieku(int wiek) {
    if (wiek <= 14) return TRAMPKARZ;
    if (wiek <= 18) return JUNIOR;
    return SENIOR;
}

static rezultat rezultat_pierwszej(int g1, int g2) {
    if (g1 > g2) return WYGRANA;
    if (g1 < g2) return PRZEGRANA;
    return REMIS;
}

static void wczytaj_tekst(const char *zachieta, char *bufor, int n) {
    for (;;) {
        printf("%s", zachieta);
        if (fgets(bufor, n, stdin) == NULL) {
            printf("\nKoniec danych wejsciowych.\n");
            exit(0);
        }
        char *nl = strchr(bufor, '\n');
        if (nl != NULL) {
            *nl = '\0';
        } else {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
            }
        }
        if (bufor[0] != '\0') return;
        printf("  Wartosc nie moze byc pusta.\n");
    }
}

static int wczytaj_int(const char *zachieta, int min, int max) {
    char bufor[32];
    for (;;) {
        wczytaj_tekst(zachieta, bufor, (int)sizeof bufor);
        char *koniec;
        long v = strtol(bufor, &koniec, 10);
        if (*koniec == '\0' && v >= min && v <= max) return (int)v;
        printf("  Podaj liczbe calkowita z zakresu %d-%d.\n", min, max);
    }
}

static kategoria wczytaj_kategorie(void) {
    printf("  1 - TRAMPKARZ (10-14), 2 - JUNIOR (15-18), 3 - SENIOR (19+)\n");
    return (kategoria)(wczytaj_int("  Kategoria: ", 1, 3) - 1);
}

static void wypisz_pilkarza(pilkarz p, const char *nazwa_druzyny) {
    printf("%s %s, wiek %d, kategoria %s, druzyna: %s\n",
           p.imie, p.nazwisko, p.wiek, nazwa_kategorii(p.kat), nazwa_druzyny);
}

static void wypisz_druzyne(druzyna d, const pilkarz lista[]) {
    printf("%s (%s), pilkarze %d/%d:", d.nazwa, nazwa_kategorii(d.kat),
           d.liczba, MAX_W_DRUZYNIE);
    if (d.liczba == 0) printf(" brak");
    for (int i = 0; i < d.liczba; i++) {
        printf("%s %s %s", i > 0 ? "," : "",
               lista[d.pilkarze[i]].imie, lista[d.pilkarze[i]].nazwisko);
    }
    printf("\n");
}

static void wypisz_mecz(mecz m, const char *n1, const char *n2) {
    printf("%s vs %s - %s", n1, n2, nazwa_stanu(m.stan));
    switch (m.stan) {
        case ROZEGRANY:
            printf(", wynik %d:%d (dla %s: %s)", m.dane.wynik.g1, m.dane.wynik.g2,
                   n1, nazwa_rezultatu(rezultat_pierwszej(m.dane.wynik.g1, m.dane.wynik.g2)));
            break;
        case ODWOLANY:
            printf(", powod: %s", m.dane.powod);
            break;
        case ZAPLANOWANY:
            break;
    }
    printf("\n");
}

static void wypisz_mecz_globalny(int i) {
    wypisz_mecz(g_mecze[i], g_druzyny[g_mecze[i].d1].nazwa, g_druzyny[g_mecze[i].d2].nazwa);
}

static int liczba_pilkarzy(void) {
    int n = 0;
    for (int i = 0; i < MAX_PILKARZY; i++) n += g_pilkarze[i].uzywany;
    return n;
}

static int liczba_druzyn(void) {
    int n = 0;
    for (int i = 0; i < MAX_DRUZYN; i++) n += g_druzyny[i].uzywana;
    return n;
}

static int liczba_meczow(void) {
    int n = 0;
    for (int i = 0; i < MAX_MECZOW; i++) n += g_mecze[i].uzywany;
    return n;
}

static void lista_pilkarzy(void) {
    if (liczba_pilkarzy() == 0) {
        printf("Brak pilkarzy.\n");
        return;
    }
    for (int i = 0; i < MAX_PILKARZY; i++) {
        if (g_pilkarze[i].uzywany) {
            int dr = g_pilkarze[i].druzyna;
            printf("[%2d] ", i + 1);
            wypisz_pilkarza(g_pilkarze[i], dr >= 0 ? g_druzyny[dr].nazwa : "brak");
        }
    }
}

static void lista_druzyn(void) {
    if (liczba_druzyn() == 0) {
        printf("Brak druzyn.\n");
        return;
    }
    for (int i = 0; i < MAX_DRUZYN; i++) {
        if (g_druzyny[i].uzywana) {
            printf("[%d] ", i + 1);
            wypisz_druzyne(g_druzyny[i], g_pilkarze);
        }
    }
}

static void lista_meczow(void) {
    if (liczba_meczow() == 0) {
        printf("Brak meczow.\n");
        return;
    }
    for (int i = 0; i < MAX_MECZOW; i++) {
        if (g_mecze[i].uzywany) {
            printf("[%d] ", i + 1);
            wypisz_mecz_globalny(i);
        }
    }
}

static int wybierz_pilkarza(void) {
    if (liczba_pilkarzy() == 0) {
        printf("Brak pilkarzy.\n");
        return -1;
    }
    lista_pilkarzy();
    int i = wczytaj_int("Numer pilkarza: ", 1, MAX_PILKARZY) - 1;
    if (!g_pilkarze[i].uzywany) {
        printf("Nie ma pilkarza o takim numerze.\n");
        return -1;
    }
    return i;
}

static int wybierz_druzyne(const char *zachieta) {
    if (liczba_druzyn() == 0) {
        printf("Brak druzyn.\n");
        return -1;
    }
    lista_druzyn();
    int i = wczytaj_int(zachieta, 1, MAX_DRUZYN) - 1;
    if (!g_druzyny[i].uzywana) {
        printf("Nie ma druzyny o takim numerze.\n");
        return -1;
    }
    return i;
}

static int wybierz_mecz(void) {
    if (liczba_meczow() == 0) {
        printf("Brak meczow.\n");
        return -1;
    }
    lista_meczow();
    int i = wczytaj_int("Numer meczu: ", 1, MAX_MECZOW) - 1;
    if (!g_mecze[i].uzywany) {
        printf("Nie ma meczu o takim numerze.\n");
        return -1;
    }
    return i;
}

static void dodaj_pilkarza(void) {
    int slot = -1;
    for (int i = 0; i < MAX_PILKARZY; i++) {
        if (!g_pilkarze[i].uzywany) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        printf("Osiagnieto limit %d pilkarzy.\n", MAX_PILKARZY);
        return;
    }
    pilkarz p = {"", "", 0, TRAMPKARZ, -1, 1};
    wczytaj_tekst("Imie: ", p.imie, DL_NAZWY);
    wczytaj_tekst("Nazwisko: ", p.nazwisko, DL_NAZWY);
    for (;;) {
        p.wiek = wczytaj_int("Wiek (min. 10): ", 1, 100);
        if (wiek_poprawny(p.wiek)) break;
        printf("  System obsluguje pilkarzy od 10 lat.\n");
    }
    p.kat = kategoria_z_wieku(p.wiek);
    g_pilkarze[slot] = p;
    printf("Dodano pilkarza nr %d (%s).\n", slot + 1, nazwa_kategorii(p.kat));
}

static void edytuj_pilkarza(void) {
    int i = wybierz_pilkarza();
    if (i < 0) return;
    wczytaj_tekst("Nowe imie: ", g_pilkarze[i].imie, DL_NAZWY);
    wczytaj_tekst("Nowe nazwisko: ", g_pilkarze[i].nazwisko, DL_NAZWY);
    for (;;) {
        int wiek = wczytaj_int("Nowy wiek (min. 10): ", 1, 100);
        if (!wiek_poprawny(wiek)) {
            printf("  System obsluguje pilkarzy od 10 lat.\n");
            continue;
        }
        kategoria nowa = kategoria_z_wieku(wiek);
        int dr = g_pilkarze[i].druzyna;
        if (dr >= 0 && nowa != g_druzyny[dr].kat) {
            printf("  Nowy wiek zmienilby kategorie na %s, a druzyna jest w kategorii %s.\n"
                   "  Najpierw usun pilkarza z druzyny. Wiek bez zmian (%d).\n",
                   nazwa_kategorii(nowa), nazwa_kategorii(g_druzyny[dr].kat),
                   g_pilkarze[i].wiek);
            break;
        }
        g_pilkarze[i].wiek = wiek;
        g_pilkarze[i].kat = nowa;
        break;
    }
    int dr = g_pilkarze[i].druzyna;
    printf("Zapisano: ");
    wypisz_pilkarza(g_pilkarze[i], dr >= 0 ? g_druzyny[dr].nazwa : "brak");
}

static void usun_pilkarza(void) {
    int i = wybierz_pilkarza();
    if (i < 0) return;
    if (g_pilkarze[i].druzyna >= 0) {
        printf("Pilkarz jest w druzynie %s - najpierw usun go z druzyny.\n",
               g_druzyny[g_pilkarze[i].druzyna].nazwa);
        return;
    }
    g_pilkarze[i].uzywany = 0;
    printf("Usunieto pilkarza.\n");
}

static void utworz_druzyne(void) {
    int slot = -1;
    for (int i = 0; i < MAX_DRUZYN; i++) {
        if (!g_druzyny[i].uzywana) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        printf("Osiagnieto limit %d druzyn.\n", MAX_DRUZYN);
        return;
    }
    druzyna d = {"", TRAMPKARZ, {0}, 0, 1};
    wczytaj_tekst("Nazwa druzyny: ", d.nazwa, DL_NAZWY);
    d.kat = wczytaj_kategorie();
    g_druzyny[slot] = d;
    printf("Utworzono druzyne nr %d.\n", slot + 1);
}

static void dopisz_do_druzyny(void) {
    int d = wybierz_druzyne("Numer druzyny: ");
    if (d < 0) return;
    if (g_druzyny[d].liczba >= MAX_W_DRUZYNIE) {
        printf("Druzyna ma juz komplet %d pilkarzy.\n", MAX_W_DRUZYNIE);
        return;
    }
    int p = wybierz_pilkarza();
    if (p < 0) return;
    if (g_pilkarze[p].druzyna >= 0) {
        printf("Pilkarz nalezy juz do druzyny %s.\n", g_druzyny[g_pilkarze[p].druzyna].nazwa);
        return;
    }
    if (g_pilkarze[p].kat != g_druzyny[d].kat) {
        printf("Kategoria pilkarza (%s) rozni sie od kategorii druzyny (%s).\n",
               nazwa_kategorii(g_pilkarze[p].kat), nazwa_kategorii(g_druzyny[d].kat));
        return;
    }
    g_druzyny[d].pilkarze[g_druzyny[d].liczba] = p;
    g_druzyny[d].liczba++;
    g_pilkarze[p].druzyna = d;
    printf("Dopisano pilkarza do druzyny %s.\n", g_druzyny[d].nazwa);
}

static void usun_z_druzyny(void) {
    int d = wybierz_druzyne("Numer druzyny: ");
    if (d < 0) return;
    if (g_druzyny[d].liczba == 0) {
        printf("Druzyna jest pusta.\n");
        return;
    }
    for (int i = 0; i < g_druzyny[d].liczba; i++) {
        int p = g_druzyny[d].pilkarze[i];
        printf("  %d - %s %s\n", i + 1, g_pilkarze[p].imie, g_pilkarze[p].nazwisko);
    }
    int k = wczytaj_int("Ktorego pilkarza usunac: ", 1, g_druzyny[d].liczba) - 1;
    g_pilkarze[g_druzyny[d].pilkarze[k]].druzyna = -1;
    for (int i = k; i < g_druzyny[d].liczba - 1; i++) {
        g_druzyny[d].pilkarze[i] = g_druzyny[d].pilkarze[i + 1];
    }
    g_druzyny[d].liczba--;
    printf("Usunieto pilkarza z druzyny.\n");
}

static void utworz_mecz(void) {
    int slot = -1;
    for (int i = 0; i < MAX_MECZOW; i++) {
        if (!g_mecze[i].uzywany) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        printf("Osiagnieto limit %d meczow.\n", MAX_MECZOW);
        return;
    }
    if (liczba_druzyn() < 2) {
        printf("Potrzebne sa co najmniej dwie druzyny.\n");
        return;
    }
    int a = wybierz_druzyne("Pierwsza druzyna: ");
    if (a < 0) return;
    int b = wybierz_druzyne("Druga druzyna: ");
    if (b < 0) return;
    if (a == b) {
        printf("Mecz wymaga dwoch roznych druzyn.\n");
        return;
    }
    mecz m = {a, b, ZAPLANOWANY, {.wynik = {0, 0}}, 1};
    g_mecze[slot] = m;
    printf("Zaplanowano mecz nr %d.\n", slot + 1);
}

static void wpisz_wynik(void) {
    int i = wybierz_mecz();
    if (i < 0) return;
    if (g_mecze[i].stan != ZAPLANOWANY) {
        printf("Mecz ma juz stan koncowy (%s).\n", nazwa_stanu(g_mecze[i].stan));
        return;
    }
    int g1 = wczytaj_int("Gole pierwszej druzyny: ", 0, 99);
    int g2 = wczytaj_int("Gole drugiej druzyny: ", 0, 99);
    g_mecze[i].stan = ROZEGRANY;
    g_mecze[i].dane.wynik.g1 = g1;
    g_mecze[i].dane.wynik.g2 = g2;
    printf("Zapisano wynik %d:%d. Rezultat druzyny %s: %s\n", g1, g2,
           g_druzyny[g_mecze[i].d1].nazwa, nazwa_rezultatu(rezultat_pierwszej(g1, g2)));
}

static void odwolaj_mecz(void) {
    int i = wybierz_mecz();
    if (i < 0) return;
    if (g_mecze[i].stan != ZAPLANOWANY) {
        printf("Mecz ma juz stan koncowy (%s).\n", nazwa_stanu(g_mecze[i].stan));
        return;
    }
    char powod[DL_POWODU];
    wczytaj_tekst("Powod odwolania: ", powod, DL_POWODU);
    g_mecze[i].stan = ODWOLANY;
    strcpy(g_mecze[i].dane.powod, powod);
    printf("Mecz odwolany.\n");
}

static void utworz_lige(void) {
    if (g_liga.utworzona) {
        printf("Liga juz istnieje (kategoria %s).\n", nazwa_kategorii(g_liga.kat));
        return;
    }
    liga nowa = {TRAMPKARZ, {0}, 0, {0}, 0, 1, 0};
    nowa.kat = wczytaj_kategorie();
    g_liga = nowa;
    printf("Utworzono lige kategorii %s.\n", nazwa_kategorii(g_liga.kat));
}

static void dodaj_druzyne_do_ligi(void) {
    if (!g_liga.utworzona) {
        printf("Najpierw utworz lige.\n");
        return;
    }
    if (g_liga.wygenerowana) {
        printf("Mecze ligi zostaly juz wygenerowane.\n");
        return;
    }
    if (g_liga.liczba_druzyn >= MAX_DRUZYN) {
        printf("Liga ma juz komplet druzyn.\n");
        return;
    }
    int d = wybierz_druzyne("Numer druzyny: ");
    if (d < 0) return;
    if (g_druzyny[d].kat != g_liga.kat) {
        printf("Druzyna jest z kategorii %s, a liga z %s.\n",
               nazwa_kategorii(g_druzyny[d].kat), nazwa_kategorii(g_liga.kat));
        return;
    }
    for (int i = 0; i < g_liga.liczba_druzyn; i++) {
        if (g_liga.druzyny[i] == d) {
            printf("Druzyna jest juz w lidze.\n");
            return;
        }
    }
    g_liga.druzyny[g_liga.liczba_druzyn] = d;
    g_liga.liczba_druzyn++;
    printf("Dodano druzyne %s do ligi.\n", g_druzyny[d].nazwa);
}

static void generuj_mecze_ligi(void) {
    if (!g_liga.utworzona) {
        printf("Najpierw utworz lige.\n");
        return;
    }
    if (g_liga.wygenerowana) {
        printf("Mecze ligi zostaly juz wygenerowane.\n");
        return;
    }
    int n = g_liga.liczba_druzyn;
    if (n < 2) {
        printf("Liga potrzebuje co najmniej dwoch druzyn.\n");
        return;
    }
    int potrzeba = n * (n - 1) / 2;
    int wolne = MAX_MECZOW - liczba_meczow();
    if (potrzeba > wolne) {
        printf("Potrzeba %d wolnych miejsc na mecze, a jest %d.\n", potrzeba, wolne);
        return;
    }
    for (int a = 0; a < n; a++) {
        for (int b = a + 1; b < n; b++) {
            int slot = 0;
            while (g_mecze[slot].uzywany) slot++;
            mecz m = {g_liga.druzyny[a], g_liga.druzyny[b], ZAPLANOWANY, {.wynik = {0, 0}}, 1};
            g_mecze[slot] = m;
            g_liga.mecze[g_liga.liczba_meczow] = slot;
            g_liga.liczba_meczow++;
        }
    }
    for (int i = g_liga.liczba_meczow - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = g_liga.mecze[i];
        g_liga.mecze[i] = g_liga.mecze[j];
        g_liga.mecze[j] = tmp;
    }
    g_liga.wygenerowana = 1;
    printf("Wygenerowano %d meczow w losowej kolejnosci.\n", g_liga.liczba_meczow);
}

static void terminarz(void) {
    if (!g_liga.utworzona) {
        printf("Liga nie zostala utworzona.\n");
        return;
    }
    printf("Liga kategorii %s, druzyny (%d):", nazwa_kategorii(g_liga.kat), g_liga.liczba_druzyn);
    for (int i = 0; i < g_liga.liczba_druzyn; i++) {
        printf("%s %s", i > 0 ? "," : "", g_druzyny[g_liga.druzyny[i]].nazwa);
    }
    printf("\n");
    if (!g_liga.wygenerowana) {
        printf("Mecze nie zostaly jeszcze wygenerowane.\n");
        return;
    }
    printf("Terminarz:\n");
    for (int i = 0; i < g_liga.liczba_meczow; i++) {
        printf("  kolejka %d (mecz nr %d): ", i + 1, g_liga.mecze[i] + 1);
        wypisz_mecz_globalny(g_liga.mecze[i]);
    }
    printf("Wyniki rozegranych spotkan:\n");
    int byly = 0;
    for (int i = 0; i < g_liga.liczba_meczow; i++) {
        int m = g_liga.mecze[i];
        if (g_mecze[m].stan == ROZEGRANY) {
            printf("  %s %d:%d %s\n", g_druzyny[g_mecze[m].d1].nazwa,
                   g_mecze[m].dane.wynik.g1, g_mecze[m].dane.wynik.g2,
                   g_druzyny[g_mecze[m].d2].nazwa);
            byly = 1;
        }
    }
    if (!byly) printf("  (brak)\n");
}

static void demo(void) {
    pilkarz p = {"Jan", "Kowalski", 16, TRAMPKARZ, 0, 1};
    p.kat = kategoria_z_wieku(p.wiek);
    druzyna d1 = {"Orly", JUNIOR, {0}, 1, 1};
    druzyna d2 = {"Sokoly", JUNIOR, {0}, 0, 1};
    pilkarz lista[1] = {p};

    printf("--- Etap 1 ---\n");
    wypisz_pilkarza(p, d1.nazwa);
    wypisz_druzyne(d1, lista);

    mecz rozegrany = {0, 1, ROZEGRANY, {.wynik = {3, 1}}, 1};
    mecz odwolany = {0, 1, ODWOLANY, {.powod = "zla pogoda"}, 1};

    printf("--- Etap 2 ---\n");
    wypisz_mecz(rozegrany, d1.nazwa, d2.nazwa);
    wypisz_mecz(odwolany, d1.nazwa, d2.nazwa);
}

static void menu(void) {
    printf("\n===== LIGA PILKARSKA =====\n"
           " 1 Dodaj pilkarza          2 Edytuj pilkarza\n"
           " 3 Usun pilkarza           4 Lista pilkarzy\n"
           " 5 Utworz druzyne          6 Dopisz pilkarza do druzyny\n"
           " 7 Usun pilkarza z druzyny 8 Lista druzyn\n"
           " 9 Utworz mecz            10 Wpisz wynik meczu\n"
           "11 Odwolaj mecz           12 Lista meczow\n"
           "13 Utworz lige            14 Dodaj druzyne do ligi\n"
           "15 Generuj mecze ligi     16 Terminarz i wyniki\n"
           "17 Demo etapow 1-2         0 Wyjscie\n");
}

int main(void) {
    srand((unsigned)time(NULL));
    for (;;) {
        menu();
        switch (wczytaj_int("Wybor: ", 0, 17)) {
            case 1:  dodaj_pilkarza();        break;
            case 2:  edytuj_pilkarza();       break;
            case 3:  usun_pilkarza();         break;
            case 4:  lista_pilkarzy();        break;
            case 5:  utworz_druzyne();        break;
            case 6:  dopisz_do_druzyny();     break;
            case 7:  usun_z_druzyny();        break;
            case 8:  lista_druzyn();          break;
            case 9:  utworz_mecz();           break;
            case 10: wpisz_wynik();           break;
            case 11: odwolaj_mecz();          break;
            case 12: lista_meczow();          break;
            case 13: utworz_lige();           break;
            case 14: dodaj_druzyne_do_ligi(); break;
            case 15: generuj_mecze_ligi();    break;
            case 16: terminarz();             break;
            case 17: demo();                  break;
            case 0:  return 0;
        }
    }
}
