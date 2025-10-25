#pragma once
#include "raylib.h"
#include <cstdlib>
#include <math.h>
#include <cstdbool>
#include <ctime>
#include "SPR.h"

//#define TOL (double)(1e-12)//TOLERANCJA
//#define pi 3.141592653589793238362643383279502884197169399375//Liczba pi. Ta z math.h mi nie dziala
//#define PLY 8.5//przesuniecie promienia dla plyty
//#define PLYKAT (pi/55.0)//przesuniecie kata dla plyty
//#define TOWKAT 6.0//przesuniecie promienia dla wiezy

char CwiKat(double kat);
double Xwzo(double k, double a, double r, double znak);
double Ywzo(double k, double b, double r, double znak);

class Ognik {//OGNIKI
public:
    Rectangle W_DeRec = { (float)0,(float)0,(float)15.0,(float)15.0 };
    double W_x;//X
    double W_y;//Y
    double W_r = 5.0;//Promien
    double W_w = 10.0;//HP
    double W_pancerz = 0.0;//Pancerz - HP (redukcja wykorzystuje dane plyty UFO).
    double W_k;//kat
    double W_k_doc;//kat do gracza
    double W_war_predkosc;//szybkosc
    Vector2 W_srodek = { (float)5.0, (float)5.0 };//punkt zaczepu
    Vector2 W_predkosc = { (float)0.0, (float)0.0 };//predkosc na skladowe
    char W_ukryty = '0';//Ukryte obiekty mozna wykryc reflektorem
    /*
    0 - widoczny
    n - niewidoczny
    od 'n' do 'n' + 10 tymczasowo odkryty
    */
    double W_zasieg; //zasieg ognika
    double W_los_odl_ataku;//chmury ognikow w 1 miejscu po dotarciu do celu wygladaly by slabo. Niech kazdy ognik ma swoja wlasana, losowa odleglosc ataku.
    int W_atak_animacja = 0; //do animacji ataku
    int W_specjalne = 0; //do specjalnych wlasciwosci zwiazanych z odpornoscia
    int W_odrzut = 0; // odrzut spowodowany trafieniem w tarcze
    char W_aktywnosc = 'z';//czynnosc/tryb
    /*
    z - nie istnieje
    p - poza mapa
    a - aktywny
    w - animacja zniszczenia
    */
    char W_charakter = 'z';//charakter
    /*
    z - zwykly - predkosc tla dopoki cel nie w zasiegu. Wtedy zaczyna sie zblizac.
    o - obojetny - predkosc tla, nie podejmuje inicjatyw (zasieg = 0).
    a - agresywny - tak jak zwykly, ale ma wiekszy zaieg.
    p - opancerzony - pila (wieksza sila i solidny pancerz).
    x - opancerzony agresywny - jak opancerzony, ale wiekszy zasieg.
    */
    char W_kolor = 'c';//kolor
    /*
    c - ciemny (niewidoczny)
    z - zielony (szybki)
    y - zolty (odporny na lekkie i ciezkie pociski)
    n - niebieski (odporny na laser)
    r - czerwony (odporny na rakiety)
    */
    void W_generuj(double X, double Y, char charakter, char kolor, char trudnosc) {//Tworzy przeciwnika
        W_los_odl_ataku = ((double)(rand() % 2001)) / 100.0 + 25.0;//losowanie miejsca ataku
        if (charakter != 'p' && charakter != 'x') { //ZWYKLE*
            W_DeRec = { (float)0,(float)0,(float)10.0,(float)10.0 };
            W_srodek = { (float)5.0, (float)5.0 };//punkt zaczepu
            W_r = 5.0;//Promien
        }
        else { //OPANCERZONE*
            W_DeRec = { (float)0,(float)0,(float)30.0,(float)30.0 };
            W_srodek = { (float)15.0, (float)15.0 };//punkt zaczepu
            W_r = 15.0;//Promien
        }
        W_x = X;
        W_y = Y;
        W_kolor = kolor;
        switch (W_kolor) {
        case 'c'://CIEMNY
            W_w = 20.0;//HP
            W_war_predkosc = 2.0;//szybkosc
            W_pancerz = 0.0;//Pancerz - HP
            W_zasieg = 300.0;//zasieg
            W_ukryty = 'n';//Ukryte obiekty mozna wykryc reflektorem
            break;
        default://ZIELONY DOMYSLNY
        case 'z'://ZIELONY
            W_w = 10.0;//HP
            W_war_predkosc = 6.0;//szybkosc
            W_pancerz = 0.0;//Pancerz - HP
            W_zasieg = 500.0;//zasieg
            W_ukryty = '0';//Ukryte obiekty mozna wykryc reflektorem
            break;
        case 'y'://ZOLTY
        case 'n'://NIEBIESKI
        case 'r'://CZERWONY
            W_w = 10.0;//HP
            W_war_predkosc = 4.0;//szybkosc
            W_pancerz = 0.0;//Pancerz - HP
            W_zasieg = 200.0;//zasieg
            W_ukryty = '0';//Ukryte obiekty mozna wykryc reflektorem
            break;
        }
        if (charakter == 'p' || charakter == 'x') {//OPANCERZONE
            W_war_predkosc = 3.3;//szybkosc
            W_pancerz = 50.0;//Pancerz - HP
            W_zasieg = 200.0;//zasieg
        }
        if (charakter == 'a' || charakter == 'x') {//AGRESYWNE
            W_zasieg = 500.0 + W_zasieg;//zasieg
        }
        if (charakter == 'o') {//OBOJETNE
            W_zasieg = 0.0;//zasieg
        }
        W_k = 90.0;//kat
        W_predkosc = { (float)0.0, (float)0.0 };//predkosc na skladowe
        if (W_x - W_srodek.x < OknoSzer) W_aktywnosc = 'a';
        else W_aktywnosc = 'p';
        /*
        z - nie istnieje
        p - poza mapa
        a - aktywny
        w - animacja zniszczenia
        */
        W_charakter = charakter;//charakter

        switch (trudnosc) {
        case 'l'://£ATWY
            W_w = W_w * 0.8;//HP
            W_war_predkosc = W_war_predkosc * 0.8;//szybkosc
            W_pancerz = W_pancerz * 0.8;//Pancerz - HP
            W_zasieg = W_zasieg * 0.6;//zasieg
            break;
        default://NORMALNY DOMYSLNY
        case 'n'://NORMALNY
            //Bez zmian.
            break;
        case 't'://TRUDNY
            W_w = W_w * 1.2;//HP
            W_war_predkosc = W_war_predkosc * 1.1;//szybkosc
            W_pancerz = W_pancerz * 1.2;//Pancerz - HP
            W_zasieg = W_zasieg * 1.125;//zasieg
            break;
        case '0'://NIEMOZLIWY
            W_w = W_w * 1.5;//HP
            W_war_predkosc = W_war_predkosc * 1.2;//szybkosc
            W_pancerz = W_pancerz * 1.5;//Pancerz - HP
            W_zasieg = W_zasieg * 1.25;//zasieg
            break;
        }
        if (W_charakter != 'p' && W_charakter != 'x' && W_kolor == 'n') W_pancerz = W_war_predkosc;//Czemu nie wykorzystac nie uzywanego pancerza do przechowania domyslnej szybkosci?
    }

    void W_aktualizuj(double* wynik, double ux, double uy, double* uw, double predkosc_tla, Ognik ogniki[], int RL_ogniki, char trudnosc, SPR spr[], Tarcza tarcze[], int RL_tarcze) {//Aktualizacja danych
        if (W_ukryty > 'n' && W_ukryty != '0') W_ukryty = W_ukryty - 1;//ukrycie
        if ((W_pancerz < TOL && (W_charakter == 'p' || W_charakter == 'x') && (W_aktywnosc == 'p' || W_aktywnosc == 'a')) || (W_w < TOL && (W_aktywnosc == 'p' || W_aktywnosc == 'a'))) W_aktywnosc = 'w';//zniszczony? (jak HP <= 0)
        if (W_aktywnosc == 'p') { //poza mapa (jeszcze nie dotarl)
            W_x = W_x - predkosc_tla; //przesuniecie
            if (W_x - W_srodek.x < OknoSzer) W_aktywnosc = 'a';//wchodzi na mape
        }
        else if (W_aktywnosc == 'a') {//aktywny na mapie

            if (W_charakter != 'p' && W_charakter != 'x' && W_kolor == 'n') {//jak niebieski trafiony laserem, przyspiesza
                if (W_specjalne > 0) {
                    W_war_predkosc = 3 * W_pancerz;//w niebieskim bez zbroi pancerz uzyty do przechowania domyslnej szybkosci
                    W_specjalne = W_specjalne - 1;//zuzycie
                }
                else {
                    W_war_predkosc = W_pancerz;
                }
            }

            double sila = (((double)(rand() % 8 + 3)) / 5.0);//ustawia sile razenia  (3 - 10)/5
            if (W_charakter == 'p' || W_charakter == 'x') sila = sila * 5.0;
            W_atakuj(sila, ux, uy, uw, spr, tarcze, RL_tarcze, W_x, W_y, W_r, false);//sprawdz tarcze
            if (W_charakter != 'p' && W_charakter != 'x' && W_kolor == 'y' && W_specjalne > 0) {//efekt ogluszenia zoltego po trafieniu pociskiem lekkim lub ciezkim (zamiast uszkodzen)
                if (W_war_predkosc < predkosc_tla) W_x = W_x + W_war_predkosc - predkosc_tla;//proba zostania w miejscu
                W_atak_animacja = 0;//brak ataku
                W_specjalne = W_specjalne - 1;//zuzycie efektu (przemijanie)
                W_x = W_x + (double)(abs(rand() % 3) - 1);//efekt drgania
                W_y = W_y + (double)(abs(rand() % 3) - 1);
            }//ponizej: jesli niebieski trafiony laserem ma nieskonczony zasieg; ciemny wykryty zawsze ucieka; trafiajacy w tarcze odrzucany w tyl
            else if ((W_odrzut > 0) || (W_kolor == 'c' && W_ukryty > 'n') || (W_charakter != 'p' && W_charakter != 'x' && W_kolor == 'n' && W_specjalne > 0) || sqrt(abs(ux - W_x) * abs(ux - W_x) + abs(uy - W_y) * abs(uy - W_y)) <= W_zasieg) {//ruch - czy gracz w zasiegu?
                if ((W_odrzut > 0) || (W_kolor == 'c' && W_ukryty > 'n') || sqrt(abs(ux - W_x) * abs(ux - W_x) + abs(uy - W_y) * abs(uy - W_y)) >= W_los_odl_ataku) {
                    W_atak_animacja = 0;//brak ataku
                    W_obroc(ux, uy, predkosc_tla);
                    W_predkosc = poz_linia(W_war_predkosc, ux, uy, W_k_doc, W_x, W_y);
                    if (W_odrzut > 0) {//odrzucany przez tarcze
                        W_odrzut = W_odrzut - 1;
                        double mnoznik = 3.0;
                        if (W_charakter == 'p' || W_charakter == 'x') mnoznik = 1.0;//pancerne trudniej odrzucic
                        W_predkosc.x = W_predkosc.x * mnoznik;
                        W_predkosc.y = W_predkosc.y * mnoznik;
                    }
                    else if (!(W_kolor == 'c' && W_ukryty > 'n')) W_predkosc = { -W_predkosc.x, -W_predkosc.y };// z funkcji wyznaczony wektor przeciwny, dobry dla ucieczki, ale inaczej trzeba go odwrocic
                    //if (W_predkosc.x < 0.0) {//wykorzystanie predkosci tla do zblizenia sie
                    //    W_predkosc.x = 0.0;
                    //    if (W_predkosc.y < 0.0) W_predkosc.y = 
                    //}
                    W_x = W_x - predkosc_tla + W_predkosc.x;//przesuniecie w strone celu
                    W_y = W_y + W_predkosc.y;
                }
                else {//ATAKUJE
                    if (W_war_predkosc < predkosc_tla) W_x = W_x + W_war_predkosc - predkosc_tla;//proba zostania w miejscu
                    if (W_atak_animacja + 1 <= 200 && W_atak_animacja != 0) W_atak_animacja = W_atak_animacja + 1;
                    else W_atak_animacja = 1;
                    //double sila = (((double)(rand() % 8 + 3)) / 10.0);
                    //if (W_charakter == 'p' || W_charakter == 'x') sila = sila * 7.5;
                    W_atakuj(sila, ux, uy, uw, spr, tarcze, RL_tarcze, W_x, W_y, W_r, true);
                }
            }
            else {
                W_atak_animacja = 0;//brak ataku
                W_x = W_x - predkosc_tla;//ruch tla
            }

            if (W_x > OknoSzer + TOL) W_x = OknoSzer;//granice mapy
            if (W_y > OknoWys + TOL) W_y = OknoWys;
            if (W_y < -TOL) W_y = 0.0;

            if (W_charakter != 'p' && W_charakter != 'x') { //ZWYKLE*
                W_DeRec = { (float)W_x,(float)W_y,(float)10.0,(float)10.0 };
            }
            else { //OPANCERZONE*
                W_DeRec = { (float)W_x,(float)W_y,(float)30.0,(float)30.0 };
                W_k = W_k - W_war_predkosc / 3.0;
                while (W_k >= 360.0 - TOL) W_k = W_k - 360.0;//ograniczniki - przedzial od 0 do 360
                while (W_k <= 0.0 - TOL) W_k = W_k + 360.0;
            }//wyznaaczenie prostokata na rysunek

            if (W_charakter != 'p' && W_charakter != 'x' && W_kolor == 'r' && W_specjalne > 0) {//mnozenie sie czerwonych po trafieniu rakieta
                if (W_specjalne > 1) W_specjalne = W_specjalne - 1;//zabezpieczenie przed nadmierna liczba klonow
                else {
                    for (int i = 0; i < RL_ogniki; i++) {
                        if (ogniki[i].W_aktywnosc == 'z') {
                            ogniki[i].W_generuj((float)(rand() % 21 - 10) + W_x, (float)(rand() % 21 - 10) + W_y, 'a', 'r', trudnosc);//tworzy agresywnego klona
                            W_specjalne = W_specjalne - 1;//zuzycie
                            break;//1 klon
                        }
                    }
                }
            }

            if (W_x - W_srodek.x < TOL) W_aktywnosc = 'z';//wychodzi z mapy


        }
        else {//zniszczony lub wubuchajacy
            if (W_aktywnosc == 'w') {//wybuchajacy
                if (W_charakter == 'p' || W_charakter == 'x') {
                    *wynik = (*wynik) + PKT_PILA;
                    if (W_charakter == 'p') W_generuj(W_x, W_y, 'n', W_kolor, trudnosc);
                    else W_generuj(W_x, W_y, 'a', W_kolor, trudnosc);
                }
                else {
                    *wynik = (*wynik) + PKT_OGNIK;
                    W_aktywnosc = 'z';//na razie bez animacji
                }
            }
        }
    }

    void W_obroc(double ux, double uy, double predkosc_tla) {//wyznaczanie kata do gracza
        ux = ux + predkosc_tla; // pozwala czesciowo uwzglednic szybkosc tla przy celowaniu
        double alfa = 180 * acos((ux - W_x) / (sqrt((ux - W_x) * (ux - W_x) + (uy - W_y) * (uy - W_y)))) / pi;
        if (ux >= W_x) {
            if (uy >= W_y) {//cztery ponizsze wzory bardzo praktyczne, bez ogranicznikow ustawiaja w strone celu w zakresie 360 stopni.
                W_k_doc = alfa - 90.0 + (180.0 + 90.0);
            }
            else {
                W_k_doc = -alfa + 90.0 + (90.0);
            }
        }
        else {
            if (uy >= W_y) {
                W_k_doc = alfa - 90.0 + (180.0 + 90.0);
            }
            else {
                W_k_doc = -alfa + 90.0 + (90.0);
            }
        }
        /*if (uy <= WS_y) WS_k_doc = alfa;
        else WS_k_doc = -alfa;*/
        while (W_k_doc >= 180.0 - TOL) W_k_doc = W_k_doc - 360.0;//ograniczniki - przedzial od -180 do 180
        while (W_k_doc <= -180.0 + TOL) W_k_doc = W_k_doc + 360.0;
        ux = ux - predkosc_tla;
    }

    void W_atakuj(double sila, double ux, double uy, double* uw, SPR spr[], Tarcza tarcze[], int RL_tarcze, double ax, double ay, double ar, bool realne) {//zlicza trafienia od UFO i jego sprzetu zadjac im uszkodzenia, ktorych pozycje sa odlegle o nie wiecej niz promien celu + promien ataku w punkcie.
        //realne - czy zadaje uszkodzenia? Uzywane do rozroznienia sprawdzania tarcz, a atakiem
        int a = 0;//zeruje trafienia
        for (int l = 0; l < RL_tarcze && a == 0; l++) {//trafienia w tarcze
            if (tarcze[l].T_aktywna) {//jesli tarcza aktywna/istnieje
                bool trafienie = false;
                if (sqrt((ax - tarcze[l].T_x) * (ax - tarcze[l].T_x) + (ay - tarcze[l].T_y) * (ay - tarcze[l].T_y)) <= tarcze[l].T_Dy + ar + TOL) trafienie = true;
                for (double k = 0; k < tarcze[l].T_Dx && !trafienie; k = k + 1.0 * tarcze[l].T_Dy) {
                    Vector2 pomprz = poz_linia(k, tarcze[l].T_x, tarcze[l].T_y, tarcze[l].T_k + 90.0, tarcze[l].T_x, tarcze[l].T_y);
                    if (sqrt((ax - tarcze[l].T_x - pomprz.x) * (ax - tarcze[l].T_x - pomprz.x) + (ay - tarcze[l].T_y - pomprz.y) * (ay - tarcze[l].T_y - pomprz.y)) <= tarcze[l].T_Dy + ar + TOL) trafienie = true;
                    if (sqrt((ax - tarcze[l].T_x + pomprz.x) * (ax - tarcze[l].T_x + pomprz.x) + (ay - tarcze[l].T_y + pomprz.y) * (ay - tarcze[l].T_y + pomprz.y)) <= tarcze[l].T_Dy + ar + TOL) trafienie = true;
                }
                if (trafienie) {//jesli trafil w tarcze
                    tarcze[l].T_w = tarcze[l].T_w - sila;//atakuje tarcze, wieksza sila, bo dotyka tlyko przez krotki czas.
                    W_odrzut = 5;//odrzuca do tylu
                }
            }
        }
        if (realne) {//jesli nie sprawdza tylko tarcz
            for (int l = 0; l < 8 && a == 0; l++) {//trafienia na SPR
                if (spr[l].S_akcja != 'z') {//Nie zniszczone
                    if (spr[l].S_typ != 'p') {//NIE PLYTY
                        if (sqrt((ax - spr[l].S_x) * (ax - spr[l].S_x) + (ay - spr[l].S_y) * (ay - spr[l].S_y)) <= 15.0 + ar + TOL) {
                            a = a + 5;
                            spr[l].S_w = spr[l].S_w - sila;
                        }
                    }
                    else {//PLYTY
                        if (sqrt((ax - spr[l].S_x) * (ax - spr[l].S_x) + (ay - spr[l].S_y) * (ay - spr[l].S_y)) <= PlyPancerzPro + ar + TOL) {
                            a = a + 5;
                            if (spr[l].S_rodzaj == 'p') {
                                double redukcja = 0.0;//ustanawia, a nastepnie ustawia redukcje z dostepnych widelek
                                redukcja = (double)(PlyPancerzMin + rand() % (PlyPancerzMax - PlyPancerzMin + 1));
                                redukcja = redukcja / 5.0;//od 1/20 do 1/6 na klatke => redukcja na klatke od 1/10 do 3/10;; zmiana - byly za silne 
                                //if ((sila - sila * spr[l].S_w / PlyPancerzHP) >= TOL) *uw = *uw - (sila - sila * spr[l].S_w / PlyPancerzHP);//zbroja chrni przed uszkodzeniami, ale tylko w stopniu zaleznym od jej stanu. Im bardziej uszkodzona, tym wiecej uszkodzen przepusci.;
                                if (sila - redukcja >= TOL) spr[l].S_w = spr[l].S_w - (sila - redukcja); //jesli redukcja nie jest zbyt silna, zadaje uszkodzenia
                            }
                            else {
                                spr[l].S_w = spr[l].S_w - sila;//uszkadza plyte
                                *uw = *uw - sila;//zadaje dodatkowo uszkodzenia UFO (wrazliwy punkt);
                            }


                        }
                    }
                }
            }
            if (a == 0 && (sqrt((ax - ux) * (ax - ux) + (ay - uy) * (ay - uy)) <= UFOPro + ar + TOL)) {//UFO
                a = a + 5;//oznacza traienie UFO
                *uw = *uw - sila;//zadaje uszkodzenia UFO
            }
        }



    }



};//OGNIKI - KONIEC

class Strzelec {//STRZELCY
public:
    Rectangle WS_DeRec = { (float)0,(float)0,(float)15.0,(float)15.0 };

    int WS_przypisane_dzialko;//indeks przypisanego dziala w sprzecie wroga

    double WS_x;//X
    double WS_y;//Y
    double WS_r = 7.5;//Promien
    double WS_w = 100.0;//HP
    double WS_pancerz = 0.0;//Pancerz
    double WS_k;//kat
    double WS_k_doc;//kat docelowy
    double WS_war_predkosc;//szybkosc
    Vector2 WS_srodek = { (float)7.5, (float)7.5 };//punkt zaczepu
    Vector2 WS_predkosc = { (float)0.0, (float)0.0 };//predkosc na skladowe
    char WS_ukryty = '0';//Ukryte obiekty mozna wykryc reflektorem
    /*
    0 - widoczny
    n - niewidoczny
    od 'n' do 'n' + 10 tymczasowo odkryty
    */
    double WS_celnosc; //maksymalne odchylenie kierunku strzalu (poziom trudnosci wplywa na celnosc)
    double WS_odchylenie;//tymczasowe odchylenie spowodowane celnoscia
    int WS_kara; // parametr okreslajacy kary do szybkostrzelnosci i ewentualnie innych parametrow za poziom trudnosci
    double WS_zasieg; // ulatwia prace
    char WS_aktywnosc = 'z';//czynnosc/tryb
    /*
    z - nie istnieje
    p - poza mapa
    a - aktywny
    w - animacja zniszczenia
    */
    char WS_charakter = 'z';//charakter
    /*
    z - zwykly - sam nie rusza sie (predkosc tla), celuje i strzela.
    s - snajper - trzyma sie na dystans i probuje zostac w obrebie mapy (domyslnie prawa czesc). Celuje i strzela.
    n - niszczyciel - probuje flankowac i strzelac od tylu, trzyma sie mapy (lewa czesc). Celuje i strzela.
    */

    void WS_generuj(char bron, bool inteligencja, double X, double Y, char charakter, int indeks, char trudnosc, SPR strzelcy_spr[]) {//Tworzy przeciwnika

        WS_przypisane_dzialko = indeks;
        strzelcy_spr[indeks].S_typ = 'o';
        strzelcy_spr[indeks].S_rodzaj = bron;
        strzelcy_spr[indeks].S_inteligencja = inteligencja;
        strzelcy_spr[indeks].klawisz = '1' + indeks;
        strzelcy_spr[indeks].S_inicjuj(true);


        WS_DeRec = { (float)0,(float)0,(float)15.0,(float)15.0 };
        WS_x = X;
        WS_y = Y;
        WS_r = 7.5;//Promien
        switch (trudnosc) {
        case 'l'://£ATWY
            WS_w = 40.0;//HP
            WS_war_predkosc = 3.4;//szybkosc
            WS_celnosc = 17.5; //maksymalne odchylenie kierunku strzalu (poziom trudnosci wplywa na celnosc)
            WS_pancerz = 0.0;//Pancerz
            WS_kara = 450; // parametr okreslajacy kary do szybkostrzelnosci i ewentualnie innych parametrow za poziom trudnosci
            break;
        default://NORMALNY DOMYSLNY
        case 'n'://NORMALNY
            WS_w = 50.0;//HP
            WS_war_predkosc = 4.2;//szybkosc
            WS_celnosc = 10.5; //maksymalne odchylenie kierunku strzalu (poziom trudnosci wplywa na celnosc)
            WS_pancerz = 0.0;//Pancerz
            WS_kara = 300; // parametr okreslajacy kary do szybkostrzelnosci i ewentualnie innych parametrow za poziom trudnosci
            break;
        case 't'://TRUDNY
            WS_w = 60.0;//HP
            WS_war_predkosc = 4.8;//szybkosc
            WS_celnosc = 5.5; //maksymalne odchylenie kierunku strzalu (poziom trudnosci wplywa na celnosc)
            WS_pancerz = 0.0;//Pancerz
            WS_kara = 150; // parametr okreslajacy kary do szybkostrzelnosci i ewentualnie innych parametrow za poziom trudnosci
            break;
        case '0'://NIEMOZLIWY
            WS_w = 70.0;//HP
            WS_war_predkosc = 5.4;//szybkosc
            WS_celnosc = 0.0; //maksymalne odchylenie kierunku strzalu (poziom trudnosci wplywa na celnosc)
            WS_pancerz = 0.25;//Pancerz
            WS_kara = 0; // parametr okreslajacy kary do szybkostrzelnosci i ewentualnie innych parametrow za poziom trudnosci
            break;
        }
        WS_k = 90.0;//kat
        WS_odchylenie = rand() % ((int)(2.0 * WS_celnosc) + 1);
        WS_srodek = { (float)7.5, (float)7.5 };//punkt zaczepu
        WS_predkosc = { (float)0.0, (float)0.0 };//predkosc na skladowe
        WS_ukryty = '0';//Ukryte obiekty mozna wykryc reflektorem
        if (WS_x - WS_srodek.x < OknoSzer) WS_aktywnosc = 'a';
        else WS_aktywnosc = 'p';
        /*
        z - nie istnieje
        p - poza mapa
        a - aktywny
        w - animacja zniszczenia
        */
        WS_charakter = charakter;//charakter
    }

    void WS_aktualizuj(double* wynik, bool sterowanie[], double ux, double uy, double predkosc_tla, SPR bronie[]) {//Aktualizacja danych
        if (WS_ukryty > 'n' && WS_ukryty != '0') WS_ukryty = WS_ukryty - 1;//ukrycie
        if (WS_w < TOL && (WS_aktywnosc == 'p' || WS_aktywnosc == 'a')) {
            WS_aktywnosc = 'w';//zniszczony? (jak HP <= 0)
            *wynik = (*wynik) + PKT_STRZELEC;
        }
        if (WS_aktywnosc == 'p') { //poza mapa (jeszcze nie dotarl)
            sterowanie[WS_przypisane_dzialko] = false;//by nie marnowac przeladowania
            WS_x = WS_x - predkosc_tla; //przesuniecie
            if (WS_x - WS_srodek.x < OknoSzer) WS_aktywnosc = 'a';//wchodzi na mape
        }
        else if (WS_aktywnosc == 'a') {//aktywny na mapie

            switch (bronie[WS_przypisane_dzialko].S_rodzaj) {//rozne bronie maja rozny zasieg
            case 'k'://KARABIN
                WS_zasieg = 600.0 - ((double)WS_kara / 2.0);
                break;
            case 'd'://DZIALO
                WS_zasieg = 1000.0 - ((double)WS_kara / 2.0);
                break;
            case 'l'://LASER
                WS_zasieg = 750.0 - ((double)WS_kara / 2.0);
                break;
            case 'r'://W.RAKIET
                WS_zasieg = 1000.0 - ((double)WS_kara / 2.0);
                break;
            default:
                WS_zasieg = 0.0;
            }

            switch (WS_charakter) {//zachowanie zalezy od typu
            default://DOMYSLNIE ZWYKLY
            case 'z'://ZWYKLY
                WS_x = WS_x - predkosc_tla;//ruch tla
                break;
            case 's'://SNAJPER
                if (WS_x < ux - TOL || (sqrt(abs(ux - WS_x) * abs(ux - WS_x) + abs(uy - WS_y) * abs(uy - WS_y)) <= WS_zasieg - 10.0) && WS_x < OknoSzer / 2.0 - TOL) WS_x = WS_x + WS_war_predkosc - predkosc_tla;//wycofuje sie na prawa strone mapy (jak za bardzo na lewo i cel jest w zasiegu, lub jesli jest na tylach gracza)
                else {
                    if (sqrt(abs(ux - WS_x) * abs(ux - WS_x) + abs(uy - WS_y) * abs(uy - WS_y)) >= WS_zasieg) {//gdy cel poza zasiegiem, przybliza sie
                        WS_x = WS_x - WS_war_predkosc - predkosc_tla;
                    }
                    else if (sqrt(abs(ux - WS_x) * abs(ux - WS_x) + abs(uy - WS_y) * abs(uy - WS_y)) <= WS_zasieg - 100.0) {//gdy cel za blisko, oddala sie
                        WS_x = WS_x + WS_war_predkosc - predkosc_tla;
                    }
                    else {//gdy w obtymalnej odleglosci
                        if (WS_war_predkosc < predkosc_tla) WS_x = WS_x + WS_war_predkosc - predkosc_tla;
                    }
                }
                break;
            case 'n'://NISZCZYCIEL
                if (WS_x < 200.0 - TOL) WS_x = WS_x + WS_war_predkosc - predkosc_tla;//gdy niebezpiecznie blisko lewego kranca mapy
                else if (WS_x > ux + TOL - 50.0 && (WS_x - WS_war_predkosc - predkosc_tla > 200.0 - TOL)) WS_x = WS_x - WS_war_predkosc - predkosc_tla;//gdy od frontu gracza plus kontrola grafiki (zapobieganie miganiu) 
                else {
                    if (sqrt(abs(ux - WS_x) * abs(ux - WS_x) + abs(uy - WS_y) * abs(uy - WS_y)) >= WS_zasieg - 100.0) {//gdy cel daleko, przybliza sie
                        WS_x = WS_x + WS_war_predkosc - predkosc_tla;
                    }
                    else if (sqrt(abs(ux - WS_x) * abs(ux - WS_x) + abs(uy - WS_y) * abs(uy - WS_y)) <= 200.0) {// gdy cel za blisko, oddala sie
                        if (WS_x - WS_war_predkosc - predkosc_tla > 200.0 - TOL) WS_x = WS_x - WS_war_predkosc - predkosc_tla;
                    }
                    else {//gdy w obtymalnej odleglosci
                        if (WS_war_predkosc < predkosc_tla) WS_x = WS_x + WS_war_predkosc - predkosc_tla;
                    }
                }
                break;
            }
            if (WS_x > OknoSzer + TOL) WS_x = OknoSzer;//granice mapy
            if (WS_y > OknoWys + TOL) WS_y = OknoWys;
            if (WS_y < -TOL) WS_y = 0.0;


            bronie[WS_przypisane_dzialko].T_y = WS_y;//pozycja x dla broni
            bronie[WS_przypisane_dzialko].T_x = WS_x;//pozycja y dla broni
            WS_poz_bron(ux, uy);//ustaw kat
            if (WS_celnosc > TOL) {//zmiana odchylenia w czasie
                double pomdelta = (double)(-2 + rand() % 5);//losowanie zmiany
                if (abs(WS_odchylenie + pomdelta) <= WS_celnosc + TOL) WS_odchylenie = WS_odchylenie + pomdelta;//zmiana odchylenia
            }
            WS_k = WS_k_doc - WS_celnosc + WS_odchylenie;//kat z odchyleniem za niecelnosc
            bronie[WS_przypisane_dzialko].T_k = WS_k;//przekazanie kata
            WS_DeRec = { (float)WS_x, (float)WS_y, (float)15.0, (float)15.0 };//wyznaaczenie prostokata na rysunek

            if (sqrt(abs(ux - WS_x) * abs(ux - WS_x) + abs(uy - WS_y) * abs(uy - WS_y)) <= WS_zasieg) sterowanie[WS_przypisane_dzialko] = true;//strzela tylko z okreslonej odleglosci - poziom trudnosci wplywa na zasieg
            else sterowanie[WS_przypisane_dzialko] = false;//inaczej  nie strzelaj

            if (WS_x - WS_srodek.x < TOL) WS_aktywnosc = 'z';//wychodzi z mapy


        }
        else {//zniszczony lub wubuchajacy
            sterowanie[WS_przypisane_dzialko] = false;
            if (bronie[WS_przypisane_dzialko].S_akcja != 'z') bronie[WS_przypisane_dzialko].S_akcja = 'z';
            if (WS_aktywnosc == 'w') {//wybuchajacy
                WS_aktywnosc = 'z';//na razie bez animacji
            }
        }
    }

    void WS_poz_bron(double ux, double uy) {//wyznaczanie kata do gracza
        double alfa = 180 * acos((ux - WS_x) / (sqrt((ux - WS_x) * (ux - WS_x) + (uy - WS_y) * (uy - WS_y)))) / pi;
        if (ux >= WS_x) {
            if (uy >= WS_y) {//cztery ponizsze wzory bardzo praktyczne, bez ogranicznikow ustawiaja w strone celu w zakresie 360 stopni.
                WS_k_doc = alfa - 90.0 + (180.0 - 0.0);
            }
            else {
                WS_k_doc = -alfa + 90.0 - (0.0);
            }
        }
        else {
            if (uy >= WS_y) {
                WS_k_doc = alfa - 90.0 + (180.0 - 0.0);
            }
            else {
                WS_k_doc = -alfa + 90.0 - (0.0);
            }
        }
        /*if (uy <= WS_y) WS_k_doc = alfa;
        else WS_k_doc = -alfa;*/
        while (WS_k_doc >= 180.0 - TOL) WS_k_doc = WS_k_doc - 360.0;//ograniczniki - przedzial od -180 do 180
        while (WS_k_doc <= -180.0 + TOL) WS_k_doc = WS_k_doc + 360.0;
    }



};//STRZELCY - KONIEC


class Mysliwiec {//MYSLIWCE
public:
    Rectangle WM_DeRec = { (float)0,(float)0,(float)100.0,(float)100.0 };

    int WM_przypisane_dzialka;//indeksy przypisanych dzialek
    int WM_animacja_zniszczenia = 0;//do animacji zniszczenia
    double WM_niszczyciel = 0.0;//zmienna tylko dla charakteru niszczyciel sluzaca do oznaczenia zmiany kata, gdy zmienia/zmienil bok do gracza po stracie 1. broni. 

    int WM_tarcza = 0;//do generacji tarczy.
    double WM_x;//X
    double WM_y;//Y
    double WM_r = 45.0;//Promien
    double WM_w = 333.3;//HP
    double WM_pancerz = 111.1;//Pancerz
    double WM_k;//kat
    double WM_k_doc;//kat docelowy
    double WM_war_predkosc;//szybkosc
    Vector2 WM_srodek = { (float)50.0, (float)50.0 };//punkt zaczepu
    Vector2 WM_predkosc = { (float)0.0, (float)0.0 };//predkosc na skladowe
    char WM_ukryty = '0';//Ukryte obiekty mozna wykryc reflektorem
    /*
    0 - widoczny
    n - niewidoczny
    od 'n' do 'n' + 10 tymczasowo odkryty
    */
    double WM_celnosc; //maksymalne odchylenie kierunku strzalu (poziom trudnosci wplywa na celnosc)
    double WM_odchylenie;//tymczasowe odchylenie spowodowane celnoscia
    int WM_kara; // parametr okreslajacy kary do szybkostrzelnosci i ewentualnie innych parametrow za poziom trudnosci
    double WM_zasieg; // ulatwia prace
    char WM_aktywnosc = 'z';//czynnosc/tryb
    /*
    z - nie istnieje
    p - poza mapa
    a - aktywny
    w - animacja zniszczenia
    */
    char WM_charakter = 'z';//charakter
    char WM_charakter_pierwotny = 'z';//pomocnicza zmienna przechowuj¹ca u³atwiaj¹ca programowanie powrotu do bazy i uzupe³nienia.
    /*
    z - zwykly - szybko przelatuje obok gracza, celuje i strzela.
    s - szturmowy - ustawia sie frontalnie, celuje i strzela. Trzyma sie mapy i na dystans.
    n - niszczyciel - krazy wokol gracza celujac i strzelajac od boku.
    o - ochroniaz - stoi w miejscu (przeciwstawia sie szybkosci tla) i strzela (celujac) gdy gracz w zasiegu.
    */

    void WM_generuj(char bron1, bool IQ1, char bron2, bool IQ2, char bron3, bool IQ3, double X, double Y, char charakter, int indeks_broni, char trudnosc, SPR mysliwce_spr[]) {//Tworzy przeciwnika

        WM_przypisane_dzialka = indeks_broni;
        mysliwce_spr[indeks_broni].S_typ = 'o';
        mysliwce_spr[indeks_broni].S_rodzaj = bron1;
        mysliwce_spr[indeks_broni].S_inteligencja = IQ1;
        mysliwce_spr[indeks_broni].klawisz = '1' + indeks_broni;
        mysliwce_spr[indeks_broni].S_inicjuj(true);
        mysliwce_spr[indeks_broni + 1].S_typ = 'o';
        mysliwce_spr[indeks_broni + 1].S_rodzaj = bron2;
        mysliwce_spr[indeks_broni + 1].S_inteligencja = IQ2;
        mysliwce_spr[indeks_broni + 1].klawisz = '1' + indeks_broni + 1;
        mysliwce_spr[indeks_broni + 1].S_inicjuj(true);
        if (bron3 != '0') {//jak ustawicie 3. sprzet na 0, to go nie bedzie
            mysliwce_spr[indeks_broni + 2].S_typ = 'o';
            mysliwce_spr[indeks_broni + 2].S_rodzaj = bron3;
            mysliwce_spr[indeks_broni + 2].S_inteligencja = IQ3;
            mysliwce_spr[indeks_broni + 2].klawisz = '1' + indeks_broni + 2;
            mysliwce_spr[indeks_broni + 2].S_inicjuj(true);
        }

        WM_tarcza = 0;
        WM_DeRec = { (float)0,(float)0,(float)100.0,(float)100.0 };
        WM_x = X;
        WM_y = Y;
        WM_r = 22.0;//Promien
        WM_w = 333.3;//HP
        WM_war_predkosc = 5.5;//szybkosc
        WM_pancerz = 111.1;//Pancerz - HP
        WM_k = -90.0;//kat
        WM_srodek = { (float)50.0, (float)50.0 };//punkt zaczepu
        WM_predkosc = { (float)0.0, (float)0.0 };//predkosc na skladowe
        WM_ukryty = '0';//Ukryte obiekty mozna wykryc reflektorem
        if (WM_x - WM_srodek.x < OknoSzer) WM_aktywnosc = 'a';
        else WM_aktywnosc = 'p';
        /*
        z - nie istnieje
        p - poza mapa
        a - aktywny
        w - animacja zniszczenia
        */
        WM_charakter = charakter;//charakter
        WM_charakter_pierwotny = charakter;
        switch (trudnosc) {
        case 'l'://£ATWY
            WM_w = WM_w * 0.8;//HP
            WM_war_predkosc = WM_war_predkosc * 0.8;//szybkosc
            WM_celnosc = 10.0; //maksymalne odchylenie kierunku strzalu (poziom trudnosci wplywa na celnosc)
            WM_pancerz = WM_pancerz * 0.8;//Pancerz
            WM_kara = 450; // parametr okreslajacy kary do szybkostrzelnosci i ewentualnie innych parametrow za poziom trudnosci
            break;
        default://NORMALNY DOMYSLNY
        case 'n'://NORMALNY
            WM_celnosc = 5.0; //maksymalne odchylenie kierunku strzalu (poziom trudnosci wplywa na celnosc)
            WM_kara = 300; // parametr okreslajacy kary do szybkostrzelnosci i ewentualnie innych parametrow za poziom trudnosci
            break;
        case 't'://TRUDNY
            WM_w = WM_w * 1.2;//HP
            WM_war_predkosc = WM_war_predkosc * 1.1;//szybkosc
            WM_pancerz = WM_pancerz * 1.2;//Pancerz
            WM_celnosc = 2.5; //maksymalne odchylenie kierunku strzalu (poziom trudnosci wplywa na celnosc)
            WM_kara = 150; // parametr okreslajacy kary do szybkostrzelnosci i ewentualnie innych parametrow za poziom trudnosci
            break;
        case '0'://NIEMOZLIWY
            WM_w = WM_w * 1.5;//HP
            WM_war_predkosc = WM_war_predkosc * 1.2;//szybkosc
            WM_pancerz = WM_pancerz * 1.5;//Pancerz
            WM_celnosc = 0.0; //maksymalne odchylenie kierunku strzalu (poziom trudnosci wplywa na celnosc)
            WM_kara = 0; // parametr okreslajacy kary do szybkostrzelnosci i ewentualnie innych parametrow za poziom trudnosci
            break;
        }
        WM_odchylenie = rand() % ((int)(2.0 * WM_celnosc) + 1);
    }

    void WM_aktualizuj(double* wynik, bool sterowanie[], double ux, double uy, double predkosc_tla, SPR bronie[]) {//Aktualizacja danych
        if (WM_tarcza == 60) WM_tarcza = 0;
        else WM_tarcza = WM_tarcza + 1;
        if (WM_ukryty > 'n' && WM_ukryty != '0') WM_ukryty = WM_ukryty - 1;//ukrycie
        if (WM_w < TOL && (WM_aktywnosc == 'p' || WM_aktywnosc == 'a')) {
            if (WM_aktywnosc == 'a') (*wynik) = (*wynik) + PKT_MYSLIWIEC;
            WM_aktywnosc = 'w';
        }//zniszczony? (jak HP <= 0)
        if (WM_aktywnosc == 'p') { //poza mapa (jeszcze nie dotarl)
            for (int i = WM_przypisane_dzialka; i < WM_przypisane_dzialka + 3; i++) {
                sterowanie[i] = false;//by nie marnowac przeladowania
            }
            WM_x = WM_x - predkosc_tla - WM_war_predkosc; //przesuniecie
            if (WM_x - WM_srodek.x < OknoSzer) WM_aktywnosc = 'a';//wchodzi na mape
        }
        else if (WM_aktywnosc == 'a') {//aktywny na mapie

            switch (bronie[WM_przypisane_dzialka].S_rodzaj) {//rozne bronie maja rozny zasieg
            case 'k'://KARABIN
                WM_zasieg = 600.0 - ((double)WM_kara / 2.0);
                break;
            case 'd'://DZIALO
                WM_zasieg = 1000.0 - ((double)WM_kara / 2.0);
                break;
            case 'l'://LASER
                WM_zasieg = 750.0 - ((double)WM_kara / 2.0);
                break;
            case 'r'://W.RAKIET
                WM_zasieg = 1000.0 - ((double)WM_kara / 2.0);
                break;
            default:
                WM_zasieg = 0.0;
            }

            switch (WM_charakter) {//zachowanie zalezy od typu
            default://DOMYSLNIE ZWYKLY
            case 'z'://ZWYKLY
                WM_x = WM_x - predkosc_tla - WM_war_predkosc;//ruch tla
                break;
            case 's'://SZTURMOWY
                if (bronie[WM_przypisane_dzialka].S_akcja == 'z' && bronie[WM_przypisane_dzialka + 1].S_akcja == 'z') {//jesli dzialka zniszczone, wraca sie po bron
                    if ((WM_k_doc > -90.0 + TOL + WM_war_predkosc && WM_k_doc < 90.0) || WM_k_doc > 270.0 + TOL + WM_war_predkosc) WM_k_doc = WM_k_doc - WM_war_predkosc;
                    else {
                        if ((WM_k_doc < 270.0 - TOL - WM_war_predkosc && WM_k_doc >= 90.0) || WM_k_doc < -90.0 - TOL - WM_war_predkosc) WM_k_doc = WM_k_doc + WM_war_predkosc;
                        else {
                            WM_charakter = 'z';
                            WM_k_doc = -90.0;
                        }
                    }
                }
                else WM_obroc(ux, uy, predkosc_tla);
                if (WM_x < ux - TOL || WM_x < 200.0) {//&& WM_x < OknoSzer / 2.0 - TOL || (sqrt(abs(ux - WM_x) * abs(ux - WM_x) + abs(uy - WM_y) * abs(uy - WM_y)) <= WM_zasieg - 10.0)
                    WM_x = WM_x + WM_war_predkosc - predkosc_tla;//wycofuje sie na prawa strone mapy (jak za bardzo na lewo i cel jest w zasiegu, lub jesli jest na tylach gracza)
                    WM_k = WM_k_doc;//obraca w strone gracza
                }
                else {
                    WM_predkosc = poz_linia(WM_war_predkosc, ux, uy, WM_k_doc + 90.0, WM_x, WM_y);//ustawia predkosc
                    WM_predkosc = { -WM_predkosc.x, -WM_predkosc.y };//odwraca wektor, pierwotnie od a nie do gracza
                    if (sqrt(abs(ux - WM_x) * abs(ux - WM_x) + abs(uy - WM_y) * abs(uy - WM_y)) >= WM_zasieg - 100.0) {//gdy cel poza zasiegiem, przybliza sie
                        if (!(WM_x + WM_predkosc.x - predkosc_tla < 200.0)) {//zabezpieczenie przed drgniem niebezpiecznie blisko konca mapy
                            WM_x = WM_x + WM_predkosc.x - predkosc_tla;
                            WM_y = WM_y + WM_predkosc.y;
                            if (WM_war_predkosc >= predkosc_tla && abs(WM_x - ux) <= abs(WM_predkosc.x - predkosc_tla)) WM_x = ux;//zabezpieczenie przed drganiem na krancu dolnym lub gornym
                        }
                        else {//uruchomienie zabezpieczenia
                            if (WM_war_predkosc < predkosc_tla) WM_x = WM_x + WM_war_predkosc - predkosc_tla;//zabezpieczenie przed drgniem niebezpiecznie blisko konca mapy
                            else {//zabezpieczenie uwzglednia ruch po samej osi y
                                WM_predkosc.x = predkosc_tla;
                                WM_predkosc.y = WM_predkosc.y / abs(WM_predkosc.y) * sqrt((WM_war_predkosc)*WM_war_predkosc - WM_predkosc.x * WM_predkosc.x);
                                WM_y = WM_y + WM_predkosc.y;
                            }
                        }
                        WM_k = WM_k_doc;//obraca w strone gracza
                    }
                    else if (sqrt(abs(ux - WM_x) * abs(ux - WM_x) + abs(uy - WM_y) * abs(uy - WM_y)) <= WM_zasieg - 200.0) {//gdy cel za blisko, oddala sie
                        if (!(WM_x - WM_predkosc.x - predkosc_tla < 200.0)) {//zabezpieczenie przed drgniem niebezpiecznie blisko konca mapy
                            WM_x = WM_x - WM_predkosc.x - predkosc_tla;
                            WM_y = WM_y - WM_predkosc.y;
                            if (WM_war_predkosc >= predkosc_tla && abs(WM_x - ux) <= abs(-WM_predkosc.x - predkosc_tla)) WM_x = ux;//zabezpieczenie przed drganiem na krancu dolnym lub gornym
                        }
                        else {//uruchomienie zabezpieczenia
                            if (WM_war_predkosc < predkosc_tla) WM_x = WM_x + WM_war_predkosc - predkosc_tla;//zabezpieczenie przed drgniem niebezpiecznie blisko konca mapy
                            else {//zabezpieczenie uwzglednia ruch po samej osi y
                                WM_predkosc.x = predkosc_tla;
                                WM_predkosc.y = WM_predkosc.y / abs(WM_predkosc.y) * sqrt((WM_war_predkosc)*WM_war_predkosc - WM_predkosc.x * WM_predkosc.x);
                                WM_y = WM_y - WM_predkosc.y;
                            }
                        }
                        WM_k = WM_k_doc;//obraca w strone gracza
                    }
                    else {//gdy w obtymalnej odleglosci
                        if (WM_war_predkosc < predkosc_tla) WM_x = WM_x + WM_war_predkosc - predkosc_tla;
                        WM_k = WM_k_doc;//obraca w strone gracza
                    }

                }
                break;
            case 'n'://NISZCZYCIEL
                if (bronie[WM_przypisane_dzialka].S_akcja == 'z' && bronie[WM_przypisane_dzialka + 1].S_akcja == 'z') {//jesli dzialka zniszczone, wraca sie po bron
                    if ((WM_k_doc > -90.0 + TOL + WM_war_predkosc && WM_k_doc < 90.0) || WM_k_doc > 270.0 + TOL + WM_war_predkosc) {
                        WM_k_doc = WM_k_doc - WM_war_predkosc;
                        WM_k = WM_k_doc;//ustawia kat
                    }
                    else {
                        if ((WM_k_doc < 270.0 - TOL - WM_war_predkosc && WM_k_doc >= 90.0) || WM_k_doc < -90.0 - TOL - WM_war_predkosc) {
                            WM_k_doc = WM_k_doc + WM_war_predkosc;
                            WM_k = WM_k_doc;//ustawia kat
                        }
                        else {
                            WM_charakter = 'z';
                            WM_k_doc = -90.0;
                            WM_niszczyciel = 0.0;
                            WM_k = WM_k_doc;//ustawia kat
                        }
                    }
                }
                else {//jesli dzialka na skrzydlach nie zniszczone
                    if (bronie[WM_przypisane_dzialka + 1].S_akcja == 'z' && WM_niszczyciel < 180.0 - TOL) {//jesli 1. dzialo zniszczone, obraca sie na druga strone
                        WM_niszczyciel = WM_niszczyciel + WM_war_predkosc;
                        if (WM_niszczyciel > 180.0 - TOL) WM_niszczyciel = 180.0;
                    }
                    WM_obroc(ux, uy, predkosc_tla);

                    //SKLADOWA RUCHU - przyblizenie/ oddalenie
                    WM_predkosc = poz_linia(WM_war_predkosc, ux, uy, WM_k_doc + 90.0, WM_x, WM_y);//ustawia predkosc
                    WM_predkosc = { -WM_predkosc.x, -WM_predkosc.y };//odwraca wektor, pierwotnie od a nie do gracza
                    if (sqrt(abs(ux - WM_x) * abs(ux - WM_x) + abs(uy - WM_y) * abs(uy - WM_y)) >= WM_zasieg - 100.0) {//gdy cel poza zasiegiem, przybliza sie

                        WM_x = WM_x + WM_predkosc.x - predkosc_tla;
                        WM_y = WM_y + WM_predkosc.y;
                        WM_k = WM_k_doc;//obraca w strone gracza
                    }
                    else if (sqrt(abs(ux - WM_x) * abs(ux - WM_x) + abs(uy - WM_y) * abs(uy - WM_y)) <= WM_zasieg - 200.0) {//gdy cel za blisko, oddala sie
                        WM_x = WM_x - WM_predkosc.x - predkosc_tla;
                        WM_y = WM_y - WM_predkosc.y;
                        WM_k = WM_k_doc;//obraca w strone gracza
                    }
                    else {//gdy w obtymalnej odleglosci
                        if (WM_war_predkosc < predkosc_tla) WM_x = WM_x + WM_war_predkosc - predkosc_tla;
                        WM_k = WM_k_doc;//obraca w strone gracza
                    }

                    WM_k_doc = WM_k_doc - 90.0 + WM_niszczyciel;//SKLADOWA RUCHU - KRAZENIE
                }
                WM_predkosc = poz_linia(WM_war_predkosc, ux, uy, WM_k_doc + 90.0, WM_x, WM_y);//ustawia predkosc
                WM_predkosc = { -WM_predkosc.x, -WM_predkosc.y };//odwraca wektor, pierwotnie od a nie do gracza
                if (sqrt(abs(ux - WM_x) * abs(ux - WM_x) + abs(uy - WM_y) * abs(uy - WM_y)) >= WM_zasieg - 100.0) {//gdy cel poza zasiegiem, przybliza sie
                    WM_x = WM_x + WM_predkosc.x;
                    WM_y = WM_y + WM_predkosc.y;
                    WM_k = WM_k_doc;//obraca w strone gracza
                }
                else if (sqrt(abs(ux - WM_x) * abs(ux - WM_x) + abs(uy - WM_y) * abs(uy - WM_y)) <= WM_zasieg - 200.0) {//gdy cel za blisko, oddala sie
                    WM_x = WM_x + WM_predkosc.x;
                    WM_y = WM_y + WM_predkosc.y;
                    WM_k = WM_k_doc;//obraca w strone gracza
                }
                else {//gdy w obtymalnej odleglosci
                    WM_x = WM_x + WM_predkosc.x;
                    WM_y = WM_y + WM_predkosc.y;
                    WM_k = WM_k_doc;//obraca w strone gracza
                }


                break;
            case 'o'://ochroniaz
                if (WM_x >= OknoSzer - 200.0) WM_x = WM_x - WM_war_predkosc - predkosc_tla;//ochroniarz zawsze ma dosc duza szybkosc by opierac sie szybkosci tla, gdy dotrze na miejsce
                else {
                    if (bronie[WM_przypisane_dzialka].S_akcja == 'z' && bronie[WM_przypisane_dzialka + 1].S_akcja == 'z') {
                        if ((WM_k_doc > -90.0 + TOL + WM_war_predkosc && WM_k_doc < 90.0) || WM_k_doc > 270.0 + TOL + WM_war_predkosc) WM_k_doc = WM_k_doc - WM_war_predkosc;
                        else {
                            if ((WM_k_doc < 270.0 - TOL - WM_war_predkosc && WM_k_doc >= 90.0) || WM_k_doc < -90.0 - TOL - WM_war_predkosc) WM_k_doc = WM_k_doc + WM_war_predkosc;
                            else {
                                WM_charakter = 'z';
                                WM_k_doc = -90.0;
                            }
                        }
                    }
                    else WM_obroc(ux, uy, predkosc_tla);//obraca do gracza
                    WM_k = WM_k_doc;
                }
                break;//i tyle
            }
            if (WM_charakter != 'n') { //niszczyciel nie schodzi z mapy. Moze krazyc poza widocznym obszarem
                if (WM_x > OknoSzer + TOL) WM_x = OknoSzer;//granice mapy
                if (WM_y > OknoWys + TOL) WM_y = OknoWys;
                if (WM_y < -TOL) WM_y = 0.0;
            }

            WM_poz_spr(bronie);//Pozycjonowanie broni
            WM_poz_wieze(bronie, sterowanie, ux, uy);//Obrot broni

            WM_DeRec = { (float)WM_x, (float)WM_y, (float)100.0, (float)100.0 };//wyznaczenie prostokata na rysunek
            if (WM_charakter != 'n') {//niszczyciel nie schodzi z mapy. Moze krazyc poza widocznym obszarem
                if (WM_x + WM_srodek.x < TOL) WM_opusc_mape_i_przezbroj(bronie);//wychodzi z mapy
            }
            else if (WM_x + WM_srodek.x < -1000) WM_opusc_mape_i_przezbroj(bronie);//wychodzi z mapy


        }
        else {//zniszczony lub wubuchajacy
            WM_charakter_pierwotny = 'z';
            for (int i = 0; i < 3; i++) {
                sterowanie[WM_przypisane_dzialka + i] = false;
                if (bronie[WM_przypisane_dzialka + i].S_akcja != 'z') bronie[WM_przypisane_dzialka + i].S_akcja = 'z';
            }
            if (WM_aktywnosc == 'w') {//wybuchajacy
                if (WM_animacja_zniszczenia < 36) {
                    WM_animacja_zniszczenia = WM_animacja_zniszczenia + 1;
                    if (WM_animacja_zniszczenia < 21) {
                        WM_x = WM_x + WM_predkosc.x;
                        WM_y = WM_y + WM_predkosc.y;
                    }
                    WM_x = WM_x - predkosc_tla;
                    WM_DeRec = { (float)WM_x, (float)WM_y, (float)100.0, (float)100.0 };//wyznaczenie prostokata na rysunek
                }
                else WM_aktywnosc = 'z';//po animacji
            }
        }
    }

    void WM_obroc(double ux, double uy, double predkosc_tla) {//wyznaczanie kata do gracza
        ux = ux + predkosc_tla; // pozwala czesciowo uwzglednic szybkosc tla przy celowaniu
        double alfa = 180 * acos((ux - WM_x) / (sqrt((ux - WM_x) * (ux - WM_x) + (uy - WM_y) * (uy - WM_y)))) / pi;
        if (ux >= WM_x) {
            if (uy >= WM_y) {//cztery ponizsze wzory bardzo praktyczne, bez ogranicznikow ustawiaja w strone celu w zakresie 360 stopni.
                WM_k_doc = alfa - 90.0 + (180.0 + 0.0);
            }
            else {
                WM_k_doc = -alfa + 90.0 + (0.0);
            }
        }
        else {
            if (uy >= WM_y) {
                WM_k_doc = alfa - 90.0 + (180.0 + 0.0);
            }
            else {
                WM_k_doc = -alfa + 90.0 + (0.0);
            }
        }
        /*if (uy <= WS_y) WS_k_doc = alfa;
        else WS_k_doc = -alfa;*/
        while (WM_k_doc >= 180.0 - TOL) WM_k_doc = WM_k_doc - 360.0;//ograniczniki - przedzial od -180 do 180
        while (WM_k_doc <= -180.0 + TOL) WM_k_doc = WM_k_doc + 360.0;
        ux = ux - predkosc_tla;
    }

    void WM_poz_spr(SPR spr[]) {//ustawia pozycje sprzetow na skrzydlach.
        double kat_pomocniczy = WM_k;
        double rad_kat_pomocniczy = kat_pomocniczy * pi / 180.0;//radiany do trygono.
        switch (CwiKat(kat_pomocniczy)) {//cwiartka ukladu wspolrzednych z srodkiem w srodku Mysliwca
        case '3':
            spr[WM_przypisane_dzialka].S_x = Xwzo(rad_kat_pomocniczy, WM_x, WMPro + TOWKAT, 1.0);
            spr[WM_przypisane_dzialka].S_y = Ywzo(rad_kat_pomocniczy, WM_y, WMPro + TOWKAT, 1.0);
            spr[WM_przypisane_dzialka].T_x = Xwzo(rad_kat_pomocniczy, WM_x, WMPro, 1.0);
            spr[WM_przypisane_dzialka].T_y = Ywzo(rad_kat_pomocniczy, WM_y, WMPro, 1.0);

            spr[WM_przypisane_dzialka + 1].S_x = Xwzo(rad_kat_pomocniczy, WM_x, WMPro + TOWKAT, -1.0);
            spr[WM_przypisane_dzialka + 1].S_y = Ywzo(rad_kat_pomocniczy, WM_y, WMPro + TOWKAT, -1.0);
            spr[WM_przypisane_dzialka + 1].T_x = Xwzo(rad_kat_pomocniczy, WM_x, WMPro, -1.0);
            spr[WM_przypisane_dzialka + 1].T_y = Ywzo(rad_kat_pomocniczy, WM_y, WMPro, -1.0);
            break;
        case '2':
            spr[WM_przypisane_dzialka].S_x = Xwzo(rad_kat_pomocniczy, WM_x, WMPro + TOWKAT, 1.0);
            spr[WM_przypisane_dzialka].S_y = Ywzo(rad_kat_pomocniczy, WM_y, WMPro + TOWKAT, 1.0);
            spr[WM_przypisane_dzialka].T_x = Xwzo(rad_kat_pomocniczy, WM_x, WMPro, 1.0);
            spr[WM_przypisane_dzialka].T_y = Ywzo(rad_kat_pomocniczy, WM_y, WMPro, 1.0);

            spr[WM_przypisane_dzialka + 1].S_x = Xwzo(rad_kat_pomocniczy, WM_x, WMPro + TOWKAT, -1.0);
            spr[WM_przypisane_dzialka + 1].S_y = Ywzo(rad_kat_pomocniczy, WM_y, WMPro + TOWKAT, -1.0);
            spr[WM_przypisane_dzialka + 1].T_x = Xwzo(rad_kat_pomocniczy, WM_x, WMPro, -1.0);
            spr[WM_przypisane_dzialka + 1].T_y = Ywzo(rad_kat_pomocniczy, WM_y, WMPro, -1.0);
            break;
        case '1':
            spr[WM_przypisane_dzialka].S_x = Xwzo(rad_kat_pomocniczy, WM_x, WMPro + TOWKAT, -1.0);
            spr[WM_przypisane_dzialka].S_y = Ywzo(rad_kat_pomocniczy, WM_y, WMPro + TOWKAT, -1.0);
            spr[WM_przypisane_dzialka].T_x = Xwzo(rad_kat_pomocniczy, WM_x, WMPro, -1.0);
            spr[WM_przypisane_dzialka].T_y = Ywzo(rad_kat_pomocniczy, WM_y, WMPro, -1.0);

            spr[WM_przypisane_dzialka + 1].S_x = Xwzo(rad_kat_pomocniczy, WM_x, WMPro + TOWKAT, 1.0);
            spr[WM_przypisane_dzialka + 1].S_y = Ywzo(rad_kat_pomocniczy, WM_y, WMPro + TOWKAT, 1.0);
            spr[WM_przypisane_dzialka + 1].T_x = Xwzo(rad_kat_pomocniczy, WM_x, WMPro, 1.0);
            spr[WM_przypisane_dzialka + 1].T_y = Ywzo(rad_kat_pomocniczy, WM_y, WMPro, 1.0);
            break;
        case '4':
            spr[WM_przypisane_dzialka].S_x = Xwzo(rad_kat_pomocniczy, WM_x, WMPro + TOWKAT, -1.0);
            spr[WM_przypisane_dzialka].S_y = Ywzo(rad_kat_pomocniczy, WM_y, WMPro + TOWKAT, -1.0);
            spr[WM_przypisane_dzialka].T_x = Xwzo(rad_kat_pomocniczy, WM_x, WMPro, -1.0);
            spr[WM_przypisane_dzialka].T_y = Ywzo(rad_kat_pomocniczy, WM_y, WMPro, -1.0);

            spr[WM_przypisane_dzialka + 1].S_x = Xwzo(rad_kat_pomocniczy, WM_x, WMPro + TOWKAT, 1.0);
            spr[WM_przypisane_dzialka + 1].S_y = Ywzo(rad_kat_pomocniczy, WM_y, WMPro + TOWKAT, 1.0);
            spr[WM_przypisane_dzialka + 1].T_x = Xwzo(rad_kat_pomocniczy, WM_x, WMPro, 1.0);
            spr[WM_przypisane_dzialka + 1].T_y = Ywzo(rad_kat_pomocniczy, WM_y, WMPro, 1.0);
            break;
        default:
            break;
        }

        switch (CwiKat(kat_pomocniczy + 90.0)) {//cwiartka ukladu wspolrzednych z srodkiem w srodku Mysliwca
        case '3':
            spr[WM_przypisane_dzialka + 2].S_x = Xwzo(rad_kat_pomocniczy + pi / 2.0, WM_x, WMPro + TOWKAT, 1.0);
            spr[WM_przypisane_dzialka + 2].S_y = Ywzo(rad_kat_pomocniczy + pi / 2.0, WM_y, WMPro + TOWKAT, 1.0);
            spr[WM_przypisane_dzialka + 2].T_x = Xwzo(rad_kat_pomocniczy + pi / 2.0, WM_x, WMPro, 1.0);
            spr[WM_przypisane_dzialka + 2].T_y = Ywzo(rad_kat_pomocniczy + pi / 2.0, WM_y, WMPro, 1.0);
            break;
        case '2':
            spr[WM_przypisane_dzialka + 2].S_x = Xwzo(rad_kat_pomocniczy + pi / 2.0, WM_x, WMPro + TOWKAT, 1.0);
            spr[WM_przypisane_dzialka + 2].S_y = Ywzo(rad_kat_pomocniczy + pi / 2.0, WM_y, WMPro + TOWKAT, 1.0);
            spr[WM_przypisane_dzialka + 2].T_x = Xwzo(rad_kat_pomocniczy + pi / 2.0, WM_x, WMPro, 1.0);
            spr[WM_przypisane_dzialka + 2].T_y = Ywzo(rad_kat_pomocniczy + pi / 2.0, WM_y, WMPro, 1.0);
            break;
        case '1':
            spr[WM_przypisane_dzialka + 2].S_x = Xwzo(rad_kat_pomocniczy + pi / 2.0, WM_x, WMPro + TOWKAT, -1.0);
            spr[WM_przypisane_dzialka + 2].S_y = Ywzo(rad_kat_pomocniczy + pi / 2.0, WM_y, WMPro + TOWKAT, -1.0);
            spr[WM_przypisane_dzialka + 2].T_x = Xwzo(rad_kat_pomocniczy + pi / 2.0, WM_x, WMPro, -1.0);
            spr[WM_przypisane_dzialka + 2].T_y = Ywzo(rad_kat_pomocniczy + pi / 2.0, WM_y, WMPro, -1.0);
            break;
        case '4':
            spr[WM_przypisane_dzialka + 2].S_x = Xwzo(rad_kat_pomocniczy + pi / 2.0, WM_x, WMPro + TOWKAT, -1.0);
            spr[WM_przypisane_dzialka + 2].S_y = Ywzo(rad_kat_pomocniczy + pi / 2.0, WM_y, WMPro + TOWKAT, -1.0);
            spr[WM_przypisane_dzialka + 2].T_x = Xwzo(rad_kat_pomocniczy + pi / 2.0, WM_x, WMPro, -1.0);
            spr[WM_przypisane_dzialka + 2].T_y = Ywzo(rad_kat_pomocniczy + pi / 2.0, WM_y, WMPro, -1.0);
            break;
        default:
            break;
        }

        spr[WM_przypisane_dzialka].S_k = WM_k - 90;//kat sprzetu
        if (spr[WM_przypisane_dzialka].S_k < 0) spr[WM_przypisane_dzialka].S_k = spr[WM_przypisane_dzialka].S_k + 360;
        while (spr[WM_przypisane_dzialka].S_k > 360) spr[WM_przypisane_dzialka].S_k = spr[WM_przypisane_dzialka].S_k - 360;

        if (spr[WM_przypisane_dzialka].S_k > 360) spr[WM_przypisane_dzialka].S_k = spr[WM_przypisane_dzialka].S_k - 360;

        spr[WM_przypisane_dzialka + 1].S_k = WM_k + 90;//kat 2. sprzetu z pary
        if (spr[WM_przypisane_dzialka + 1].S_k < 0) spr[WM_przypisane_dzialka + 1].S_k = spr[WM_przypisane_dzialka + 1].S_k + 360;
        while (spr[WM_przypisane_dzialka + 1].S_k > 360) spr[WM_przypisane_dzialka + 1].S_k = spr[WM_przypisane_dzialka + 1].S_k - 360;

        if (spr[WM_przypisane_dzialka + 1].S_k > 360) spr[WM_przypisane_dzialka + 1].S_k = spr[WM_przypisane_dzialka + 1].S_k - 360;

        spr[WM_przypisane_dzialka + 2].S_k = WM_k;//kat 3. sprzetu na dziobie
        if (spr[WM_przypisane_dzialka + 2].S_k < 0) spr[WM_przypisane_dzialka + 2].S_k = spr[WM_przypisane_dzialka + 2].S_k + 360;
        while (spr[WM_przypisane_dzialka + 2].S_k > 360) spr[WM_przypisane_dzialka + 2].S_k = spr[WM_przypisane_dzialka + 2].S_k - 360;

        if (spr[WM_przypisane_dzialka + 2].S_k > 360) spr[WM_przypisane_dzialka + 2].S_k = spr[WM_przypisane_dzialka + 2].S_k - 360;

    }

    void WM_poz_wieze(SPR spr[], bool sterowanie[], double ux, double uy) {//obraca wiezyczki w strone gracza, jesli ten jest pod dostepnym katem
        for (int j = 0; j < 3; j++) {
            if (spr[WM_przypisane_dzialka + j].S_typ == 'o') {
                if (!(spr[WM_przypisane_dzialka + j].S_rodzaj == 'l' && spr[WM_przypisane_dzialka + j].S_inteligencja)) {
                    double alfa = 180 * acos((ux - spr[WM_przypisane_dzialka + j].T_x) / (sqrt((ux - spr[WM_przypisane_dzialka + j].T_x) * (ux - spr[WM_przypisane_dzialka + j].T_x) + (uy - spr[WM_przypisane_dzialka + j].T_y) * (uy - spr[WM_przypisane_dzialka + j].T_y)))) / pi;
                    if (ux >= spr[WM_przypisane_dzialka + j].T_x) {
                        if (uy >= spr[WM_przypisane_dzialka + j].T_y) {//cztery ponizsze wzory bardzo praktyczne, bez ogranicznikow ustawiaja w strone celu w zakresie 360 stopni.
                            spr[WM_przypisane_dzialka + j].T_k = alfa - 90.0 + (180.0 - spr[WM_przypisane_dzialka + j].S_k);
                        }
                        else {
                            spr[WM_przypisane_dzialka + j].T_k = -alfa + 90.0 - (spr[WM_przypisane_dzialka + j].S_k);
                        }
                    }
                    else {
                        if (uy >= spr[WM_przypisane_dzialka + j].T_y) {
                            spr[WM_przypisane_dzialka + j].T_k = alfa - 90.0 + (180.0 - spr[WM_przypisane_dzialka + j].S_k);
                        }
                        else {
                            spr[WM_przypisane_dzialka + j].T_k = -alfa + 90.0 - (spr[WM_przypisane_dzialka + j].S_k);
                        }
                    }

                    while (spr[WM_przypisane_dzialka + j].T_k >= 180.0 - TOL) spr[WM_przypisane_dzialka + j].T_k = spr[WM_przypisane_dzialka + j].T_k - 360.0;//ograniczniki - przedzial od -180 do 180
                    while (spr[WM_przypisane_dzialka + j].T_k <= -180.0 + TOL) spr[WM_przypisane_dzialka + j].T_k = spr[WM_przypisane_dzialka + j].T_k + 360.0;
                }
                else spr[WM_przypisane_dzialka + j].T_k = 0.0;//jak nie obrotowy


                if (spr[WM_przypisane_dzialka + j].S_rodzaj == 't') {
                    if (WM_tarcza == 33) sterowanie[WM_przypisane_dzialka + j] = true;//generuj
                    else sterowanie[WM_przypisane_dzialka + j] = false;//inaczej  nie strzelaj
                }
                else {
                    if (!((spr[WM_przypisane_dzialka + j].T_k >= 120.0 + TOL) || (spr[WM_przypisane_dzialka + j].T_k <= -120.0 - TOL))) {//jesli cel w dostepnym przedziale katow
                        if (sqrt(abs(ux - spr[WM_przypisane_dzialka + j].T_x) * abs(ux - spr[WM_przypisane_dzialka + j].T_x) + abs(uy - spr[WM_przypisane_dzialka + j].T_y) * abs(uy - spr[WM_przypisane_dzialka + j].T_y)) <= WM_zasieg) sterowanie[WM_przypisane_dzialka + j] = true;//strzela tylko z okreslonej odleglosci - poziom trudnosci wplywa na zasieg
                        else sterowanie[WM_przypisane_dzialka + j] = false;//inaczej  nie strzelaj
                    }
                    else sterowanie[WM_przypisane_dzialka + j] = false;//inaczej  nie strzelaj
                }
                if (spr[WM_przypisane_dzialka + j].T_k >= 120.0 + TOL) spr[WM_przypisane_dzialka + j].T_k = 0.0;//ograniczniki - maks wychylenie o 120 stopni
                if (spr[WM_przypisane_dzialka + j].T_k <= -120.0 - TOL) spr[WM_przypisane_dzialka + j].T_k = 0.0;

                if (WM_celnosc > TOL) {//zmiana odchylenia w czasie
                    double pomdelta = (double)(-1 + (rand() % 600) / 200);//losowanie zmiany
                    //double pomdelta = (double)(-2 + GetRandomValue (0, 4));//losowanie zmiany
                    if (abs(WM_odchylenie + pomdelta) <= 2 * WM_celnosc + TOL) WM_odchylenie = WM_odchylenie + pomdelta;//zmiana odchylenia
                }
                spr[WM_przypisane_dzialka + j].T_k = spr[WM_przypisane_dzialka + j].T_k - WM_celnosc + WM_odchylenie;//kat z odchyleniem za niecelnosc

                if (spr[WM_przypisane_dzialka + j].T_k >= 120.0 + TOL) spr[WM_przypisane_dzialka + j].T_k = 120.0;//ograniczniki - maks wychylenie o 120 stopni (teraz dla niecedlnosci)
                if (spr[WM_przypisane_dzialka + j].T_k <= -120.0 - TOL) spr[WM_przypisane_dzialka + j].T_k = -120.0;



            }
        }
    }

    void WM_opusc_mape_i_przezbroj(SPR bronie[]) {//nie zniszczone mysliwce bez broni zmieniaja charakter na ,,zwykly" i opuszczaja mape by sie dozbroic i wrocic po pewnym czasie.

        WM_aktywnosc = 'p';//poza mapa
        WM_niszczyciel = 0.0; //resetuje parametr, by po powrocie nie bylo problemu z obrotem
        WM_x = OknoSzer + 2560 + rand() % 2561;//nowa pozycja
        WM_y = 50 + rand() % (OknoWys - 49);
        for (int i = 0; i < 3; i++) {//naprawia dzialka
            if (bronie[WM_przypisane_dzialka + i].S_akcja == 'z') {
                bronie[WM_przypisane_dzialka + i].S_inicjuj(true);
            }
        }
        WM_charakter = WM_charakter_pierwotny;//przywraca pierwotny charakter

    }



};//MYSLIWCE - KONIEC



class UFO {//UFO
private:

public:
    Rectangle U_SoRec;//wycinek prostokatny zrodla z ktorego rysowana bedzie tekstura
    Rectangle U_DeRec;//wycinek prostokatny ekranu na ktorym rysowana bedzie tekstura
    bool U_interakcja;//podnoszenie
    int U_dzi_wytrzymalosc;//HP calkowite x/10
    int U_dzi_energia;//EN x/10
    bool U_ruch;//czy w ruchu
    double U_x;//X
    double U_y;//Y
    double U_r;//promien osadzania dzial
    double U_korpus;//HP korpus
    double U_wytrzymalosc;//HP korpus+sprzet
    double U_mak_wytrzymalosc;//HP korpus+sprzet max
    double U_calkowita_energia;//max EN
    double U_energia;//EN
    int U_ladownosc;//max objetosc
    int U_ladunek;//uzyta objetosc
    int U_masa;//masa korpus
    int U_calkowita_masa;//masa korpus + sprzet
    Vector2 U_predkosc;//skladowe szybkosci ruchu po ekranie
    double U_war_predkosc;//szybkosc ruchu - wartosc
    double U_predkosc_tla;//szybkosc przesuwania mapy
    double U_min_predkosc;//minimalna szybkosc
    double U_mak_predkosc;//max szybkosc
    double U_kat_predkosc;//szybkosc obrotu
    double U_kat;//kat glowny
    double U_doc_kat;//dla obrotu o sprzet za pomoca systemu stabilizacji, docelowa zmiana kata
    char U_doc_kat_klawisz;//deaktywuje zmiane na ok 1sekunde, by kontrola byla realna
    double U_rad_kat;//kat w radianach do trygonometrii
    int U_lek_pociski;//amunicja
    int U_cie_pociski;//amunicja
    int U_rakiety;//amunicja
    int U_akumulatory;//dodatkowy magazyn energii;
    Vector2 U_srodek = { (float)100 / 2, (float)100 / 2 };//do wyznaczenia srodka obrotu

    void poz_sprzet(SPR spr[]);

    //Inicjacja wartosci poczatkowych
    void U_inicjuj(SPR spr[]) {
        U_SoRec = { 0, 0, (float)100, (float)100 };
        U_ruch = true;
        U_x = 360.0;
        U_y = 360.0;
        U_r = 35.0;
        U_korpus = 1000;
        U_wytrzymalosc = U_korpus;
        for (int i = 0; i < 8; i++) {
            U_wytrzymalosc = U_wytrzymalosc + spr[i].S_w;
        }
        U_mak_wytrzymalosc = U_wytrzymalosc;
        U_energia = 120000.0;
        U_calkowita_energia = U_energia + 240.0 * U_akumulatory;
        U_energia = U_calkowita_energia;
        U_ladownosc = 1000;
        U_ladunek = U_rakiety * 20 + U_lek_pociski + U_cie_pociski + U_akumulatory * 1;
        U_masa = 1000;
        U_calkowita_masa = U_masa;
        for (int i = 0; i < 8; i++) {
            U_calkowita_masa = U_calkowita_masa + spr[i].S_m;
        }
        U_calkowita_masa = U_calkowita_masa + U_lek_pociski / 10 + U_cie_pociski + U_rakiety * 15;
        U_war_predkosc = 3.0;
        U_predkosc_tla = 3.0;
        U_min_predkosc = 2.0;
        U_mak_predkosc = 6.0;
        U_kat_predkosc = 1.0;
        U_kat = 0, 0;
        U_doc_kat = 0.0;
        U_doc_kat_klawisz = 0;
        U_rad_kat = 0.0;


    }
    //Aktualizacja stanu; badanie klawiszy i dynamiczna aktualizacja danych
    void U_aktualizuj(char sys[], SPR spr[]) {

        if (IsKeyDown('S')) {//interakcja z obiektem
            if (U_energia >= 10) {
                U_energia = U_energia - 3;
                U_interakcja = true;
            }
        }
        else U_interakcja = false;

        if (IsKeyPressed('R')) {//wyrzucenue czesci ladunku. Zmniejsza mase, co pozwala zaoszczedzic energie za ruch;
            if (U_energia >= 10) {
                if (U_rakiety >= 1) U_rakiety = U_rakiety - 1;
                if (U_lek_pociski >= 20) U_lek_pociski = U_lek_pociski - 20;
                else U_lek_pociski = 0;
                if (U_cie_pociski >= 5) U_cie_pociski = U_cie_pociski - 5;
                else U_cie_pociski = 0;
                U_energia = U_energia - 3;
            }
        }

        U_ladunek = U_rakiety * 20 + U_lek_pociski + U_cie_pociski + U_akumulatory * 1;

        U_calkowita_masa = U_masa;
        for (int i = 0; i < 8; i++) {//Suma masy
            U_calkowita_masa = U_calkowita_masa + spr[i].S_m;
        }
        U_calkowita_masa = U_calkowita_masa + U_lek_pociski / 10 + U_cie_pociski + U_rakiety * 15;

        if (sys[0] == 'n' || sys[1] == 'n') {//SYSTEM SAMONAPRAWY
            if (U_korpus < 1000.0) {
                U_korpus = U_korpus + 1.0;
                if (U_korpus > 1000.0) U_korpus = 1000.0;
            }
            else {
                for (int i = 0; i < 8; i++) {
                    double spr_hp = 100.0;
                    switch (spr[i].S_rodzaj) {
                    case 'k'://KARABIN - START
                        spr_hp = 60;
                        break;//KARABIN - KONIEC
                    case 'd'://DZIALO - START
                        spr_hp = 80;
                        break;//DZIALO - KONIEC
                    case 'l'://LASER - START
                        spr_hp = 75;
                        break;//LASER - KONIEC
                    case 'r'://W.RAKIET - START
                        spr_hp = 100;
                        break;//W>RAKIET - KONIEC
                    case '#'://REFLEKTOR - START
                        spr_hp = 30;
                        break;//REFLEKTOR - KONIEC
                    case '>'://DOPALACZ - START
                        spr_hp = 40;
                        break;//REFLEKTOR - KONIEC
                    case 't'://TARCZA - START
                        spr_hp = 200;
                        break;//TARCZA - KONIEC
                    case 'e'://GENERATOR ENERGII - START
                        spr_hp = 100;
                        break;//GENERATOR ENERGII - KONIEC
                    case 'p'://PANCERZ - START
                        spr_hp = 333.0;
                        break;//PANCERZ - KONIEC
                    default:
                        break;
                    }
                    if (spr[i].S_w < spr_hp) {
                        i = 10;
                        spr[i].S_w = spr[i].S_w + 1.0;
                        if (spr[i].S_w > spr_hp) spr[i].S_w = spr_hp;
                    }
                }
            }
        }

        U_wytrzymalosc = U_korpus;//Suma HP
        for (int i = 0; i < 8; i++) {
            U_wytrzymalosc = U_wytrzymalosc + spr[i].S_w;
        }

        U_dzi_wytrzymalosc = 10 * U_wytrzymalosc / U_mak_wytrzymalosc;//Pasek HP x/10
        if (U_korpus < TOL) U_dzi_wytrzymalosc = -1;

        if (IsKeyDown('E')) {//szybkosc++
            if (TOL <= (U_energia - (0.0001 * U_calkowita_masa))) {
                U_energia = U_energia - (0.0001 * U_calkowita_masa);
                if ((U_mak_predkosc - (U_war_predkosc + 0.01)) >= -TOL) U_war_predkosc = U_war_predkosc + 0.01;
            }
        }
        if (IsKeyDown('Q')) {//szybkosc--
            if (TOL <= (U_energia - (0.0001 * U_calkowita_masa))) {
                U_energia = U_energia - (0.0001 * U_calkowita_masa);
                if ((U_war_predkosc - 0.01) - U_min_predkosc >= -TOL) U_war_predkosc = U_war_predkosc - 0.01;
            }
        }
        U_predkosc_tla = U_war_predkosc;//ustawia szybkosc mapy na szybkosc UFO
        //I idea: (0.0001 * U_calkowita_masa / 2)
        //II idea: (int)((double)U_calkowita_masa*(0.01)/4.0)
        U_kat_predkosc = U_war_predkosc / 3;//szybkosc obrotu

        if (IsKeyPressed('W')) {//wlacz/wylacz blokada ruchu
            U_ruch = !U_ruch;
        }

        if (!U_ruch) {//blokada ruchu po ekranie, przydatne, gdy chcesz wycelowac inteligentna rakiete
            U_predkosc = { 0.0, 0.0 };
        }
        else {//wektor szybkosci ruchu po ekranie
            double ux = GetMouseX() - U_x;
            double uy = GetMouseY() - U_y;
            double uz = sqrt(ux * ux + uy * uy);
            if (uz >= TOL) U_predkosc = { float(ux * U_war_predkosc / uz),float(uy * U_war_predkosc / uz) };
            else U_predkosc = { 0.0, 0.0 };
        }

        for (int i = 0; i < 8; i++) {//dodanie wektorow szybkosci od dopalaczy
            if (spr[i].S_rodzaj == '>' && spr[i].S_akcja == 'a') {
                U_predkosc = { U_predkosc.x - float(spr[i].Atak_punkt_krytyczny.x), U_predkosc.y - float(spr[i].Atak_punkt_krytyczny.y) };//++++szybkosc ruchu po ekranie
                U_predkosc_tla = U_predkosc_tla - spr[i].Atak_punkt_krytyczny.x;//dopalacz moze przesuwac mape (skladowa x)
            }
        }

        // zuzycie energii jako paliwa za ruch(ponizej)
        if (TOL <= U_energia - (((U_calkowita_masa * (10 + U_war_predkosc) / 6000.0)))) {
            U_energia = U_energia - (((U_calkowita_masa * (10 + U_war_predkosc) / 6000.0)));
        }
        //I idea: (U_war_predkosc * U_war_predkosc * U_calkowita_masa / 2)
        //II idea: (int)((double)U_calkowita_masa* ((double)20 - U_war_predkosc) / 200.0)
        else U_energia = 0.0;

        if (abs(GetMouseX() - U_x) - U_predkosc.x >= TOL) U_x = U_x + U_predkosc.x;//aktualizacja pozycji
        if (abs(GetMouseY() - U_y) - U_predkosc.y >= TOL) U_y = U_y + U_predkosc.y;

        if (U_x > OknoSzer - 50.0) U_x = OknoSzer - 50.0;
        if (U_x < 50.0) U_x = 50.0;
        if (U_y > OknoWys - 50.0) U_y = OknoWys - 50.0;
        if (U_y < 50.0) U_y = 50.0;

        if (sys[0] == 's' || sys[1] == 's') {
            //stabilizacja - obrot nie w prawo zaleznie od szybkosci, tylko po aktywacji, o sprzet w lewo lub w prawo
            if (U_doc_kat_klawisz == 0) {
                if (IsKeyDown('D')) {//1 w prawo
                    U_doc_kat = U_doc_kat + 45;
                    U_doc_kat_klawisz = 45;//zmiana o 1 sprzet maks co 0.75 sek.
                }
                else if (IsKeyDown('A')) { //1 w lewo
                    U_doc_kat = U_doc_kat - 45;
                    U_doc_kat_klawisz = 45;
                }
            }
            else {//odliczanie miedzy uzyciami obrotu
                U_doc_kat_klawisz = U_doc_kat_klawisz - 1;
            }

            if (U_doc_kat > TOL) {//obrot w prawo
                if (U_doc_kat - U_kat_predkosc > TOL) {
                    U_kat = U_kat + U_kat_predkosc;
                    U_doc_kat = U_doc_kat - U_kat_predkosc;
                }
                else {
                    U_kat = U_kat + U_doc_kat;//granica
                    U_doc_kat = 0.0;
                }
                if (U_kat > 360.0) U_kat = U_kat - 360.0;//aktualizacja danych
                if (U_kat < 0.0) U_kat = U_kat + 360.0;
                U_rad_kat = U_kat * 2 * pi / 360.0;
            }
            else {
                if (U_doc_kat < -TOL) {//obrot w lewo
                    if (U_doc_kat + U_kat_predkosc < -TOL) {
                        U_kat = U_kat - U_kat_predkosc;
                        U_doc_kat = U_doc_kat + U_kat_predkosc;
                    }
                    else {
                        U_kat = U_kat + U_doc_kat;//granica
                        U_doc_kat = 0.0;
                    }
                    if (U_kat > 360.0) U_kat = U_kat - 360.0;//aktualizacja danych
                    if (U_kat < 0.0) U_kat = U_kat + 360.0;
                    U_rad_kat = U_kat * 2 * pi / 360.0;
                }
                else {
                    if (U_kat > 360.0) U_kat = U_kat - 360;//aktualizacja danych
                    if (U_kat < 0.0) U_kat = U_kat + 360;
                    U_rad_kat = U_kat * 2 * pi / 360;
                }
            }
        }

        else {//obrot bez stabilizatora
            U_kat = U_kat + U_kat_predkosc;
            if (U_kat > 360.0) U_kat = U_kat - 360;
            if (U_kat < 0.0) U_kat = U_kat + 360;
            U_rad_kat = U_kat * 2 * pi / 360;
        }
        U_kat = U_kat - 22.5;//przesuniecie usuwajace asymptoty z statycznej pozycji stabilizatora i ulatwiajace dodanie plyty
        U_rad_kat = U_rad_kat - pi / 8;//przesniecie dla wartosci w radianach
        poz_sprz(spr);//pozycjonowanie sprzetu
        U_kat = U_kat + 22.5;//powrot do prawdziwego kata
        poz_wieze(spr);//pozycjonowanie wiezyczek (nie zalezy od U_kat)
        for (int i = 0; i < 8; i++) {//zuzycie energii od sprzetow
            U_energia = U_energia - spr[i].EN_zuzycie;
            spr[i].EN_zuzycie = 0.0;
        }

        if (U_energia > U_calkowita_energia) U_energia = U_calkowita_energia;

        U_dzi_energia = 10 * (U_energia / U_calkowita_energia);//Pasek EN x/10
        if (U_energia < TOL) {
            U_dzi_energia = -1;
            if (U_war_predkosc > TOL) U_war_predkosc = U_war_predkosc - 0.1;
            else U_war_predkosc = 0.0;
        }




    }
    //liczenie obrotu wiez
    void poz_wieze(SPR spr[]) {
        for (int i = 0; i < 8; i++) {
            if (!(spr[i].S_rodzaj == 'l' && spr[i].S_inteligencja)) {
                double alfa = 180 * acos((GetMouseX() - spr[i].T_x) / (sqrt((GetMouseX() - spr[i].T_x) * (GetMouseX() - spr[i].T_x) + (GetMouseY() - spr[i].T_y) * (GetMouseY() - spr[i].T_y)))) / pi;
                if (GetMouseX() >= spr[i].T_x) {
                    if (GetMouseY() >= spr[i].T_y) {//cztery ponizsze wzory bardzo praktyczne, bez ogranicznikow ustawiaja w strone celu w zakresie 360 stopni.
                        spr[i].T_k = alfa - 90.0 + (180.0 - spr[i].S_k);
                    }
                    else {
                        spr[i].T_k = -alfa + 90.0 - (spr[i].S_k);
                    }
                }
                else {
                    if (GetMouseY() >= spr[i].T_y) {
                        spr[i].T_k = alfa - 90.0 + (180.0 - spr[i].S_k);
                    }
                    else {
                        spr[i].T_k = -alfa + 90.0 - (spr[i].S_k);
                    }
                }
                while (spr[i].T_k >= 180.0 - TOL) spr[i].T_k = spr[i].T_k - 360.0;//ograniczniki - przedzial od -180 do 180
                while (spr[i].T_k <= -180.0 + TOL) spr[i].T_k = spr[i].T_k + 360.0;
                if (spr[i].T_k >= 45.0 + TOL) spr[i].T_k = 0.0;//ograniczniki - maks wychylenie o 45 stopni
                if (spr[i].T_k <= -45.0 - TOL) spr[i].T_k = 0.0;
            }
        }
    }

    //liczenie pozycji sprzetu
    void poz_sprz(SPR spr[]) {
        for (int i = 0; i < 4; i++) {//4 pary przeciwlegle
            double kat_pomocniczy = U_kat + 45 * i;

            if (spr[i].S_typ == 'p') kat_pomocniczy = U_kat + 180 * PLYKAT / pi + 45 * i;//plyta ma do blicaenia pozycji inny kat
            switch (CwiKat(kat_pomocniczy)) {//cwiartka ukladu wspolrzednych z srodkiem w srodku UFO
            case '3':
                if (spr[i].S_typ == 'p') {
                    spr[i].S_x = Xwzo(U_rad_kat + PLYKAT, U_x, U_r + PLY, 1.0);
                    spr[i].S_y = Ywzo(U_rad_kat + PLYKAT, U_y, U_r + PLY, 1.0);
                }
                else {
                    spr[i].S_x = Xwzo(U_rad_kat, U_x, U_r, 1.0);
                    spr[i].S_y = Ywzo(U_rad_kat, U_y, U_r, 1.0);
                    spr[i].T_x = Xwzo(U_rad_kat, U_x, U_r - TOWKAT, 1.0);
                    spr[i].T_y = Ywzo(U_rad_kat, U_y, U_r - TOWKAT, 1.0);
                }

                break;
            case '2':
                if (spr[i].S_typ == 'p') {
                    spr[i].S_x = Xwzo(U_rad_kat + PLYKAT, U_x, U_r + PLY, 1.0);
                    spr[i].S_y = Ywzo(U_rad_kat + PLYKAT, U_y, U_r + PLY, 1.0);
                }
                else {
                    spr[i].S_x = Xwzo(U_rad_kat, U_x, U_r, 1.0);
                    spr[i].S_y = Ywzo(U_rad_kat, U_y, U_r, 1.0);
                    spr[i].T_x = Xwzo(U_rad_kat, U_x, U_r - TOWKAT, 1.0);
                    spr[i].T_y = Ywzo(U_rad_kat, U_y, U_r - TOWKAT, 1.0);
                }

                break;
            case '1':
                if (spr[i].S_typ == 'p') {
                    spr[i].S_x = Xwzo(U_rad_kat + PLYKAT, U_x, U_r + PLY, -1.0);
                    spr[i].S_y = Ywzo(U_rad_kat + PLYKAT, U_y, U_r + PLY, -1.0);
                }
                else {
                    spr[i].S_x = Xwzo(U_rad_kat, U_x, U_r, -1.0);
                    spr[i].S_y = Ywzo(U_rad_kat, U_y, U_r, -1.0);
                    spr[i].T_x = Xwzo(U_rad_kat, U_x, U_r - TOWKAT, -1.0);
                    spr[i].T_y = Ywzo(U_rad_kat, U_y, U_r - TOWKAT, -1.0);
                }

                break;
            case '4':
                if (spr[i].S_typ == 'p') {
                    spr[i].S_x = Xwzo(U_rad_kat + PLYKAT, U_x, U_r + PLY, -1.0);
                    spr[i].S_y = Ywzo(U_rad_kat + PLYKAT, U_y, U_r + PLY, -1.0);
                }
                else {
                    spr[i].S_x = Xwzo(U_rad_kat, U_x, U_r, -1.0);
                    spr[i].S_y = Ywzo(U_rad_kat, U_y, U_r, -1.0);
                    spr[i].T_x = Xwzo(U_rad_kat, U_x, U_r - TOWKAT, -1.0);
                    spr[i].T_y = Ywzo(U_rad_kat, U_y, U_r - TOWKAT, -1.0);
                }

                break;
            default:
                break;
            }

            kat_pomocniczy = U_kat + 45 * i;
            if (spr[i + 4].S_typ == 'p') kat_pomocniczy = U_kat + 180 * PLYKAT / pi + 45 * i;//plyta ma do blicaenia pozycji inny kat
            switch (CwiKat(kat_pomocniczy)) {//cwiartka ukladu wspolrzednych z srodkiem w srodku UFO
            case '3':

                if (spr[i + 4].S_typ == 'p') {
                    spr[i + 4].S_x = Xwzo(U_rad_kat + PLYKAT, U_x, U_r + PLY, -1.0);
                    spr[i + 4].S_y = Ywzo(U_rad_kat + PLYKAT, U_y, U_r + PLY, -1.0);
                }
                else {
                    spr[i + 4].S_x = Xwzo(U_rad_kat, U_x, U_r, -1.0);
                    spr[i + 4].S_y = Ywzo(U_rad_kat, U_y, U_r, -1.0);
                    spr[i + 4].T_x = Xwzo(U_rad_kat, U_x, U_r - TOWKAT, -1.0);
                    spr[i + 4].T_y = Ywzo(U_rad_kat, U_y, U_r - TOWKAT, -1.0);
                }
                break;
            case '2':

                if (spr[i + 4].S_typ == 'p') {
                    spr[i + 4].S_x = Xwzo(U_rad_kat + PLYKAT, U_x, U_r + PLY, -1.0);
                    spr[i + 4].S_y = Ywzo(U_rad_kat + PLYKAT, U_y, U_r + PLY, -1.0);
                }
                else {
                    spr[i + 4].S_x = Xwzo(U_rad_kat, U_x, U_r, -1.0);
                    spr[i + 4].S_y = Ywzo(U_rad_kat, U_y, U_r, -1.0);
                    spr[i + 4].T_x = Xwzo(U_rad_kat, U_x, U_r - TOWKAT, -1.0);
                    spr[i + 4].T_y = Ywzo(U_rad_kat, U_y, U_r - TOWKAT, -1.0);
                }
                break;
            case '1':

                if (spr[i + 4].S_typ == 'p') {
                    spr[i + 4].S_x = Xwzo(U_rad_kat + PLYKAT, U_x, U_r + PLY, 1.0);
                    spr[i + 4].S_y = Ywzo(U_rad_kat + PLYKAT, U_y, U_r + PLY, 1.0);
                }
                else {
                    spr[i + 4].S_x = Xwzo(U_rad_kat, U_x, U_r, 1.0);
                    spr[i + 4].S_y = Ywzo(U_rad_kat, U_y, U_r, 1.0);
                    spr[i + 4].T_x = Xwzo(U_rad_kat, U_x, U_r - TOWKAT, 1.0);
                    spr[i + 4].T_y = Ywzo(U_rad_kat, U_y, U_r - TOWKAT, 1.0);
                }
                break;
            case '4':

                if (spr[i + 4].S_typ == 'p') {
                    spr[i + 4].S_x = Xwzo(U_rad_kat + PLYKAT, U_x, U_r + PLY, 1.0);
                    spr[i + 4].S_y = Ywzo(U_rad_kat + PLYKAT, U_y, U_r + PLY, 1.0);
                }
                else {
                    spr[i + 4].S_x = Xwzo(U_rad_kat, U_x, U_r, 1.0);
                    spr[i + 4].S_y = Ywzo(U_rad_kat, U_y, U_r, 1.0);
                    spr[i + 4].T_x = Xwzo(U_rad_kat, U_x, U_r - TOWKAT, 1.0);
                    spr[i + 4].T_y = Ywzo(U_rad_kat, U_y, U_r - TOWKAT, 1.0);
                }
                break;
            default:
                break;
            }


            spr[i].S_k = U_kat + 45 * i - 90;//kat sprzetu
            if (spr[i].S_k < 0) spr[i].S_k = spr[i].S_k + 360;
            while (spr[i].S_k > 360) spr[i].S_k = spr[i].S_k - 360;

            if (spr[i].S_k > 360) spr[i].S_k = spr[i].S_k - 360;

            spr[i + 4].S_k = U_kat + 45 * (i + 4) - 90;//kat 2. sprzetu z pary
            if (spr[i + 4].S_k < 0) spr[i + 4].S_k = spr[i + 4].S_k + 360;
            while (spr[i + 4].S_k > 360) spr[i + 4].S_k = spr[i + 4].S_k - 360;

            if (spr[i + 4].S_k > 360) spr[i + 4].S_k = spr[i + 4].S_k - 360;

            U_rad_kat = U_rad_kat + pi / 4;//kat dla nastepnego sprzetu
        }
    }

};


double Xwzo(double k, double a, double r, double znak) {//liczenie X sprzetu
    if (abs(k - pi / 2) > TOL && abs(k - 3 * pi / 2) > TOL) return (a * tan(k) * tan(k) + a + znak * sqrt(r * r * (tan(k) * tan(k) + 1))) / (tan(k) * tan(k) + 1);
    else {
        return a;//przypadek asymptoty tangens
    }
}
double Ywzo(double k, double b, double r, double znak) {//liczenie Y sprzetu
    if (abs(k - pi / 2) > TOL && abs(k - 3 * pi / 2) > TOL) return (b * tan(k) * tan(k) + b + znak * tan(k) * sqrt(r * r * (tan(k) * tan(k) + 1))) / (tan(k) * tan(k) + 1);
    else {
        if (Ywzo(k - pi / 4, b, r, znak) > b) {//przypadek asymptoty tangens
            return (b + r);
        }
        else {
            return (b - r);
        }
    }
}


char CwiKat(double kat) {//sprawdzanie cwiartki ukl.wpolrzednych.
    while (kat <= -TOL) {
        kat = kat + 360.0;
    }
    while (kat - 360.0 >= TOL) {
        kat = kat - 360.0;
    }
    if (-TOL >= kat - 90.0 && kat >= -TOL) return '1';
    else {
        if (TOL >= kat - 180.0 && kat - 90.0 >= -TOL) return '2';
        else {
            if (-TOL >= kat - 270.0 && kat - 180.0 >= -TOL) return '3';
            else {
                if (TOL >= kat - 360.0 && kat - 270.0 >= -TOL) return '4';
                else return '1';
            }
        }
    }
}