#pragma once
#include "raylib.h"
#include <cstdlib>
#include <math.h>
#include <cstdbool>
#include <ctime>

#define TOL (double)(1e-12)//TOLERANCJA
#define pi 3.141592653589793238362643383279502884197169399375//M_PI mi nie dziala...
#define l_przesuniecie_lufy 12//odleglosc miedzy zaczepem a wylotem lufy w dzialku laserowym
#define PLY 8.5//przesuniecie promienia dla plyty
#define PLYKAT (pi/55.0)//przesuniecie kata dla plyty
#define TOWKAT 6.0//przesuniecie promienia dla wiezy
#define OknoSzer 1280//szerokosc okna
#define OknoWys 720//wysokosc okna
#define PlyPancerzMin 6//minimalna redukcja za pancerz
#define PlyPancerzMax 9//maksymalna redukcja za pancerz
#define PlyPancerzPro 18.0//promien dzialania pancerza
#define PlyPancerzHP 100.0//maksymalne HP zbroi
#define UFOPro 33.0//promien obszaru na ktorym mozna trafic UFO (od srodka)
#define WMPro 26.0//promien rozstawienia wiezyczek na mysliwcu
#define KARKAT 15.0//kat przesuniecia niezbedny do wyznaczenia miejsca wygenerowania pocisku dla lufy karabinu

//PUNKTY:
#define PKT_OGNIK 1.0//pkt za eliminacje ognika
#define PKT_PILA 5.0//pkt za eliminacje pancerza ognika
#define PKT_STRZELEC 10.0//pkt za eliminacje strzelca
#define PKT_MYSLIWIEC 50.0//pkt za eliminacje mysliwca

Vector2 poz_linia(double R, double ux, double uy, double kat, double x, double y);//prototypy
void Klaw_aktualizuj(bool tab[]);







//TESTOWY PRZECIWNIK:
//class Koksik {
//public:
//    Rectangle K_DeRec = { (float)1100,(float)360,(float)100,(float)100 };
//    double W_x = 1100.0;//X
//    double W_y = 360.0;//Y
//    double W_r = 50.0;//Promien
//    double W_w = 1000000.0;//HP
//    double W_pancerz = 0.0;//Pancerz
//    char W_ukryty = '0';//Ukryte obiekty mozna wykryc reflektorem
//    /*
//    0 - widoczny
//    n - niewidoczny
//    od 'n' do 'n' + 10 tymczasowo odkryty
//    */
//    void W_aktualizuj() {//testowa funkcja pod dzialanie reflektora
//        if (W_ukryty > 'n' && W_ukryty != '0') W_ukryty = W_ukryty - 1;
//    }
//
//};


class Tarcza {//TARCZE ENERGETYCZNE
public:
    Rectangle T_DeRec = { (float)0.0,(float)0.0,(float)30.0,(float)20.0 };//prostokat na rysunek
    Vector2 T_srodek = { (float)15.0, (float)10.0 };//punkt zaczepu powyzszego prostokata
    double T_x;//X
    double T_y;//Y
    double T_Dx;//zasieg po x wzglednym
    double T_Dy;//zasieg po y wzglednym
    double T_w = 148.0;//HP i czas aktywnosci
    double T_k;//kat
    double T_war_predkosc;//szybkosc - wartosc
    Vector2 T_predkosc;//predkosc na wspolrzedne
    int T_zatrzymanie;//efekt zatrzymania wiazka lasera
    bool T_aktywna = false;//czy aktywna
    double T_droga;//parametr do efektow zmiennych w czasie

    void T_generuj(double X, double Y, double kat) {//ustawia wszystkie parametry po wygenerowaniu;
        T_DeRec = { (float)0.0,(float)0.0,(float)30.0,(float)20.0 };
        T_srodek = { (float)15.0, (float)10.0 };
        T_x = X;//pozycjonuje przy sprzecie
        T_y = Y;//-||-
        T_k = kat + 270.0;//ustawia kierunek; roznice pewnie wynikaja z orientacji, nie grzebalbym juz w starym kodzie tylko manipulowal roznicami, skoro wszystko dziala
        T_Dx = 14.0;
        T_Dy = 7.0;
        T_w = 14.8;//ilosc trafien niezbedna do przeciazenia tarczy. Maleje tez z czasem aktywnosci
        T_war_predkosc = 0.5;//szybkosc
        T_zatrzymanie = 0;//nie zatrzymana
        T_aktywna = true;//istnieje
        T_droga = 0.0;//zeruje startowe odliczanie
        T_predkosc = { (float)0.0,(float)0.0 };//zeruje startowy wektor szybkosci

    }

    void T_aktualizuj(double ux, double uy) {//aktualizuje stan tarczy
        if (T_w < TOL) T_aktywna = false;//jesli zniszczona/rozproszona jest usuwana
        if (T_aktywna) {//gdy istnieje

            T_war_predkosc = 0.5;//szybkosc
            T_predkosc = poz_linia(T_war_predkosc, ux, uy, T_k, T_x, T_y);//predkosc
            if (T_zatrzymanie == 0) {//jesli nie trafiana laserem
                T_x = T_x + T_predkosc.x;//zmiana pozycji
                T_y = T_y + T_predkosc.y;//zmiana pozycji
                T_droga = T_droga + 1.0 / 60.0;//zmiana parametru do rozszerzania i zanikania
                T_w = T_w - 0.1 * T_droga;//rozpraszanie
            }
            else {
                T_zatrzymanie = T_zatrzymanie - 1;//odliczanie do ponownego ruchu
                T_war_predkosc = -1.0 / 9.0;//drobna animacja cofania
            }
            T_DeRec = { (float)T_x,(float)T_y,(float)(30.0 * (1.0 + 2 * T_droga)),(float)(20.0 * (1.0 + T_droga)) };//rozszerzanie
            T_Dx = T_DeRec.width / 2.0;//widelki dzialania
            T_Dy = T_DeRec.height / 2.0;//widelki dzialania
            T_srodek = { (float)(T_DeRec.width / 2.0), (float)(T_DeRec.height / 2.0) };//aktualizacja punktu zaczepu

            //if (T_droga >= 2.0) T_aktywna = false;
        }
    }

};



class Rakieta {//Pociski rakietowe
public:
    bool RP_wrog = false;//czy nalezy do przeciwnika?
    bool RP_inteligencja = false;//czy kierowana?
    Rectangle RP_DeRec = { (float)0.0,(float)0.0,(float)7.0,(float)19.0 };//prostokat na rysunek
    Vector2 RP_srodek = { (float)3.5, (float)12.5 };//punkt zaczepu powyzszego prostokata
    double RP_x;//X
    double RP_y;//Y
    double RP_px;//X pierwotny (orientacja kierunku do wyznaczenia wektorow)
    double RP_py;//Y pierwotny
    double RP_r = 1.5;//promien
    double RP_w = 10.0;//HP
    double RP_k;//kat
    double RP_war_predkosc;//szybkosc - wartosc
    Vector2 RP_predkosc;//predkosc na wspolrzedne
    double RP_droga;//parametr do efektow zwiazanych z zasiegiem
    char RP_aktywna = 'z';//czy istnieje
    double sila;//losowa moc razenia
    int RP_animacja = 0;//do animacji wybuchu

    void RP_generuj(double X, double Y, double ux, double uy, double kat, bool wroga, bool inteligencja) {//ustawia wszystkie parametry po wygenerowaniu;
        RP_wrog = wroga;//wlasciciel
        RP_DeRec = { (float)0.0,(float)0.0,(float)7.0,(float)19.0 };//prostokat na rysunek, 13 nie 19 bez ,,ogona"
        RP_srodek = { (float)3.5, (float)12.5 };//punkt zaczepu powyzszego prostokata 12.5 = 13/2 + (19 - 13) (srodek rakiety bez ogona)
        RP_x = X;//pozycjonuje przy sprzecie
        RP_y = Y;//-||-
        RP_px = ux;//ustawia punkt odniesienia
        RP_py = uy;
        RP_k = kat + 270.0;//ustawia kierunek; roznice pewnie wynikaja z orientacji, nie grzebalbym juz w starym kodzie tylko manipulowal roznicami, skoro wszystko dziala
        RP_r = 2.0;
        RP_war_predkosc = 2.4;//szybkosc (ostatecznie zwielokrotniona)
        RP_droga = 0.0;//zeruje startowe odliczanie
        RP_predkosc = { (float)0.0,(float)0.0 };//zeruje startowy wektor szybkosci
        RP_aktywna = 'a';
        RP_w = 10.0;
        RP_inteligencja = inteligencja;
        RP_animacja = 0;

    }

    void RP_aktualizuj(double* wynik, double predkosc_tla, double ux, double uy, double* uw, Rakieta rakiety2[], int RL_rakiety2, Tarcza tarcze2[], int RL_tarcze2, double* spr_x2[], double* spr_y2[], double* spr_w2[], char* spr_t2[], char* spr_r2[], char* spr_a2[], Rakieta rakiety[], int RL_rakiety, Tarcza tarcze[], int RL_tarcze, double* spr_x[], double* spr_y[], double* spr_w[], char* spr_t[], char* spr_r[], char* spr_a[], char* mysliwce_a[], double* mysliwce_x[], double* mysliwce_y[], double* mysliwce_r[], double* mysliwce_w[], double* mysliwce_p[], int RL_mysliwce, char* ogniki_a[], char* ogniki_charakter[], char* ogniki_kolor[], int* ogniki_sp[], double* ogniki_x[], double* ogniki_y[], double* ogniki_r[], double* ogniki_w[], double* ogniki_p[], int RL_ogniki, char* strzelcy_a[], double* strzelcy_x[], double* strzelcy_y[], double* strzelcy_r[], double* strzelcy_w[], double* strzelcy_p[], int RL_strzelcy) {//aktualizuje stan tarczy

        if (RP_inteligencja && !RP_wrog && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) RP_aktywna = 'w';
        if (RP_w < TOL) {
            RP_aktywna = 'w';
        }
        if (RP_aktywna == 'a') {
            if (RP_droga >= 50.0) RP_war_predkosc = 2.4;//szybkosc
            else RP_war_predkosc = 1.0;//szybkosc - start
            if (RP_inteligencja && RP_droga >= 50.0) {//kierowana zmienia trajektorie, gdy minie dosc czasu od wystrzelenia
                if (RP_wrog) {
                    RP_obroc(ux, uy);
                    RP_predkosc = poz_linia(RP_war_predkosc, RP_px, RP_py, RP_k, ux, uy);//wrogie do gracza
                }
                else {
                    RP_obroc((double)GetMouseX(), (double)GetMouseY());
                    RP_predkosc = poz_linia(RP_war_predkosc, RP_px, RP_py, RP_k, (double)GetMouseX(), (double)GetMouseY());//wlasne do kursora myszy
                }
            }
            else RP_predkosc = poz_linia(RP_war_predkosc, RP_px, RP_py, RP_k, RP_x, RP_y);//predkosc
            for (int i = 0; i < 10; i++) {
                RP_x = RP_x + RP_predkosc.x;//zmiana pozycji
                RP_y = RP_y + RP_predkosc.y;//zmiana pozycji
                RP_droga = RP_droga + RP_war_predkosc;//zmiana przebytej drogi
                sila = (double)(5 + abs(rand() % 56));// 5 - 50: sila razenia od samego trafienia 
                if (!RP_wrog) {//gracza
                    if (0 < RP_spr_trafienia(rakiety, RL_rakiety, tarcze, RL_tarcze, spr_x, spr_y, spr_w, spr_t, spr_r, spr_a, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, RL_mysliwce, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, RL_ogniki, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, RL_strzelcy, RP_x, RP_y, RP_r, true)) {
                        i = 100;
                        RP_aktywna = 'w';
                    }
                }
                else {//wroga
                    if (0 < RP_wrog_spr_trafienia(rakiety2, RL_rakiety2, sila, ux, uy, uw, spr_x2, spr_y2, spr_w2, spr_t2, spr_r2, spr_a2, tarcze2, RL_tarcze2, RP_x, RP_y, RP_r, true)) {
                        i = 100;
                        RP_aktywna = 'w';
                    }
                }
                //jak trafia w cokolwiek, wybucha
            }
            RP_DeRec = { (float)RP_x,(float)RP_y,(float)(7.0),(float)(19.0) };//obszar rysowania
            if (RP_inteligencja) {
                RP_px = RP_x;
                RP_py = RP_y;
            }
            if (RP_droga >= 2000.0) RP_aktywna = 'w';
            if (RP_x > 2 * OknoSzer || RP_x < -OknoSzer || RP_y > 2 * OknoWys || RP_y < -OknoWys) RP_aktywna = 'z';//opuszczenie mapy
        }
        else if (RP_aktywna == 'w') {
            //RP_x = RP_x - predkosc_tla;
            RP_animacja = RP_animacja + 1;
            switch (RP_animacja / 3) {
            case 0:
                RP_srodek = { (float)49.5, (float)49.5 };
                RP_DeRec = { (float)RP_x,(float)RP_y,(float)(99.0),(float)(99.0) };//obszar rysowania
                sila = (double)(10 + abs(rand() % 3));// 10 - 12: sila razenia
                RP_r = 12.5;//promien razenia
                RP_w = (double)(-RP_spr_trafienia(rakiety, RL_rakiety, tarcze, RL_tarcze, spr_x, spr_y, spr_w, spr_t, spr_r, spr_a, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, RL_mysliwce, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, RL_ogniki, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, RL_strzelcy, RP_x, RP_y, RP_r, true));//HP juz bez znaczenia, wiec mozna go uzyc do wywolania funkcji.
                RP_w = (double)(-RP_wrog_spr_trafienia(rakiety2, RL_rakiety2, sila, ux, uy, uw, spr_x2, spr_y2, spr_w2, spr_t2, spr_r2, spr_a2, tarcze2, RL_tarcze2, RP_x, RP_y, RP_r, true));//HP juz bez znaczenia, wiec mozna go uzyc do wywolania funkcji.
                break;
            case 1:
                RP_srodek = { (float)49.5, (float)49.5 };
                RP_DeRec = { (float)RP_x,(float)RP_y,(float)(99.0),(float)(99.0) };//obszar rysowania
                sila = (double)(5 + abs(rand() % 16));// 5 - 20: sila razenia
                RP_r = 17.5;//promien razenia
                RP_w = (double)(-RP_spr_trafienia(rakiety, RL_rakiety, tarcze, RL_tarcze, spr_x, spr_y, spr_w, spr_t, spr_r, spr_a, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, RL_mysliwce, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, RL_ogniki, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, RL_strzelcy, RP_x, RP_y, RP_r, true));//HP juz bez znaczenia, wiec mozna go uzyc do wywolania funkcji.
                RP_w = (double)(-RP_wrog_spr_trafienia(rakiety2, RL_rakiety2, sila, ux, uy, uw, spr_x2, spr_y2, spr_w2, spr_t2, spr_r2, spr_a2, tarcze2, RL_tarcze2, RP_x, RP_y, RP_r, true));//HP juz bez znaczenia, wiec mozna go uzyc do wywolania funkcji.
                break;
            case 2:
                RP_srodek = { (float)49.5, (float)49.5 };
                RP_DeRec = { (float)RP_x,(float)RP_y,(float)(99.0),(float)(99.0) };//obszar rysowania
                sila = (double)(5 + abs(rand() % 11));// 5 - 15: sila razenia
                RP_r = 22.5;//promien razenia
                RP_w = (double)(-RP_spr_trafienia(rakiety, RL_rakiety, tarcze, RL_tarcze, spr_x, spr_y, spr_w, spr_t, spr_r, spr_a, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, RL_mysliwce, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, RL_ogniki, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, RL_strzelcy, RP_x, RP_y, RP_r, true));//HP juz bez znaczenia, wiec mozna go uzyc do wywolania funkcji.
                RP_w = (double)(-RP_wrog_spr_trafienia(rakiety2, RL_rakiety2, sila, ux, uy, uw, spr_x2, spr_y2, spr_w2, spr_t2, spr_r2, spr_a2, tarcze2, RL_tarcze2, RP_x, RP_y, RP_r, true));//HP juz bez znaczenia, wiec mozna go uzyc do wywolania funkcji.
                break;
            case 3:
                RP_srodek = { (float)49.5, (float)49.5 };
                RP_DeRec = { (float)RP_x,(float)RP_y,(float)(99.0),(float)(99.0) };//obszar rysowania
                sila = (double)(3 + abs(rand() % 13));// 3 - 15: sila razenia
                RP_r = 30.0;//promien razenia
                RP_w = (double)(-RP_spr_trafienia(rakiety, RL_rakiety, tarcze, RL_tarcze, spr_x, spr_y, spr_w, spr_t, spr_r, spr_a, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, RL_mysliwce, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, RL_ogniki, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, RL_strzelcy, RP_x, RP_y, RP_r, true));//HP juz bez znaczenia, wiec mozna go uzyc do wywolania funkcji.
                RP_w = (double)(-RP_wrog_spr_trafienia(rakiety2, RL_rakiety2, sila, ux, uy, uw, spr_x2, spr_y2, spr_w2, spr_t2, spr_r2, spr_a2, tarcze2, RL_tarcze2, RP_x, RP_y, RP_r, true));//HP juz bez znaczenia, wiec mozna go uzyc do wywolania funkcji.
                break;
            case 4:
                RP_srodek = { (float)49.5, (float)49.5 };
                RP_DeRec = { (float)RP_x,(float)RP_y,(float)(99.0),(float)(99.0) };//obszar rysowania
                sila = (double)(3 + abs(rand() % 13));// 3 - 15: sila razenia
                RP_r = 40.0;//promien razenia
                RP_w = (double)(-RP_spr_trafienia(rakiety, RL_rakiety, tarcze, RL_tarcze, spr_x, spr_y, spr_w, spr_t, spr_r, spr_a, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, RL_mysliwce, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, RL_ogniki, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, RL_strzelcy, RP_x, RP_y, RP_r, true));//HP juz bez znaczenia, wiec mozna go uzyc do wywolania funkcji.
                RP_w = (double)(-RP_wrog_spr_trafienia(rakiety2, RL_rakiety2, sila, ux, uy, uw, spr_x2, spr_y2, spr_w2, spr_t2, spr_r2, spr_a2, tarcze2, RL_tarcze2, RP_x, RP_y, RP_r, true));//HP juz bez znaczenia, wiec mozna go uzyc do wywolania funkcji.
                break;
            case 5:
                RP_srodek = { (float)66.5, (float)66.5 };
                RP_DeRec = { (float)RP_x,(float)RP_y,(float)(133.0),(float)(133.0) };//obszar rysowania
                sila = (double)(20 + abs(rand() % 6));// 20 - 25: sila razenia
                RP_r = 50.0;//promien razenia
                RP_w = (double)(-RP_spr_trafienia(rakiety, RL_rakiety, tarcze, RL_tarcze, spr_x, spr_y, spr_w, spr_t, spr_r, spr_a, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, RL_mysliwce, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, RL_ogniki, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, RL_strzelcy, RP_x, RP_y, RP_r, true));//HP juz bez znaczenia, wiec mozna go uzyc do wywolania funkcji.
                RP_w = (double)(-RP_wrog_spr_trafienia(rakiety2, RL_rakiety2, sila, ux, uy, uw, spr_x2, spr_y2, spr_w2, spr_t2, spr_r2, spr_a2, tarcze2, RL_tarcze2, RP_x, RP_y, RP_r, true));//HP juz bez znaczenia, wiec mozna go uzyc do wywolania funkcji.
                break;
            case 6:
                RP_srodek = { (float)66.5, (float)66.5 };
                RP_DeRec = { (float)RP_x,(float)RP_y,(float)(133.0),(float)(133.0) };//obszar rysowania
                sila = (double)(20 + abs(rand() % 6));// 20 - 25: sila razenia
                RP_r = 55.0;//promien razenia
                RP_w = (double)(-RP_spr_trafienia(rakiety, RL_rakiety, tarcze, RL_tarcze, spr_x, spr_y, spr_w, spr_t, spr_r, spr_a, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, RL_mysliwce, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, RL_ogniki, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, RL_strzelcy, RP_x, RP_y, RP_r, true));//HP juz bez znaczenia, wiec mozna go uzyc do wywolania funkcji.
                RP_w = (double)(-RP_wrog_spr_trafienia(rakiety2, RL_rakiety2, sila, ux, uy, uw, spr_x2, spr_y2, spr_w2, spr_t2, spr_r2, spr_a2, tarcze2, RL_tarcze2, RP_x, RP_y, RP_r, true));//HP juz bez znaczenia, wiec mozna go uzyc do wywolania funkcji.
                break;
            case 7:
                RP_srodek = { (float)66.5, (float)66.5 };
                RP_DeRec = { (float)RP_x,(float)RP_y,(float)(133.0),(float)(133.0) };//obszar rysowania
                sila = (double)(1 + abs(rand() % 5));// 1 - 5: sila razenia
                RP_r = 62.0;//promien razenia
                RP_w = (double)(-RP_spr_trafienia(rakiety, RL_rakiety, tarcze, RL_tarcze, spr_x, spr_y, spr_w, spr_t, spr_r, spr_a, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, RL_mysliwce, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, RL_ogniki, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, RL_strzelcy, RP_x, RP_y, RP_r, true));//HP juz bez znaczenia, wiec mozna go uzyc do wywolania funkcji.
                RP_w = (double)(-RP_wrog_spr_trafienia(rakiety2, RL_rakiety2, sila, ux, uy, uw, spr_x2, spr_y2, spr_w2, spr_t2, spr_r2, spr_a2, tarcze2, RL_tarcze2, RP_x, RP_y, RP_r, true));//HP juz bez znaczenia, wiec mozna go uzyc do wywolania funkcji.
                break;
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
                RP_srodek = { (float)66.5, (float)66.5 };
                RP_DeRec = { (float)RP_x,(float)RP_y,(float)(133.0),(float)(133.0) };//obszar rysowania
                break;
            default:
                RP_aktywna = 'z';
                sila = 0.0;
            }


        }
    }

    int RP_spr_trafienia(Rakieta rakiety[], int RL_rakiety, Tarcza tarcze[], int RL_tarcze, double* spr_x[], double* spr_y[], double* spr_w[], char* spr_t[], char* spr_r[], char* spr_a[], char* mysliwce_a[], double* mysliwce_x[], double* mysliwce_y[], double* mysliwce_r[], double* mysliwce_w[], double* mysliwce_p[], int RL_mysliwce, char* ogniki_a[], char* ogniki_charakter[], char* ogniki_kolor[], int* ogniki_sp[], double* ogniki_x[], double* ogniki_y[], double* ogniki_r[], double* ogniki_w[], double* ogniki_p[], int RL_ogniki, char* strzelcy_a[], double* strzelcy_x[], double* strzelcy_y[], double* strzelcy_r[], double* strzelcy_w[], double* strzelcy_p[], int RL_strzelcy, double ax, double ay, double ar, bool realne) {//zlicza wrogow z wybranego zbioru, ktorych pozycje sa odlegle o nie wiecej niz promien przeciwnika + promien ataku w punkcie.
        int a = 0;
        //realne - czy zadaje uszkodzenia? Uzywane do rozroznienia sprawdzania inteligentnego i rzeczywistego strzalu.
        for (int l = 0; l < RL_tarcze; l++) {//trafienia w tarcze
            if (tarcze[l].T_aktywna) {//jesli tarcza aktywna/istnieje i jeszcze nie trafiona
                bool trafienie = false;//Tutaj przejscie po kilku punktach wzdluz tarczy i badanie dla nich promienia od punktu
                if (sqrt((ax - tarcze[l].T_x) * (ax - tarcze[l].T_x) + (ay - tarcze[l].T_y) * (ay - tarcze[l].T_y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                for (double k = 0; k < tarcze[l].T_Dx && !trafienie; k = k + 1.0 * tarcze[l].T_Dy) {
                    Vector2 pomprz = poz_linia(k, tarcze[l].T_x, tarcze[l].T_y, tarcze[l].T_k + 90.0, tarcze[l].T_x, tarcze[l].T_y);
                    if (sqrt((ax - tarcze[l].T_x - pomprz.x) * (ax - tarcze[l].T_x - pomprz.x) + (ay - tarcze[l].T_y - pomprz.y) * (ay - tarcze[l].T_y - pomprz.y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                    if (sqrt((ax - tarcze[l].T_x + pomprz.x) * (ax - tarcze[l].T_x + pomprz.x) + (ay - tarcze[l].T_y + pomprz.y) * (ay - tarcze[l].T_y + pomprz.y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                }
                if (trafienie) {//jesli trafil w tarcze
                    if (realne) tarcze[l].T_w = tarcze[l].T_w - 2.0;//efektywne przeciw tarczom
                    a = a + 1;//trafila
                }
            }
        }

        for (int l = 0; l < RL_rakiety; l++) {//trafienia w rakiety
            if (rakiety[l].RP_aktywna == 'a') {//Nie zniszczone
                if (sqrt((ax - rakiety[l].RP_x) * (ax - rakiety[l].RP_x) + (ay - rakiety[l].RP_y) * (ay - rakiety[l].RP_y)) <= rakiety[l].RP_r + ar + TOL) {
                    a = a + 1;
                    if (realne) {
                        rakiety[l].RP_w = rakiety[l].RP_w - sila;
                    }
                }
            }
        }

        for (int l = 0; l < RL_mysliwce; l++) {//przechodzi po Mysliwcach

            if ((*mysliwce_a[l] != 'z')) {//KADLUB
                if (sqrt((ax - (*mysliwce_x[l])) * (ax - (*mysliwce_x[l])) + (ay - (*mysliwce_y[l])) * (ay - (*mysliwce_y[l]))) <= (*mysliwce_r[l]) + ar + TOL) {
                    if (realne) {

                        if ((*mysliwce_p[l]) >= -TOL) {//jak pancerz nie przebity, to go uszkadza, chociaz w przypadku lasera moze on zadac czesciowe uszkodzenia, gdy zbroja przebita.
                            double redukcja = 0.0;
                            redukcja = (double)(PlyPancerzMin + rand() % (PlyPancerzMax - PlyPancerzMin + 1));
                            if ((sila - sila * (*mysliwce_p[l]) / 100.0) >= TOL) (*mysliwce_w[l]) = (*mysliwce_w[l]) - (sila - sila * (*mysliwce_p[l]) / 100.0);//pancerz pochlania ograniczona ilosc uszkodzen, gdy jest uszkodzony.
                            if ((sila - redukcja) >= TOL) (*mysliwce_p[l]) = (*mysliwce_p[l]) - (sila - redukcja);
                        }
                        else {
                            (*mysliwce_w[l]) = (*mysliwce_w[l]) - sila;//inaczej zadaje uszkodzenia
                        }

                    }
                    a = a + 1;//trafila
                }
            }

            for (int j = 0; j < 3; j++) {//trafienia na SPR mysliwca
                if ((*spr_a[3 * l + j]) != 'z') {//Nie zniszczone
                    if ((*spr_t[3 * l + j]) != 'p') {//NIE PLYTY
                        if (sqrt((ax - (*spr_x[3 * l + j])) * (ax - (*spr_x[3 * l + j])) + (ay - (*spr_y[3 * l + j])) * (ay - (*spr_y[3 * l + j]))) <= 15.0 + ar + TOL) {
                            if (realne) {
                                (*spr_w[3 * l + j]) = (*spr_w[3 * l + j]) - sila;
                            }
                            a = a + 1;//trafila
                        }
                    }
                    else {//PLYTY
                        if (sqrt((ax - (*spr_x[3 * l + j])) * (ax - (*spr_x[3 * l + j])) + (ay - (*spr_y[3 * l + j])) * (ay - (*spr_y[3 * l + j]))) <= PlyPancerzPro + ar + TOL) {
                            if (realne) {
                                if ((*spr_r[3 * l + j]) == 'p') {//DO ZROBIENIA JESLI BEDZIEMY ROBIC ZASLONE Z PLYTY DLA MYSLIWCOW
                                    double redukcja = 0.0;//ustanawia, a nastepnie ustawia redukcje z dostepnych widelek
                                    redukcja = (double)(PlyPancerzMin + rand() % (PlyPancerzMax - PlyPancerzMin + 1));
                                    if ((sila - sila * (*spr_w[3 * l + j]) / PlyPancerzHP) >= TOL) (*mysliwce_w[l]) = (*mysliwce_w[l]) - (sila - sila * (*spr_w[3 * l + j]) / PlyPancerzHP);//zbroja chrni przed uszkodzeniami, ale tylko w stopniu zaleznym od jej stanu. Im bardziej uszkodzona, tym wiecej uszkodzen przepusci.;
                                    if (sila - redukcja >= TOL) (*spr_w[3 * l + j]) = (*spr_w[3 * l + j]) - (sila - redukcja); //jesli redukcja nie jest zbyt silna, zadaje uszkodzenia
                                }
                            }
                            a = a + 1;//trafila
                        }
                    }
                }
            }

        }



        for (int l = 0; l < RL_ogniki; l++) {//przechodzi po Ognikach
            if ((*ogniki_a[l] != 'z')) {
                if (sqrt((ax - (*ogniki_x[l])) * (ax - (*ogniki_x[l])) + (ay - (*ogniki_y[l])) * (ay - (*ogniki_y[l]))) <= (*ogniki_r[l]) + ar + TOL) {
                    if (realne) {

                        if ((*ogniki_charakter[l]) == 'p' || (*ogniki_charakter[l]) == 'x') {
                            double redukcja = 0.0;
                            redukcja = (double)(PlyPancerzMin + rand() % (PlyPancerzMax - PlyPancerzMin + 1));
                            if ((sila - redukcja) >= TOL) (*ogniki_p[l]) = (*ogniki_p[l]) - (sila - redukcja);

                        }
                        else {
                            if ((*ogniki_kolor[l]) == 'r') (*ogniki_sp[l]) = 3;//jesli pocisk w zolty to jedynie oglusza 
                            else (*ogniki_w[l]) = (*ogniki_w[l]) - sila;//inaczej zadaje uszkodzenia
                        }

                    }
                    a = a + 1;//trafila
                }
            }
        }

        for (int l = 0; l < RL_strzelcy; l++) {//przechodzi po Strzelcach
            if ((*strzelcy_a[l] != 'z')) {
                if (sqrt((ax - (*strzelcy_x[l])) * (ax - (*strzelcy_x[l])) + (ay - (*strzelcy_y[l])) * (ay - (*strzelcy_y[l]))) <= (*strzelcy_r[l]) + ar + TOL) {
                    if (realne) {

                        double redukcja = 0.0;
                        redukcja = (double)((int)((*strzelcy_p[l]) / 3 + 2 * TOL) + rand() % ((int)((*strzelcy_p[l]) * 2 / 3 + 2 * TOL) + 1));
                        if ((sila - redukcja) >= TOL) (*strzelcy_w[l]) = (*strzelcy_w[l]) - (sila - redukcja);

                    }
                    a = a + 1;//trafila
                }
            }
        }

        return a;//zwraca trafienia
    }

    int RP_wrog_spr_trafienia(Rakieta rakiety[], int RL_rakiety, double sila, double ux, double uy, double* uw, double* spr_x[], double* spr_y[], double* spr_w[], char* spr_t[], char* spr_r[], char* spr_a[], Tarcza tarcze[], int RL_tarcze, double ax, double ay, double ar, bool realne) {//zlicza trafienia od UFO i jego sprzetu zadjac im uszkodzenia, ktorych pozycje sa odlegle o nie wiecej niz promien celu + promien ataku w punkcie.
        int a = 0;
        //realne - czy zadaje uszkodzenia? Uzywane do rozroznienia sprawdzania inteligentnego i rzeczywistego strzalu.
        for (int l = 0; l < RL_tarcze; l++) {//trafienia w tarcze
            if (tarcze[l].T_aktywna) {//jesli tarcza aktywna/istnieje i jeszcze nie trafiona
                bool trafienie = false;//Tutaj przejscie po kilku punktach wzdluz tarczy i badanie dla nich promienia od punktu
                if (sqrt((ax - tarcze[l].T_x) * (ax - tarcze[l].T_x) + (ay - tarcze[l].T_y) * (ay - tarcze[l].T_y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                for (double k = 0; k < tarcze[l].T_Dx && !trafienie; k = k + 1.0 * tarcze[l].T_Dy) {
                    Vector2 pomprz = poz_linia(k, tarcze[l].T_x, tarcze[l].T_y, tarcze[l].T_k + 90.0, tarcze[l].T_x, tarcze[l].T_y);
                    if (sqrt((ax - tarcze[l].T_x - pomprz.x) * (ax - tarcze[l].T_x - pomprz.x) + (ay - tarcze[l].T_y - pomprz.y) * (ay - tarcze[l].T_y - pomprz.y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                    if (sqrt((ax - tarcze[l].T_x + pomprz.x) * (ax - tarcze[l].T_x + pomprz.x) + (ay - tarcze[l].T_y + pomprz.y) * (ay - tarcze[l].T_y + pomprz.y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                }
                if (trafienie) {//jesli trafil w tarcze
                    tarcze[l].T_w = tarcze[l].T_w - 2.0;//efektywne przeciw tarczom
                    a = a + 1;//trafila
                }
            }
        }

        for (int l = 0; l < RL_rakiety; l++) {//trafienia w rakiety
            if (rakiety[l].RP_aktywna == 'a') {//Nie zniszczone
                if (sqrt((ax - rakiety[l].RP_x) * (ax - rakiety[l].RP_x) + (ay - rakiety[l].RP_y) * (ay - rakiety[l].RP_y)) <= rakiety[l].RP_r + ar + TOL) {
                    a = a + 1;
                    if (realne) {
                        rakiety[l].RP_w = rakiety[l].RP_w - sila;
                    }
                }
            }
        }


        for (int l = 0; l < 8; l++) {//trafienia na SPR
            if ((*spr_a[l]) != 'z') {//Nie zniszczone
                if ((*spr_t[l]) != 'p') {//NIE PLYTY
                    if (sqrt((ax - (*spr_x[l])) * (ax - (*spr_x[l])) + (ay - (*spr_y[l])) * (ay - (*spr_y[l]))) <= 15.0 + ar + TOL) {
                        if (realne) {
                            (*spr_w[l]) = (*spr_w[l]) - sila;
                        }
                        a = a + 1;//trafila
                    }
                }
                else {//PLYTY
                    if (sqrt((ax - (*spr_x[l])) * (ax - (*spr_x[l])) + (ay - (*spr_y[l])) * (ay - (*spr_y[l]))) <= PlyPancerzPro + ar + TOL) {
                        if (realne) {
                            if ((*spr_r[l]) == 'p') {
                                double redukcja = 0.0;//ustanawia, a nastepnie ustawia redukcje z dostepnych widelek
                                redukcja = (double)(PlyPancerzMin + rand() % (PlyPancerzMax - PlyPancerzMin + 1));
                                if ((sila - sila * (*spr_w[l]) / PlyPancerzHP) >= TOL) *uw = *uw - (sila - sila * (*spr_w[l]) / PlyPancerzHP);//zbroja chrni przed uszkodzeniami, ale tylko w stopniu zaleznym od jej stanu. Im bardziej uszkodzona, tym wiecej uszkodzen przepusci.;
                                if (sila - redukcja >= TOL) (*spr_w[l]) = (*spr_w[l]) - (sila - redukcja); //jesli redukcja nie jest zbyt silna, zadaje uszkodzenia
                            }
                            else {
                                (*spr_w[l]) = (*spr_w[l]) - sila;//uszkadza plyte
                                *uw = *uw - sila;//zadaje dodatkowe uszkodzenia UFO (wrazliwy punkt);
                            }
                        }
                        a = a + 1;//trafila
                    }
                }
            }
        }
        if (sqrt((ax - ux) * (ax - ux) + (ay - uy) * (ay - uy)) <= UFOPro + ar + TOL) {//UFO

            if (realne) {
                *uw = *uw - sila;//zadaje uszkodzenia UFO
            }
            a = a + 1;//trafila

        }
        return a;//zwraca trafienia
    }


    void RP_obroc(double ux, double uy) {//wyznaczanie kata do gracza
        //ux = ux + predkosc_tla; // pozwala czesciowo uwzglednic szybkosc tla przy celowaniu
        double alfa = 180 * acos((ux - RP_x) / (sqrt((ux - RP_x) * (ux - RP_x) + (uy - RP_y) * (uy - RP_y)))) / pi;
        if (ux >= RP_x) {
            if (uy >= RP_y) {//cztery ponizsze wzory bardzo praktyczne, bez ogranicznikow ustawiaja w strone celu w zakresie 360 stopni.
                RP_k = alfa - 90.0 + (180.0 + 270.0);
            }
            else {
                RP_k = -alfa + 90.0 + (270.0);
            }
        }
        else {
            if (uy >= RP_y) {
                RP_k = alfa - 90.0 + (180.0 + 270.0);
            }
            else {
                RP_k = -alfa + 90.0 + (270.0);
            }
        }
        /*if (uy <= WS_y) WS_k_doc = alfa;
        else WS_k_doc = -alfa;*/
        while (RP_k >= 180.0 - TOL) RP_k = RP_k - 360.0;//ograniczniki - przedzial od -180 do 180
        while (RP_k <= -180.0 + TOL) RP_k = RP_k + 360.0;
        //ux = ux - predkosc_tla;
    }



};//RAKIETY - KONIEC






class CiezkiPocisk {//Pociski do dzial
public:
    bool CP_wrog = false;//czy nalezy do przeciwnika?
    Rectangle CP_DeRec = { (float)0.0,(float)0.0,(float)3.0,(float)4.0 };//prostokat na rysunek
    Vector2 CP_srodek = { (float)1.5, (float)2.0 };//punkt zaczepu powyzszego prostokata
    double CP_x;//X
    double CP_y;//Y
    double CP_px;//X pierwotny (orientacja kierunku do wyznaczenia wektorow)
    double CP_py;//Y pierwotny
    double CP_r = 1.5;//promien
    double CP_k;//kat
    double CP_war_predkosc;//szybkosc - wartosc
    Vector2 CP_predkosc;//predkosc na wspolrzedne
    double CP_droga;//parametr do efektow zwiazanych z zasiegiem
    bool CP_aktywny = false;//czy istnieje
    double sila;//losowa moc razenia

    void CP_generuj(double X, double Y, double ux, double uy, double kat, bool wroga) {//ustawia wszystkie parametry po wygenerowaniu;
        CP_wrog = wroga;//wlasciciel
        CP_DeRec = { (float)0.0,(float)0.0,(float)3.0,(float)4.0 };//prostokat na rysunek
        CP_srodek = { (float)1.5, (float)2.0 };//punkt zaczepu powyzszego prostokata
        CP_x = X;//pozycjonuje przy sprzecie
        CP_y = Y;//-||-
        CP_px = ux;//ustawia punkt odniesienia
        CP_py = uy;
        CP_k = kat + 270.0;//ustawia kierunek; roznice pewnie wynikaja z orientacji, nie grzebalbym juz w starym kodzie tylko manipulowal roznicami, skoro wszystko dziala
        CP_r = 1.5;
        CP_war_predkosc = 1.5;//szybkosc (ostatecznie zwielokrotniona)
        CP_droga = 0.0;//zeruje startowe odliczanie
        CP_predkosc = { (float)0.0,(float)0.0 };//zeruje startowy wektor szybkosci
        CP_aktywny = true;

    }

    void CP_aktualizuj(double ux, double uy, double* uw, Rakieta rakiety[], int RL_rakiety, Tarcza tarcze[], int RL_tarcze, double* spr_x[], double* spr_y[], double* spr_w[], char* spr_t[], char* spr_r[], char* spr_a[], char* mysliwce_a[], double* mysliwce_x[], double* mysliwce_y[], double* mysliwce_r[], double* mysliwce_w[], double* mysliwce_p[], int RL_mysliwce, char* ogniki_a[], char* ogniki_charakter[], char* ogniki_kolor[], int* ogniki_sp[], double* ogniki_x[], double* ogniki_y[], double* ogniki_r[], double* ogniki_w[], double* ogniki_p[], int RL_ogniki, char* strzelcy_a[], double* strzelcy_x[], double* strzelcy_y[], double* strzelcy_r[], double* strzelcy_w[], double* strzelcy_p[], int RL_strzelcy) {//aktualizuje stan tarczy

        if (CP_aktywny) {
            CP_war_predkosc = 1.5;//szybkosc
            CP_predkosc = poz_linia(CP_war_predkosc, CP_px, CP_py, CP_k, CP_x, CP_y);//predkosc
            for (int i = 0; i < 10; i++) {
                CP_x = CP_x + CP_predkosc.x;//zmiana pozycji
                CP_y = CP_y + CP_predkosc.y;//zmiana pozycji
                CP_droga = CP_droga + CP_war_predkosc;//zmiana przebytej drogi
                sila = (double)(25 + abs(rand() % 51));// 25 - 75: sila razenia
                if (!CP_wrog) {//gracza
                    if (CP_spr_trafienia(rakiety, RL_rakiety, tarcze, RL_tarcze, spr_x, spr_y, spr_w, spr_t, spr_r, spr_a, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, RL_mysliwce, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, RL_ogniki, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, RL_strzelcy, CP_x, CP_y, CP_r, true)) {
                        i = 100;
                        CP_aktywny = false;
                    }
                }
                else {//wroga
                    if (CP_wrog_spr_trafienia(rakiety, RL_rakiety, sila, ux, uy, uw, spr_x, spr_y, spr_w, spr_t, spr_r, spr_a, tarcze, RL_tarcze, CP_x, CP_y, CP_r, true)) {
                        i = 100;
                        CP_aktywny = false;
                    }
                }
                //jak trafia w cokolwiek, zostaje usuniety
            }
            CP_DeRec = { (float)CP_x,(float)CP_y,(float)(3.0),(float)(4.0) };//rozszerzanie
            if (CP_droga >= 1000.0) CP_aktywny = false;
        }
    }

    bool CP_spr_trafienia(Rakieta rakiety[], int RL_rakiety, Tarcza tarcze[], int RL_tarcze, double* spr_x[], double* spr_y[], double* spr_w[], char* spr_t[], char* spr_r[], char* spr_a[], char* mysliwce_a[], double* mysliwce_x[], double* mysliwce_y[], double* mysliwce_r[], double* mysliwce_w[], double* mysliwce_p[], int RL_mysliwce, char* ogniki_a[], char* ogniki_charakter[], char* ogniki_kolor[], int* ogniki_sp[], double* ogniki_x[], double* ogniki_y[], double* ogniki_r[], double* ogniki_w[], double* ogniki_p[], int RL_ogniki, char* strzelcy_a[], double* strzelcy_x[], double* strzelcy_y[], double* strzelcy_r[], double* strzelcy_w[], double* strzelcy_p[], int RL_strzelcy, double ax, double ay, double ar, bool realne) {//zlicza wrogow z wybranego zbioru, ktorych pozycje sa odlegle o nie wiecej niz promien przeciwnika + promien ataku w punkcie.
        //realne - czy zadaje uszkodzenia? Uzywane do rozroznienia sprawdzania inteligentnego i rzeczywistego strzalu.
        for (int l = 0; l < RL_tarcze; l++) {//trafienia w tarcze
            if (tarcze[l].T_aktywna) {//jesli tarcza aktywna/istnieje i jeszcze nie trafiona
                bool trafienie = false;//Tutaj przejscie po kilku punktach wzdluz tarczy i badanie dla nich promienia od punktu
                if (sqrt((ax - tarcze[l].T_x) * (ax - tarcze[l].T_x) + (ay - tarcze[l].T_y) * (ay - tarcze[l].T_y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                for (double k = 0; k < tarcze[l].T_Dx && !trafienie; k = k + 1.0 * tarcze[l].T_Dy) {
                    Vector2 pomprz = poz_linia(k, tarcze[l].T_x, tarcze[l].T_y, tarcze[l].T_k + 90.0, tarcze[l].T_x, tarcze[l].T_y);
                    if (sqrt((ax - tarcze[l].T_x - pomprz.x) * (ax - tarcze[l].T_x - pomprz.x) + (ay - tarcze[l].T_y - pomprz.y) * (ay - tarcze[l].T_y - pomprz.y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                    if (sqrt((ax - tarcze[l].T_x + pomprz.x) * (ax - tarcze[l].T_x + pomprz.x) + (ay - tarcze[l].T_y + pomprz.y) * (ay - tarcze[l].T_y + pomprz.y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                }
                if (trafienie) {//jesli trafil w tarcze
                    if (realne) tarcze[l].T_w = tarcze[l].T_w - 1.0;//nieefektywne przeciw tarczom
                    return 1;//trafil, wiec wraca
                }
            }
        }

        for (int l = 0; l < RL_rakiety; l++) {//trafienia w rakiety
            if (rakiety[l].RP_aktywna == 'a') {//Nie zniszczone
                if (sqrt((ax - rakiety[l].RP_x) * (ax - rakiety[l].RP_x) + (ay - rakiety[l].RP_y) * (ay - rakiety[l].RP_y)) <= rakiety[l].RP_r + ar + TOL) {
                    if (realne) {
                        rakiety[l].RP_w = rakiety[l].RP_w - sila;
                    }
                    return 1;
                }
            }
        }



        for (int l = 0; l < RL_mysliwce; l++) {//przechodzi po Mysliwcach

            if ((*mysliwce_a[l] != 'z')) {//KADLUB
                if (sqrt((ax - (*mysliwce_x[l])) * (ax - (*mysliwce_x[l])) + (ay - (*mysliwce_y[l])) * (ay - (*mysliwce_y[l]))) <= (*mysliwce_r[l]) + ar + TOL) {
                    if (realne) {

                        if ((*mysliwce_p[l]) >= -TOL) {//jak pancerz nie przebity, to go uszkadza, chociaz w przypadku lasera moze on zadac czesciowe uszkodzenia, gdy zbroja przebita.
                            double redukcja = 0.0;
                            redukcja = (double)(PlyPancerzMin + rand() % (PlyPancerzMax - PlyPancerzMin + 1));
                            if ((sila - sila * (*mysliwce_p[l]) / 100.0) >= TOL) (*mysliwce_w[l]) = (*mysliwce_w[l]) - (sila - sila * (*mysliwce_p[l]) / 100.0);//pancerz pochlania ograniczona ilosc uszkodzen, gdy jest uszkodzony.
                            if ((sila - redukcja) >= TOL) (*mysliwce_p[l]) = (*mysliwce_p[l]) - (sila - redukcja);
                        }
                        else {
                            (*mysliwce_w[l]) = (*mysliwce_w[l]) - sila;//inaczej zadaje uszkodzenia
                        }

                    }
                    return 1;
                }
            }

            for (int j = 0; j < 3; j++) {//trafienia na SPR mysliwca
                if ((*spr_a[3 * l + j]) != 'z') {//Nie zniszczone
                    if ((*spr_t[3 * l + j]) != 'p') {//NIE PLYTY
                        if (sqrt((ax - (*spr_x[3 * l + j])) * (ax - (*spr_x[3 * l + j])) + (ay - (*spr_y[3 * l + j])) * (ay - (*spr_y[3 * l + j]))) <= 15.0 + ar + TOL) {
                            if (realne) {
                                (*spr_w[3 * l + j]) = (*spr_w[3 * l + j]) - sila;
                            }
                            return 1;
                        }
                    }
                    else {//PLYTY
                        if (sqrt((ax - (*spr_x[3 * l + j])) * (ax - (*spr_x[3 * l + j])) + (ay - (*spr_y[3 * l + j])) * (ay - (*spr_y[3 * l + j]))) <= PlyPancerzPro + ar + TOL) {
                            if (realne) {
                                if ((*spr_r[3 * l + j]) == 'p') {//DO ZROBIENIA JESLI BEDZIEMY ROBIC ZASLONE Z PLYTY DLA MYSLIWCOW
                                    double redukcja = 0.0;//ustanawia, a nastepnie ustawia redukcje z dostepnych widelek
                                    redukcja = (double)(PlyPancerzMin + rand() % (PlyPancerzMax - PlyPancerzMin + 1));
                                    if ((sila - sila * (*spr_w[3 * l + j]) / PlyPancerzHP) >= TOL) (*mysliwce_w[l]) = (*mysliwce_w[l]) - (sila - sila * (*spr_w[3 * l + j]) / PlyPancerzHP);//zbroja chrni przed uszkodzeniami, ale tylko w stopniu zaleznym od jej stanu. Im bardziej uszkodzona, tym wiecej uszkodzen przepusci.;
                                    if (sila - redukcja >= TOL) (*spr_w[3 * l + j]) = (*spr_w[3 * l + j]) - (sila - redukcja); //jesli redukcja nie jest zbyt silna, zadaje uszkodzenia
                                }
                            }
                            return 1;
                        }
                    }
                }
            }

        }



        for (int l = 0; l < RL_ogniki; l++) {//przechodzi po Ognikach
            if ((*ogniki_a[l] != 'z')) {
                if (sqrt((ax - (*ogniki_x[l])) * (ax - (*ogniki_x[l])) + (ay - (*ogniki_y[l])) * (ay - (*ogniki_y[l]))) <= (*ogniki_r[l]) + ar + TOL) {
                    if (realne) {

                        if ((*ogniki_charakter[l]) == 'p' || (*ogniki_charakter[l]) == 'x') {
                            double redukcja = 0.0;
                            redukcja = (double)(PlyPancerzMin + rand() % (PlyPancerzMax - PlyPancerzMin + 1));
                            if ((sila - redukcja) >= TOL) (*ogniki_p[l]) = (*ogniki_p[l]) - (sila - redukcja);

                        }
                        else {
                            if ((*ogniki_kolor[l]) == 'y') (*ogniki_sp[l]) = 2 + rand() % 9;//jesli pocisk w zolty to jedynie oglusza 
                            else (*ogniki_w[l]) = (*ogniki_w[l]) - sila;//inaczej zadaje uszkodzenia
                        }

                    }
                    return 1;
                }
            }
        }

        for (int l = 0; l < RL_strzelcy; l++) {//przechodzi po Strzelcach
            if ((*strzelcy_a[l] != 'z')) {
                if (sqrt((ax - (*strzelcy_x[l])) * (ax - (*strzelcy_x[l])) + (ay - (*strzelcy_y[l])) * (ay - (*strzelcy_y[l]))) <= (*strzelcy_r[l]) + ar + TOL) {
                    if (realne) {

                        double redukcja = 0.0;
                        redukcja = (double)((int)((*strzelcy_p[l]) / 3 + 2 * TOL) + rand() % ((int)((*strzelcy_p[l]) * 2 / 3 + 2 * TOL) + 1));
                        if ((sila - redukcja) >= TOL) (*strzelcy_w[l]) = (*strzelcy_w[l]) - (sila - redukcja);

                    }
                    return 1;
                }
            }
        }

        return 0;//zwraca falsz
    }

    bool CP_wrog_spr_trafienia(Rakieta rakiety[], int RL_rakiety, double sila, double ux, double uy, double* uw, double* spr_x[], double* spr_y[], double* spr_w[], char* spr_t[], char* spr_r[], char* spr_a[], Tarcza tarcze[], int RL_tarcze, double ax, double ay, double ar, bool realne) {//zlicza trafienia od UFO i jego sprzetu zadjac im uszkodzenia, ktorych pozycje sa odlegle o nie wiecej niz promien celu + promien ataku w punkcie.
        //realne - czy zadaje uszkodzenia? Uzywane do rozroznienia sprawdzania inteligentnego i rzeczywistego strzalu.
        for (int l = 0; l < RL_tarcze; l++) {//trafienia w tarcze
            if (tarcze[l].T_aktywna) {//jesli tarcza aktywna/istnieje i jeszcze nie trafiona
                bool trafienie = false;//Tutaj przejscie po kilku punktach wzdluz tarczy i badanie dla nich promienia od punktu
                if (sqrt((ax - tarcze[l].T_x) * (ax - tarcze[l].T_x) + (ay - tarcze[l].T_y) * (ay - tarcze[l].T_y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                for (double k = 0; k < tarcze[l].T_Dx && !trafienie; k = k + 1.0 * tarcze[l].T_Dy) {
                    Vector2 pomprz = poz_linia(k, tarcze[l].T_x, tarcze[l].T_y, tarcze[l].T_k + 90.0, tarcze[l].T_x, tarcze[l].T_y);
                    if (sqrt((ax - tarcze[l].T_x - pomprz.x) * (ax - tarcze[l].T_x - pomprz.x) + (ay - tarcze[l].T_y - pomprz.y) * (ay - tarcze[l].T_y - pomprz.y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                    if (sqrt((ax - tarcze[l].T_x + pomprz.x) * (ax - tarcze[l].T_x + pomprz.x) + (ay - tarcze[l].T_y + pomprz.y) * (ay - tarcze[l].T_y + pomprz.y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                }
                if (trafienie) {//jesli trafil w tarcze
                    tarcze[l].T_w = tarcze[l].T_w - 1.0;//nieefektywne przeciw tarczom
                    return 1;//kod trafienia
                }
            }
        }

        for (int l = 0; l < RL_rakiety; l++) {//trafienia w rakiety
            if (rakiety[l].RP_aktywna == 'a') {//Nie zniszczone
                if (sqrt((ax - rakiety[l].RP_x) * (ax - rakiety[l].RP_x) + (ay - rakiety[l].RP_y) * (ay - rakiety[l].RP_y)) <= rakiety[l].RP_r + ar + TOL) {
                    if (realne) {
                        rakiety[l].RP_w = rakiety[l].RP_w - sila;
                    }
                    return 1;
                }
            }
        }

        for (int l = 0; l < 8; l++) {//trafienia na SPR
            if ((*spr_a[l]) != 'z') {//Nie zniszczone
                if ((*spr_t[l]) != 'p') {//NIE PLYTY
                    if (sqrt((ax - (*spr_x[l])) * (ax - (*spr_x[l])) + (ay - (*spr_y[l])) * (ay - (*spr_y[l]))) <= 15.0 + ar + TOL) {
                        if (realne) {
                            (*spr_w[l]) = (*spr_w[l]) - sila;
                        }
                        return 1;
                    }
                }
                else {//PLYTY
                    if (sqrt((ax - (*spr_x[l])) * (ax - (*spr_x[l])) + (ay - (*spr_y[l])) * (ay - (*spr_y[l]))) <= PlyPancerzPro + ar + TOL) {
                        if (realne) {
                            if ((*spr_r[l]) == 'p') {
                                double redukcja = 0.0;//ustanawia, a nastepnie ustawia redukcje z dostepnych widelek
                                redukcja = (double)(PlyPancerzMin + rand() % (PlyPancerzMax - PlyPancerzMin + 1));
                                if ((sila - sila * (*spr_w[l]) / PlyPancerzHP) >= TOL) *uw = *uw - (sila - sila * (*spr_w[l]) / PlyPancerzHP);//zbroja chrni przed uszkodzeniami, ale tylko w stopniu zaleznym od jej stanu. Im bardziej uszkodzona, tym wiecej uszkodzen przepusci.;
                                if (sila - redukcja >= TOL) (*spr_w[l]) = (*spr_w[l]) - (sila - redukcja); //jesli redukcja nie jest zbyt silna, zadaje uszkodzenia
                            }
                            else {
                                (*spr_w[l]) = (*spr_w[l]) - sila;//uszkadza plyte
                                *uw = *uw - sila;//zadaje dodatkowe uszkodzenia UFO (wrazliwy punkt);
                            }
                        }
                        return 1;
                    }
                }
            }
        }
        if (sqrt((ax - ux) * (ax - ux) + (ay - uy) * (ay - uy)) <= UFOPro + ar + TOL) {//UFO

            if (realne) {
                *uw = *uw - sila;//zadaje uszkodzenia UFO
            }
            return 1;

        }
        return 0;//zwraca brak trafien
    }


};//CIEZKIE POCISKI - KONIEC

class LekkiPocisk {//Pociski do karabinow
public:
    bool LP_wrog = false;//czy nalezy do przeciwnika?
    Rectangle LP_DeRec = { (float)0.0,(float)0.0,(float)3.0,(float)4.0 };//prostokat na rysunek
    Vector2 LP_srodek = { (float)0.5, (float)1.5 };//punkt zaczepu powyzszego prostokata
    double LP_x;//X
    double LP_y;//Y
    double LP_px;//X pierwotny (orientacja kierunku do wyznaczenia wektorow)
    double LP_py;//Y pierwotny
    double LP_r = 1.5;//promien
    double LP_k;//kat
    double LP_war_predkosc;//szybkosc - wartosc
    Vector2 LP_predkosc;//predkosc na wspolrzedne
    double LP_droga;//parametr do efektow zwiazanych z zasiegiem
    bool LP_aktywny = false;//czy istnieje
    double sila;//losowa moc razenia

    void LP_generuj(double X, double Y, double ux, double uy, double kat, bool wroga) {//ustawia wszystkie parametry po wygenerowaniu;
        LP_wrog = wroga;//wlasciciel
        LP_DeRec = { (float)0.0,(float)0.0,(float)1.0,(float)3.0 };//prostokat na rysunek
        LP_srodek = { (float)0.5, (float)1.5 };//punkt zaczepu powyzszego prostokata
        LP_x = X;//pozycjonuje przy sprzecie
        LP_y = Y;//-||-
        LP_px = ux;//ustawia punkt odniesienia
        LP_py = uy;
        LP_k = kat + 270.0;//ustawia kierunek; roznice pewnie wynikaja z orientacji, nie grzebalbym juz w starym kodzie tylko manipulowal roznicami, skoro wszystko dziala
        LP_r = 0.75;
        LP_war_predkosc = 1.2;//szybkosc (ostatecznie zwielokrotniona)
        LP_droga = 0.0;//zeruje startowe odliczanie
        LP_predkosc = { (float)0.0,(float)0.0 };//zeruje startowy wektor szybkosci
        LP_aktywny = true;

    }

    void LP_aktualizuj(double ux, double uy, double* uw, Rakieta rakiety[], int RL_rakiety, Tarcza tarcze[], int RL_tarcze, double* spr_x[], double* spr_y[], double* spr_w[], char* spr_t[], char* spr_r[], char* spr_a[], char* mysliwce_a[], double* mysliwce_x[], double* mysliwce_y[], double* mysliwce_r[], double* mysliwce_w[], double* mysliwce_p[], int RL_mysliwce, char* ogniki_a[], char* ogniki_charakter[], char* ogniki_kolor[], int* ogniki_sp[], double* ogniki_x[], double* ogniki_y[], double* ogniki_r[], double* ogniki_w[], double* ogniki_p[], int RL_ogniki, char* strzelcy_a[], double* strzelcy_x[], double* strzelcy_y[], double* strzelcy_r[], double* strzelcy_w[], double* strzelcy_p[], int RL_strzelcy) {//aktualizuje stan tarczy

        if (LP_aktywny) {
            LP_war_predkosc = 1.2;//szybkosc
            LP_predkosc = poz_linia(LP_war_predkosc, LP_px, LP_py, LP_k, LP_x, LP_y);//predkosc
            for (int i = 0; i < 10; i++) {
                LP_x = LP_x + LP_predkosc.x;//zmiana pozycji
                LP_y = LP_y + LP_predkosc.y;//zmiana pozycji
                LP_droga = LP_droga + LP_war_predkosc;//zmiana przebytej drogi
                sila = (double)(3 + abs(rand() % 8));// 3 - 10: sila razenia
                if (!LP_wrog) {//gracza
                    if (LP_spr_trafienia(rakiety, RL_rakiety, tarcze, RL_tarcze, spr_x, spr_y, spr_w, spr_t, spr_r, spr_a, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, RL_mysliwce, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, RL_ogniki, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, RL_strzelcy, LP_x, LP_y, LP_r, true)) {
                        i = 100;
                        LP_aktywny = false;
                    }
                }
                else {//wroga
                    if (LP_wrog_spr_trafienia(rakiety, RL_rakiety, sila, ux, uy, uw, spr_x, spr_y, spr_w, spr_t, spr_r, spr_a, tarcze, RL_tarcze, LP_x, LP_y, LP_r, true)) {
                        i = 100;
                        LP_aktywny = false;
                    }
                }
                //jak trafia w cokolwiek, zostaje usuniety
            }
            LP_DeRec = { (float)LP_x,(float)LP_y,(float)(1.0),(float)(3.0) };//rozszerzanie
            if (LP_droga >= 600.0) LP_aktywny = false;
        }
    }

    bool LP_spr_trafienia(Rakieta rakiety[], int RL_rakiety, Tarcza tarcze[], int RL_tarcze, double* spr_x[], double* spr_y[], double* spr_w[], char* spr_t[], char* spr_r[], char* spr_a[], char* mysliwce_a[], double* mysliwce_x[], double* mysliwce_y[], double* mysliwce_r[], double* mysliwce_w[], double* mysliwce_p[], int RL_mysliwce, char* ogniki_a[], char* ogniki_charakter[], char* ogniki_kolor[], int* ogniki_sp[], double* ogniki_x[], double* ogniki_y[], double* ogniki_r[], double* ogniki_w[], double* ogniki_p[], int RL_ogniki, char* strzelcy_a[], double* strzelcy_x[], double* strzelcy_y[], double* strzelcy_r[], double* strzelcy_w[], double* strzelcy_p[], int RL_strzelcy, double ax, double ay, double ar, bool realne) {//zlicza wrogow z wybranego zbioru, ktorych pozycje sa odlegle o nie wiecej niz promien przeciwnika + promien ataku w punkcie.
        //realne - czy zadaje uszkodzenia? Uzywane do rozroznienia sprawdzania inteligentnego i rzeczywistego strzalu.
        for (int l = 0; l < RL_tarcze; l++) {//trafienia w tarcze
            if (tarcze[l].T_aktywna) {//jesli tarcza aktywna/istnieje i jeszcze nie trafiona
                bool trafienie = false;//Tutaj przejscie po kilku punktach wzdluz tarczy i badanie dla nich promienia od punktu
                if (sqrt((ax - tarcze[l].T_x) * (ax - tarcze[l].T_x) + (ay - tarcze[l].T_y) * (ay - tarcze[l].T_y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                for (double k = 0; k < tarcze[l].T_Dx && !trafienie; k = k + 1.0 * tarcze[l].T_Dy) {
                    Vector2 pomprz = poz_linia(k, tarcze[l].T_x, tarcze[l].T_y, tarcze[l].T_k + 90.0, tarcze[l].T_x, tarcze[l].T_y);
                    if (sqrt((ax - tarcze[l].T_x - pomprz.x) * (ax - tarcze[l].T_x - pomprz.x) + (ay - tarcze[l].T_y - pomprz.y) * (ay - tarcze[l].T_y - pomprz.y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                    if (sqrt((ax - tarcze[l].T_x + pomprz.x) * (ax - tarcze[l].T_x + pomprz.x) + (ay - tarcze[l].T_y + pomprz.y) * (ay - tarcze[l].T_y + pomprz.y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                }
                if (trafienie) {//jesli trafil w tarcze
                    if (realne) tarcze[l].T_w = tarcze[l].T_w - 2.0;//efektywne przeciw tarczom
                    return 1;//trafil, wiec wraca
                }
            }
        }

        for (int l = 0; l < RL_rakiety; l++) {//trafienia w rakiety
            if (rakiety[l].RP_aktywna == 'a') {//Nie zniszczone
                if (sqrt((ax - rakiety[l].RP_x) * (ax - rakiety[l].RP_x) + (ay - rakiety[l].RP_y) * (ay - rakiety[l].RP_y)) <= rakiety[l].RP_r + ar + TOL) {
                    if (realne) {
                        rakiety[l].RP_w = rakiety[l].RP_w - 2 * sila;//premia
                    }
                    return 1;
                }
            }
        }



        for (int l = 0; l < RL_mysliwce; l++) {//przechodzi po Mysliwcach

            if ((*mysliwce_a[l] != 'z')) {//KADLUB
                if (sqrt((ax - (*mysliwce_x[l])) * (ax - (*mysliwce_x[l])) + (ay - (*mysliwce_y[l])) * (ay - (*mysliwce_y[l]))) <= (*mysliwce_r[l]) + ar + TOL) {
                    if (realne) {

                        if ((*mysliwce_p[l]) >= -TOL) {//jak pancerz nie przebity, to go uszkadza, chociaz w przypadku lasera moze on zadac czesciowe uszkodzenia, gdy zbroja przebita.
                            double redukcja = 0.0;
                            redukcja = (double)(PlyPancerzMin + rand() % (PlyPancerzMax - PlyPancerzMin + 1));
                            if ((sila - sila * (*mysliwce_p[l]) / 100.0) >= TOL) (*mysliwce_w[l]) = (*mysliwce_w[l]) - (sila - sila * (*mysliwce_p[l]) / 100.0);//pancerz pochlania ograniczona ilosc uszkodzen, gdy jest uszkodzony.
                            if ((sila - redukcja) >= TOL) (*mysliwce_p[l]) = (*mysliwce_p[l]) - (sila - redukcja);
                        }
                        else {
                            (*mysliwce_w[l]) = (*mysliwce_w[l]) - sila;//inaczej zadaje uszkodzenia
                        }

                    }
                    return 1;
                }
            }

            for (int j = 0; j < 3; j++) {//trafienia na SPR mysliwca
                if ((*spr_a[3 * l + j]) != 'z') {//Nie zniszczone
                    if ((*spr_t[3 * l + j]) != 'p') {//NIE PLYTY
                        if (sqrt((ax - (*spr_x[3 * l + j])) * (ax - (*spr_x[3 * l + j])) + (ay - (*spr_y[3 * l + j])) * (ay - (*spr_y[3 * l + j]))) <= 15.0 + ar + TOL) {
                            if (realne) {
                                (*spr_w[3 * l + j]) = (*spr_w[3 * l + j]) - sila;
                            }
                            return 1;
                        }
                    }
                    else {//PLYTY
                        if (sqrt((ax - (*spr_x[3 * l + j])) * (ax - (*spr_x[3 * l + j])) + (ay - (*spr_y[3 * l + j])) * (ay - (*spr_y[3 * l + j]))) <= PlyPancerzPro + ar + TOL) {
                            if (realne) {
                                if ((*spr_r[3 * l + j]) == 'p') {//DO ZROBIENIA JESLI BEDZIEMY ROBIC ZASLONE Z PLYTY DLA MYSLIWCOW
                                    double redukcja = 0.0;//ustanawia, a nastepnie ustawia redukcje z dostepnych widelek
                                    redukcja = (double)(PlyPancerzMin + rand() % (PlyPancerzMax - PlyPancerzMin + 1));
                                    if ((sila - sila * (*spr_w[3 * l + j]) / PlyPancerzHP) >= TOL) (*mysliwce_w[l]) = (*mysliwce_w[l]) - (sila - sila * (*spr_w[3 * l + j]) / PlyPancerzHP);//zbroja chrni przed uszkodzeniami, ale tylko w stopniu zaleznym od jej stanu. Im bardziej uszkodzona, tym wiecej uszkodzen przepusci.;
                                    if (sila - redukcja >= TOL) (*spr_w[3 * l + j]) = (*spr_w[3 * l + j]) - (sila - redukcja); //jesli redukcja nie jest zbyt silna, zadaje uszkodzenia
                                }
                            }
                            return 1;
                        }
                    }
                }
            }

        }



        for (int l = 0; l < RL_ogniki; l++) {//przechodzi po Ognikach
            if ((*ogniki_a[l] != 'z')) {
                if (sqrt((ax - (*ogniki_x[l])) * (ax - (*ogniki_x[l])) + (ay - (*ogniki_y[l])) * (ay - (*ogniki_y[l]))) <= (*ogniki_r[l]) + ar + TOL) {
                    if (realne) {

                        if ((*ogniki_charakter[l]) == 'p' || (*ogniki_charakter[l]) == 'x') {
                            double redukcja = 0.0;
                            redukcja = (double)(PlyPancerzMin + rand() % (PlyPancerzMax - PlyPancerzMin + 1));
                            if ((sila - redukcja) >= TOL) (*ogniki_p[l]) = (*ogniki_p[l]) - (sila - redukcja);

                        }
                        else {
                            if ((*ogniki_kolor[l]) == 'y') (*ogniki_sp[l]) = 2 + rand() % 9;//jesli pocisk w zolty to jedynie oglusza 
                            else (*ogniki_w[l]) = (*ogniki_w[l]) - 2 * sila;//inaczej zadaje uszkodzenia, premia przeciw nie opancerzonym
                        }

                    }
                    return 1;
                }
            }
        }

        for (int l = 0; l < RL_strzelcy; l++) {//przechodzi po Strzelcach
            if ((*strzelcy_a[l] != 'z')) {
                if (sqrt((ax - (*strzelcy_x[l])) * (ax - (*strzelcy_x[l])) + (ay - (*strzelcy_y[l])) * (ay - (*strzelcy_y[l]))) <= (*strzelcy_r[l]) + ar + TOL) {
                    if (realne) {

                        double redukcja = 0.0;
                        redukcja = (double)((int)((*strzelcy_p[l]) / 3 + 2 * TOL) + rand() % ((int)((*strzelcy_p[l]) * 2 / 3 + 2 * TOL) + 1));
                        if ((sila - redukcja) >= TOL) (*strzelcy_w[l]) = (*strzelcy_w[l]) - 1.5 * (sila - redukcja);//premia przeciw strzelcom

                    }
                    return 1;
                }
            }
        }

        return 0;//zwraca falsz
    }

    bool LP_wrog_spr_trafienia(Rakieta rakiety[], int RL_rakiety, double sila, double ux, double uy, double* uw, double* spr_x[], double* spr_y[], double* spr_w[], char* spr_t[], char* spr_r[], char* spr_a[], Tarcza tarcze[], int RL_tarcze, double ax, double ay, double ar, bool realne) {//zlicza trafienia od UFO i jego sprzetu zadjac im uszkodzenia, ktorych pozycje sa odlegle o nie wiecej niz promien celu + promien ataku w punkcie.
        //realne - czy zadaje uszkodzenia? Uzywane do rozroznienia sprawdzania inteligentnego i rzeczywistego strzalu.
        for (int l = 0; l < RL_tarcze; l++) {//trafienia w tarcze
            if (tarcze[l].T_aktywna) {//jesli tarcza aktywna/istnieje i jeszcze nie trafiona
                bool trafienie = false;//Tutaj przejscie po kilku punktach wzdluz tarczy i badanie dla nich promienia od punktu
                if (sqrt((ax - tarcze[l].T_x) * (ax - tarcze[l].T_x) + (ay - tarcze[l].T_y) * (ay - tarcze[l].T_y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                for (double k = 0; k < tarcze[l].T_Dx && !trafienie; k = k + 1.0 * tarcze[l].T_Dy) {
                    Vector2 pomprz = poz_linia(k, tarcze[l].T_x, tarcze[l].T_y, tarcze[l].T_k + 90.0, tarcze[l].T_x, tarcze[l].T_y);
                    if (sqrt((ax - tarcze[l].T_x - pomprz.x) * (ax - tarcze[l].T_x - pomprz.x) + (ay - tarcze[l].T_y - pomprz.y) * (ay - tarcze[l].T_y - pomprz.y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                    if (sqrt((ax - tarcze[l].T_x + pomprz.x) * (ax - tarcze[l].T_x + pomprz.x) + (ay - tarcze[l].T_y + pomprz.y) * (ay - tarcze[l].T_y + pomprz.y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                }
                if (trafienie) {//jesli trafil w tarcze
                    tarcze[l].T_w = tarcze[l].T_w - 2.0;//efektywne przeciw tarczom
                    return 1;//kod trafienia
                }
            }
        }

        for (int l = 0; l < RL_rakiety; l++) {//trafienia w rakiety
            if (rakiety[l].RP_aktywna == 'a') {//Nie zniszczone
                if (sqrt((ax - rakiety[l].RP_x) * (ax - rakiety[l].RP_x) + (ay - rakiety[l].RP_y) * (ay - rakiety[l].RP_y)) <= rakiety[l].RP_r + ar + TOL) {
                    if (realne) {
                        rakiety[l].RP_w = rakiety[l].RP_w - 2 * sila;//premia
                    }
                    return 1;
                }
            }
        }

        for (int l = 0; l < 8; l++) {//trafienia na SPR
            if ((*spr_a[l]) != 'z') {//Nie zniszczone
                if ((*spr_t[l]) != 'p') {//NIE PLYTY
                    if (sqrt((ax - (*spr_x[l])) * (ax - (*spr_x[l])) + (ay - (*spr_y[l])) * (ay - (*spr_y[l]))) <= 15.0 + ar + TOL) {
                        if (realne) {
                            (*spr_w[l]) = (*spr_w[l]) - sila;
                        }
                        return 1;
                    }
                }
                else {//PLYTY
                    if (sqrt((ax - (*spr_x[l])) * (ax - (*spr_x[l])) + (ay - (*spr_y[l])) * (ay - (*spr_y[l]))) <= PlyPancerzPro + ar + TOL) {
                        if (realne) {
                            if ((*spr_r[l]) == 'p') {
                                double redukcja = 0.0;//ustanawia, a nastepnie ustawia redukcje z dostepnych widelek
                                redukcja = (double)(PlyPancerzMin + rand() % (PlyPancerzMax - PlyPancerzMin + 1));
                                if ((sila - sila * (*spr_w[l]) / PlyPancerzHP) >= TOL) *uw = *uw - (sila - sila * (*spr_w[l]) / PlyPancerzHP);//zbroja chrni przed uszkodzeniami, ale tylko w stopniu zaleznym od jej stanu. Im bardziej uszkodzona, tym wiecej uszkodzen przepusci.;
                                if (sila - redukcja >= TOL) (*spr_w[l]) = (*spr_w[l]) - (sila - redukcja); //jesli redukcja nie jest zbyt silna, zadaje uszkodzenia
                                return 1;
                            }
                            else if ((*spr_r[l]) == 'e') {
                                (*spr_w[l]) = (*spr_w[l]) - sila;//uszkadza plyte
                                *uw = *uw - sila;//zadaje dodatkowe uszkodzenia UFO (wrazliwy punkt);
                            }
                        }
                        return 1;
                    }
                }
            }
        }
        if (sqrt((ax - ux) * (ax - ux) + (ay - uy) * (ay - uy)) <= UFOPro + ar + TOL) {//UFO

            if (realne) {
                *uw = *uw - sila;//zadaje uszkodzenia UFO
            }
            return 1;

        }
        return 0;//zwraca brak trafien
    }


};//LEKKIE POCISKI - KONIEC








class SPR {

public:
    Sound S_sound_atak = LoadSound("C:/Users/jarom/OneDrive/Pulpit/UFO2/UFO2/dŸwiêk/laser.mp3");//dzwiek ataku (musi byc inicjowane, bo inaczej bledy)
    bool S_wrog = false;//false - do UFO, true - do wrogow
    Rectangle D_SoRec = { 0, 0, (float)20, (float)20 };//wycinek prostokatny zrodla z ktorego rysowana bedzie dzialo
    Rectangle D_DeRec;//prostokat w ktorym umieszczony zostanie sprzet statyczny
    Rectangle O_DeRec;//prostokat w ktorym umieszczony zostanie sprzet celujacy
    Rectangle P_SoRec = { 0, 0, (float)35, (float)34 };//wycinek prostokatny zrodla z ktorego rysowana bedzie plyta
    Rectangle P_DeRec;//prostokat w ktorym umieszczona zostanie plyta
    double S_w;//HP
    int S_m;//masa
    int trafienia;//przenioslem z lokalnej, bo moge ich teraz uzyc do grafiki
    double S_x;//X
    double S_y;//Y
    double S_k;//kat pozycji
    double T_x;//X wiezy
    double T_y;//Y wiezy
    double T_k;//kat wiezy (tylko z systemem celowniczym)
    char S_typ;//typ sprzetu (plyta/obrotowy/statyczny)
    /*
    d - statyczny
    o - obrotowy
    p - plyta
    */
    char S_rodzaj;//rodzaj wiezyczki/sprzetu itp
    /*
    d - dzialo
    k - karabin
    l - laser
    r - wyrzutnia rakiet
    # - reflektor
    > - dopalacz
    t - tarcza
    0 - pusty
    e - plyta energetyczna
    p - plyta pancerza

    */
    char S_akcja = 'z';//aktywnosc sprzetu
    /*
    a - atakuje
    0 - oczekuje na dzialanie
    z - zniszczony/ nie istnieje
    */
    bool S_inteligencja = false;//Czy ma modyfikacje inteligencji
    Vector2 D_srodek{ (float)20 / 2, (float)20 / 2 };//wskazuje punkt zaczepu/obrotu stacjonarnego sprzetu
    Vector2 O_srodek{ (float)20 / 2, (float)20 - 4 };//wskazuje punkt zaczepu/obrotu celujacego sprzetu
    Vector2 P_srodek{ (float)20.5, (float)16 / 2 };//wskazuje punkt zaczepu/obrotu plyty

    double T_k_pom;//pomocniczy kat dla tarcz laserowych
    double zasieg;//zasieg broni
    int przeladowanie;//,,zuzycie szybkostrzelnosci"; odliczanie/parametr do obliczania mocy dla lasera
    int szybkostrzelnosc;//ograniczenie szybkostrzelnosci/parametr punktu startowego mocy dla lasera
    char klawisz;//przypisany klawisz od 1 do 5
    double sila;//sila razenia
    double EN_zuzycie = 0.0;//zuzyta energia


    Rectangle AtakRec;//prostokat ataku
    Rectangle AtakKRRec;//prostokat 2. grafiki ataku
    Vector2 Atak_srodek;//wskazuje punkt zaczepu/obrotu pola ataku
    Vector2 Atak_lufa;//wskazuje polozenie wylotu lufy wzgledem pozycji sprzetu/wiezy
    Vector2 Atak_punkt_krytyczny;//wskazuje punkt zaczepu/obrotu pola 2. grafiki ataku

    //Tu prototypy chyba nie sa potrzebne. Na wszelki wypadek pod komentarzem 
    //Vector2 poz_lufa(char rodzaj, double ux, double uy);
    //void ustaw_AtakRec()

    void S_inicjuj(bool wlasciciel) {//inicjuje wartosci zaleznie od rodzaju sprzetu. Czytelniejsze od konstruktora, moim zdaniem.
        S_wrog = wlasciciel;
        trafienia = 0;
        T_k_pom = 0.0;
        switch (S_rodzaj) {
        case 'k'://KARABIN - START
            UnloadSound(S_sound_atak);
            S_sound_atak = LoadSound("C:/Users/jarom/OneDrive/Pulpit/UFO2/UFO2/dŸwiêk/karabin.mp3");
            S_x = 0.0;
            S_y = 0.0;
            S_m = 50;
            S_k = 0;
            S_akcja = '0';
            S_w = 60;
            T_k = 0.0;
            zasieg = 600.0;
            przeladowanie = 0;
            szybkostrzelnosc = 0;//uzywana do oznaczenia pozostalej amunicji z pakietu
            sila = 0;
            EN_zuzycie = 0.0;
            Atak_srodek = { (float)(3.0 / 2.0), (float)0 };
            Atak_lufa = { (float)0.0, (float)0.0 };
            Atak_punkt_krytyczny = { (float)0.0, (float)0.0 };
            break;//KARABIN - KONIEC
        case 'd'://DZIALO - START
            UnloadSound(S_sound_atak);
            S_sound_atak = LoadSound("C:/Users/jarom/OneDrive/Pulpit/UFO2/UFO2/dŸwiêk/dzialko.mp3");
            S_x = 0.0;
            S_y = 0.0;
            S_m = 80;
            S_k = 0;
            S_akcja = '0';
            S_w = 80;
            T_k = 0.0;
            zasieg = 1000.0;
            przeladowanie = 0;
            szybkostrzelnosc = 3;
            sila = 0;
            EN_zuzycie = 0.0;
            Atak_srodek = { (float)(3.0 / 2.0), (float)0 };
            Atak_lufa = { (float)0.0, (float)0.0 };
            Atak_punkt_krytyczny = { (float)0.0, (float)0.0 };
            break;//DZIALO - KONIEC
        case 'l'://LASER - START
            UnloadSound(S_sound_atak);
            S_sound_atak = LoadSound("C:/Users/jarom/OneDrive/Pulpit/UFO2/UFO2/dŸwiêk/laser.mp3");
            S_x = 0.0;
            S_y = 0.0;
            S_m = 75;
            S_k = 0;
            S_akcja = '0';
            S_w = 75;
            T_k = 0.0;
            zasieg = 100.0;
            przeladowanie = -1200;
            szybkostrzelnosc = 1;
            sila = 0;
            EN_zuzycie = 0.0;
            Atak_srodek = { (float)(3.0 / 2.0), (float)0 };
            Atak_lufa = { (float)0.0, (float)0.0 };
            Atak_punkt_krytyczny = { (float)0.0, (float)0.0 };
            break;//LASER - KONIEC
        case 'r'://W.RAKIET - START
            UnloadSound(S_sound_atak);
            S_sound_atak = LoadSound("C:/Users/jarom/OneDrive/Pulpit/UFO2/UFO2/dŸwiêk/rakieta.mp3");
            S_x = 0.0;
            S_y = 0.0;
            S_m = 90;
            S_k = 0;
            S_akcja = '0';
            S_w = 100;
            T_k = 0.0;
            zasieg = 2000.0;
            przeladowanie = 0;
            szybkostrzelnosc = 5;
            sila = 0;
            EN_zuzycie = 0.0;
            Atak_srodek = { (float)(3.0 / 2.0), (float)0 };
            Atak_lufa = { (float)0.0, (float)0.0 };
            Atak_punkt_krytyczny = { (float)0.0, (float)0.0 };
            break;//W>RAKIET - KONIEC
        case '#'://REFLEKTOR - START
            S_x = 0.0;
            S_y = 0.0;
            S_m = 15;
            S_k = 0;
            S_akcja = '0';
            S_w = 30;
            T_k = 0.0;
            zasieg = 140.0;
            przeladowanie = 0;
            szybkostrzelnosc = 0;
            sila = 0;
            EN_zuzycie = 0.0;
            Atak_srodek = { (float)(7.0 / 2.0), (float)0 };
            Atak_lufa = { (float)0.0, (float)0.0 };
            Atak_punkt_krytyczny = { (float)0.0, (float)0.0 };
            break;//REFLEKTOR - KONIEC
        case '>'://DOPALACZ - START
            S_x = 0.0;
            S_y = 0.0;
            S_m = 10;
            S_k = 0;
            S_akcja = '0';
            S_w = 40;
            T_k = 0.0;
            zasieg = 0.0;
            przeladowanie = 0;
            szybkostrzelnosc = 0;
            sila = 0;
            EN_zuzycie = 0.0;
            Atak_srodek = { (float)(7.0 / 2.0), (float)0 };
            Atak_lufa = { (float)0.0, (float)0.0 };
            Atak_punkt_krytyczny = { (float)0.0, (float)0.0 };
            break;//REFLEKTOR - KONIEC
        case 't'://TARCZA - START
            S_x = 0.0;
            S_y = 0.0;
            S_m = 100;
            S_k = 0;
            S_akcja = '0';
            S_w = 200;
            T_k = 0.0;
            zasieg = 100.0;
            przeladowanie = 0;
            szybkostrzelnosc = 0;
            sila = 0;
            EN_zuzycie = 0.0;
            Atak_srodek = { (float)(30.0 / 2.0), (float)0.0 };
            Atak_lufa = { (float)0.0, (float)0.0 };
            Atak_punkt_krytyczny = { (float)0.0, (float)0.0 };
            break;//TARCZA - KONIEC
        case 'e'://GENERATOR ENERGII - START
            S_x = 0.0;
            S_y = 0.0;
            S_m = 20;
            S_k = 0;
            S_akcja = '0';
            S_w = 100;
            T_k = 0.0;
            zasieg = 0.0;
            przeladowanie = 0;
            szybkostrzelnosc = 0;
            sila = 0;
            EN_zuzycie = 0.0;
            Atak_srodek = { (float)(30.0 / 2.0), (float)0.0 };
            Atak_lufa = { (float)0.0, (float)0.0 };
            Atak_punkt_krytyczny = { (float)0.0, (float)0.0 };
            break;//GENERATOR ENERGII - KONIEC
        case 'p'://PANCERZ - START
            S_x = 0.0;
            S_y = 0.0;
            S_m = 120;
            S_k = 0;
            S_akcja = '0';
            S_w = 333.0;
            T_k = 0.0;
            zasieg = 0.0;
            przeladowanie = 0;
            szybkostrzelnosc = 0;
            sila = 0;
            EN_zuzycie = 0.0;
            Atak_srodek = { (float)(30.0 / 2.0), (float)0.0 };
            Atak_lufa = { (float)0.0, (float)0.0 };
            Atak_punkt_krytyczny = { (float)0.0, (float)0.0 };
            break;//PANCERZ - KONIEC
        default://brak
            S_x = 0.0;
            S_y = 0.0;
            S_m = 0.0;
            S_k = 0;
            S_akcja = 'z';
            S_w = 0.0;
            T_k = 0.0;
            zasieg = 0.0;
            przeladowanie = 0;
            szybkostrzelnosc = 0;
            sila = 0;
            EN_zuzycie = 0.0;
            Atak_srodek = { (float)(30.0 / 2.0), (float)0.0 };
            Atak_lufa = { (float)0.0, (float)0.0 };
            Atak_punkt_krytyczny = { (float)0.0, (float)0.0 };
            break;
        }

    }

    void S_aktualizuj(bool kl_tab[], double ux, double uy, double* uw, double U_EN, SPR spr[], char* mysliwce_a[], double* mysliwce_x[], double* mysliwce_y[], double* mysliwce_r[], double* mysliwce_w[], double* mysliwce_p[], char* mysliwce_u[], int RL_mysliwce, char* ogniki_a[], char* ogniki_charakter[], char* ogniki_kolor[], int* ogniki_sp[], double* ogniki_x[], double* ogniki_y[], double* ogniki_r[], double* ogniki_w[], double* ogniki_p[], char* ogniki_u[], int RL_ogniki, char* strzelcy_a[], double* strzelcy_x[], double* strzelcy_y[], double* strzelcy_r[], double* strzelcy_w[], double* strzelcy_p[], char* strzelcy_u[], int RL_strzelcy, Tarcza tarcze[], int RL_tarcze, CiezkiPocisk cie_poc[], int* AM_cp, int RL_ciezkie_pociski, LekkiPocisk lek_poc[], int* AM_lp, int RL_lekkie_pociski, Rakieta rak_poc[], int* AM_rp, int RL_rakiety) {//aktualizuj parametry
        //RL - seria argumentow int przechowujacych rozmiar tablic
        if (S_wrog) EN_zuzycie = 0.0;//przeciwnicy nie maja ograniczen amunicji
        int zasiegpom = zasieg;//przechowuje ostatni postep wiazki (laser)
        if (S_inteligencja) zasiegpom = 400.0;
        trafienia = 0;//zlicza trafienia
        int RL_trafieni = 0;
        if (!S_wrog) RL_trafieni = RL_strzelcy + RL_ogniki + RL_tarcze + 4 * RL_mysliwce + RL_rakiety;//rozmiar tablicy z trafionymi celami
        else RL_trafieni = 9 + RL_tarcze + RL_rakiety;
        bool* trafieni_tab = new bool[RL_trafieni];//odznacza raz trafione cele
        for (int i = 0; i < RL_trafieni; i++) {// ={0}  =  crasch
            trafieni_tab[i] = false;
        }
        switch (S_rodzaj) {//do dobudowy o kolejne sprzety

        case 'k'://KARABIN - START


            //punkt wystrzalu wzgledem pozycji sprzetu/wiezy - obliczenie przesuniecia
            if (!S_wrog) {
                if (S_typ == 'o') Atak_lufa = poz_linia(l_przesuniecie_lufy, ux, uy, T_k + S_k - 90.0, T_x, T_y);//punkt wystrzalu wzgledem pozycji sprzetu/wiezy - obliczenie przesuniecia
                else Atak_lufa = poz_linia(l_przesuniecie_lufy - TOWKAT, ux, uy, S_k - 90.0, S_x, S_y);
            }
            else {
                if (S_typ == 'o') Atak_lufa = poz_linia(l_przesuniecie_lufy + TOWKAT, ux, uy, T_k + S_k - 90.0, T_x, T_y);//punkt wystrzalu wzgledem pozycji sprzetu/wiezy - obliczenie przesuniecia
                else Atak_lufa = poz_linia(l_przesuniecie_lufy, ux, uy, S_k - 90.0, S_x, S_y);
            }
            if (S_w <= TOL) {
                (S_akcja = 'z');
                if (IsSoundPlaying(S_sound_atak)) StopSound(S_sound_atak);//dŸwiêk - nie strzela
            }//jesli HP<0 zniszczony
            switch (S_akcja) {//wybiera czynnosc
            case '0'://oczekuje na dzialanie

                if (IsSoundPlaying(S_sound_atak)) StopSound(S_sound_atak);//dŸwiêk - nie strzela
                if (przeladowanie > 0) przeladowanie = przeladowanie - 1;// odliczanie czasu przed mozliwoscia ponownej aktywacji
                if (przeladowanie < 0) przeladowanie = 0;

                if (przeladowanie == 0 && (szybkostrzelnosc > 0 || (*AM_lp) > 0 || S_wrog)) {//I warunek strzalu (minelo dosc czasu od ostatniego strzalu i amunicja > 0)
                    if ((klawisz <= '5' && klawisz >= '1') || S_wrog) {//II warunek strzalu (przypisany klawisz ma przewidziana wartosc lub jest wrogiem)
                        if (kl_tab[klawisz - '1'] == true) {//Czy klawisz aktywacji wcisniety
                            S_akcja = 'a';//strzelaj
                            przeladowanie = 20;//minimalna ilosc klatek jak musi minac by znow aktywowac
                            if (!S_wrog) {
                                if (szybkostrzelnosc < 1) {
                                    (*AM_lp) = (*AM_lp) - 1;//zuzycie amunicji (jesli nie wroga)
                                    szybkostrzelnosc = 12;//1 "magazynek" to 12 strzalow
                                }
                                else szybkostrzelnosc = szybkostrzelnosc - 2;//2 strzaly na wykonanie
                            }
                        }
                    }
                }
                if (S_typ == 'o') AtakRec = { (float)T_x, (float)T_y, (float)0, (float)0 };//zerowanie parametrow
                else AtakRec = { (float)S_x, (float)S_y, (float)0, (float)0 };
                AtakKRRec = { (float)0, (float)0, (float)0, (float)0 };
                Atak_punkt_krytyczny = { (float)0, (float)0 };
                break;


            case 'a'://strzela

                if (przeladowanie == 10 || przeladowanie == 20) {
                    if (!(IsSoundPlaying(S_sound_atak))) PlaySound(S_sound_atak);//dŸwiêk
                    przeladowanie = przeladowanie - 1;
                    for (int j = 0; j < RL_lekkie_pociski; j++) {
                        if (!lek_poc[j].LP_aktywny) {
                            if (przeladowanie == 19) {
                                //1. lufa - przesuniecie
                                if (S_typ == 'o') Atak_lufa = poz_linia(l_przesuniecie_lufy + TOWKAT, ux, uy, T_k + S_k - 90.0 + KARKAT, T_x, T_y);//punkt wystrzalu wzgledem pozycji sprzetu/wiezy - obliczenie przesuniecia
                                else Atak_lufa = poz_linia(l_przesuniecie_lufy, ux, uy, S_k - 90.0 + KARKAT, S_x, S_y);
                                //1.lufa - generacja pocisku
                                if (S_typ == 'd') lek_poc[j].LP_generuj(T_x + Atak_lufa.x, T_y + Atak_lufa.y, ux, uy, S_k, S_wrog);
                                else lek_poc[j].LP_generuj(T_x + Atak_lufa.x, T_y + Atak_lufa.y, ux, uy, S_k + T_k, S_wrog);
                            }
                            else {
                                //2. lufa - przesuniecie
                                if (S_typ == 'o') Atak_lufa = poz_linia(l_przesuniecie_lufy + TOWKAT, ux, uy, T_k + S_k - 90.0 - KARKAT, T_x, T_y);//punkt wystrzalu wzgledem pozycji sprzetu/wiezy - obliczenie przesuniecia
                                else Atak_lufa = poz_linia(l_przesuniecie_lufy, ux, uy, S_k - 90.0 - KARKAT, S_x, S_y);
                                //2.lufa - generacja pocisku
                                if (S_typ == 'd') lek_poc[j].LP_generuj(T_x + Atak_lufa.x, T_y + Atak_lufa.y, ux, uy, S_k, S_wrog);
                                else lek_poc[j].LP_generuj(T_x + Atak_lufa.x, T_y + Atak_lufa.y, ux, uy, S_k + T_k, S_wrog);
                            }
                            j = RL_lekkie_pociski;
                        }
                    }
                }
                else {
                    if (przeladowanie > 0) przeladowanie = przeladowanie - 1;
                    else przeladowanie = 0;
                }

                if (przeladowanie == 0) {//koniec odliczania
                    S_akcja = '0';//oczekuj na dzialanie
                }
                break;


            case 'z'://zniszczony
                if (IsSoundPlaying(S_sound_atak)) StopSound(S_sound_atak);//dŸwiêk - nie strzela
                AtakRec = { (float)0, (float)0, (float)0, (float)0 };
                AtakKRRec = { (float)0, (float)0, (float)0, (float)0 };
                S_m = 0;
                EN_zuzycie = 0.0;
                break;
            default:
                break;

            }


            break;//KARABIN - KONIEC


        case 'd'://DZIALO - START


            //punkt wystrzalu wzgledem pozycji sprzetu/wiezy - obliczenie przesuniecia
            if (false) {
                if (S_typ == 'o') Atak_lufa = poz_linia(l_przesuniecie_lufy, ux, uy, T_k + S_k - 90.0, T_x, T_y);//punkt wystrzalu wzgledem pozycji sprzetu/wiezy - obliczenie przesuniecia
                else Atak_lufa = poz_linia(l_przesuniecie_lufy - TOWKAT, ux, uy, S_k - 90.0, S_x, S_y);
            }
            else {
                if (S_typ == 'o') Atak_lufa = poz_linia(l_przesuniecie_lufy + TOWKAT, ux, uy, T_k + S_k - 90.0, T_x, T_y);//punkt wystrzalu wzgledem pozycji sprzetu/wiezy - obliczenie przesuniecia
                else Atak_lufa = poz_linia(l_przesuniecie_lufy, ux, uy, S_k - 90.0, S_x, S_y);
            }
            if (S_w <= TOL) (S_akcja = 'z');//jesli HP<0 zniszczony
            switch (S_akcja) {//wybiera czynnosc
            case '0'://oczekuje na dzialanie

                if (IsSoundPlaying(S_sound_atak)) StopSound(S_sound_atak);//dŸwiêk - nie strzela
                if (przeladowanie > 0) przeladowanie = przeladowanie - 1;// odliczanie czasu przed mozliwoscia ponownej aktywacji
                if (przeladowanie < 0) przeladowanie = 0;

                if (przeladowanie == 0 && ((*AM_cp) > 0 || S_wrog)) {//I warunek strzalu (minelo dosc czasu od ostatniego strzalu i amunicja > 0)
                    if ((klawisz <= '5' && klawisz >= '1') || S_wrog) {//II warunek strzalu (przypisany klawisz ma przewidziana wartosc lub jest wrogiem)
                        if (kl_tab[klawisz - '1'] == true) {//Czy klawisz aktywacji wcisniety
                            S_akcja = 'a';//strzelaj
                            przeladowanie = 120;//minimalna ilosc klatek jak musi minac by znow aktywowac
                            if (!S_wrog) (*AM_cp) = (*AM_cp) - 1;//zuzycie amunicji (jesli nie wroga
                        }
                    }
                }
                if (S_typ == 'o') AtakRec = { (float)T_x, (float)T_y, (float)0, (float)0 };//zerowanie parametrow
                else AtakRec = { (float)S_x, (float)S_y, (float)0, (float)0 };
                AtakKRRec = { (float)0, (float)0, (float)0, (float)0 };
                Atak_punkt_krytyczny = { (float)0, (float)0 };
                break;


            case 'a'://strzela

                if (przeladowanie == 120) {
                    if (!(IsSoundPlaying(S_sound_atak))) PlaySound(S_sound_atak);//dŸwiêk
                    przeladowanie = przeladowanie - 1;
                    for (int j = 0; j < RL_ciezkie_pociski; j++) {
                        if (!cie_poc[j].CP_aktywny) {
                            if (S_typ == 'd') cie_poc[j].CP_generuj(T_x + Atak_lufa.x, T_y + Atak_lufa.y, ux, uy, S_k, S_wrog);
                            else cie_poc[j].CP_generuj(T_x + Atak_lufa.x, T_y + Atak_lufa.y, ux, uy, S_k + T_k, S_wrog);
                            j = RL_ciezkie_pociski;
                        }
                    }
                }
                else {
                    if (przeladowanie > 0) przeladowanie = przeladowanie - 1;
                    else przeladowanie = 0;
                }

                if (przeladowanie == 0) {//koniec odliczania
                    S_akcja = '0';//oczekuj na dzialanie
                }
                break;


            case 'z'://zniszczony
                if (IsSoundPlaying(S_sound_atak)) StopSound(S_sound_atak);//dŸwiêk - nie strzela
                AtakRec = { (float)0, (float)0, (float)0, (float)0 };
                AtakKRRec = { (float)0, (float)0, (float)0, (float)0 };
                S_m = 0;
                EN_zuzycie = 0.0;
                break;
            default:
                break;

            }


            break;//DZIALO - KONIEC

        case 'l'://LASER - START


            if (S_typ == 'o') Atak_lufa = poz_linia(l_przesuniecie_lufy, ux, uy, T_k + S_k - 90.0, T_x, T_y);//punkt wystrzalu wzgledem pozycji sprzetu/wiezy - obliczenie przesuniecia
            else Atak_lufa = poz_linia(l_przesuniecie_lufy - TOWKAT, ux, uy, S_k - 90.0, S_x, S_y);
            if (S_w <= TOL) (S_akcja = 'z');//jesli HP<0 zniszczony
            switch (S_akcja) {//wybiera czynnosc
            case '0'://oczekuje na dzialanie
                sila = 0.0;//zeruje sile ataku

                if (S_inteligencja) {//TARCZA LASEROWA
                    if (przeladowanie > 0) przeladowanie = przeladowanie - 2;//ogromna szybkostrzelnosc - krotki czas przeladowania, szybki ladowanie
                    if (przeladowanie < 0) przeladowanie = 0;//stala wartosc poczatkowa
                }
                else {//DZIALO LASEROWE
                    if (przeladowanie > -1200) przeladowanie = przeladowanie - 1;//gromadzenie energii przed wystrzalem
                }
                if (przeladowanie <= 0 && U_EN > TOL) {//I warunek aktywacji wiazki (bron nie przeciazana i energia > 0)

                    if (!S_inteligencja) {//Dzialo laserowe
                        if (S_wrog || (klawisz <= '5' && klawisz >= '1')) {//II warunek aktywacji wiazki (przypisany klawisz ma przewidziana wartosc lub pochodzi od przeciwnika)
                            if (kl_tab[klawisz - '1'] == true) {//Czy klawisz aktywacji wcisniety
                                S_akcja = 'a';//atakuj
                                szybkostrzelnosc = przeladowanie;//do obliczenia czasu aktywnosci wiazki
                                zasieg = 0.0;//zwiekszanie mocy od 0
                            }
                        }
                    }
                    else {//Tarcza laserowa

                        EN_zuzycie = EN_zuzycie + 1.0 / 600.0;//znikome zuzycie energii na system inteligentny
                        zasieg = 3.0;//analogicznie do trybu ataku przechodzi trase potencjalnego ataku i sprawdza, czy moze cos trafic
                        for (int j = 0; j < (int)(zasiegpom / 3.0) + 1; j++) {
                            if (!(trafienia >= 1)) zasieg = zasieg + 3.0;//Czy trafia juz w jakis cel?
                            else {
                                S_akcja = 'a';//zlokalizowal cel wiec niech atakuje
                                j = (int)zasiegpom;//w takim razie nie ma na co czekac, wychodzi z petli
                            }

                            if (S_typ == 'o') Atak_punkt_krytyczny = poz_linia(zasieg + l_przesuniecie_lufy + 1.0, ux, uy, S_k + T_k_pom - 90.0, T_x, T_y);//wyznaczenie teoretycznego punktu konca wiazki
                            else Atak_punkt_krytyczny = poz_linia(zasieg + l_przesuniecie_lufy - TOWKAT + 1.0, ux, uy, S_k - 90.0, S_x, S_y);
                            if (S_typ == 'o') trafienia = trafienia + obl_trafienia(trafieni_tab, rak_poc, RL_rakiety, tarcze, RL_tarcze, spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, RL_mysliwce, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, RL_ogniki, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, RL_strzelcy, T_x + Atak_punkt_krytyczny.x, T_y + Atak_punkt_krytyczny.y, 1.5, false);//Sprawdza czy moze trafic cos w zasiegu
                            else trafienia = trafienia + obl_trafienia(trafieni_tab, rak_poc, RL_rakiety, tarcze, RL_tarcze, spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, RL_mysliwce, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, RL_ogniki, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, RL_strzelcy, S_x + Atak_punkt_krytyczny.x, S_y + Atak_punkt_krytyczny.y, 1.5, false);
                        }
                        if (S_typ == 'o') {//obrotowa - automatyczne obracanie, by zwiekszyc szanse wykrycia celu
                            if (T_k_pom + 5.0 * szybkostrzelnosc >= 45.0 + TOL || T_k_pom + 5.0 + szybkostrzelnosc <= -45.0 - TOL) szybkostrzelnosc = -szybkostrzelnosc;
                            T_k_pom = T_k_pom + 5.0 * szybkostrzelnosc;//szybkostrzelnosc jako nieuzytek wykorzystana do oznaczenia kierunku obrotu;
                            EN_zuzycie = EN_zuzycie + 1.0 / 900.0;//znikome zuzycie energii na automatyczny obrot
                        }
                        if (S_akcja == '0') T_k = 0.0;
                        else T_k = T_k_pom;


                    }

                }
                if (S_typ == 'o') AtakRec = { (float)T_x, (float)T_y, (float)3, (float)0 };//zerowanie parametrow
                else AtakRec = { (float)S_x, (float)S_y, (float)3, (float)0 };
                AtakKRRec = { (float)0, (float)0, (float)0, (float)0 };
                Atak_punkt_krytyczny = { (float)0, (float)0 };
                if (!S_inteligencja || !(S_akcja == 'a')) break;


            case 'a'://atakuje
                zasieg = 3.0;
                for (int j = 0; j < (int)(zasiegpom / 3.0) + 4; j++) {//przejscie calej wiazki od poczatku do bierzacego postepu (o 3 piksele na wykonanie)   
                    if (trafienia != -1 && zasieg < (1000.0 - trafienia * 25.0) && (!(trafienia >= 5))) zasieg = zasieg + 3.0;//ograniczenie zasiegu i przestrzelenia celow
                    else if (zasieg < (1000.0 - trafienia * 25.0)) {//minimalne przedluzenie wiazki po trafieniu dla lepszych efektow wizualnych
                        zasieg = zasieg + 3.0;
                        if (j < (int)(zasiegpom / 3.0)) j = (int)(zasiegpom / 3.0);//ustawienie pozostalej liczby wykonan (w zwiazku z powyzszym)
                    }
                    if (zasieg > (1000.0 - trafienia * 25.0)) zasieg = 1000.0 - trafienia * 25.0;//szybka redukcja dlugosci wiazki po przesunieciu na liczniejsza grupe
                    ustaw_AtakRec();//zwieksza/zachowuje pole ataku

                    if (S_typ == 'o') Atak_punkt_krytyczny = poz_linia(zasieg + l_przesuniecie_lufy + 1.0, ux, uy, S_k + T_k - 90.0, T_x, T_y);//wyznaczenie punktu konca wiazki
                    else Atak_punkt_krytyczny = poz_linia(zasieg + l_przesuniecie_lufy - TOWKAT + 1.0, ux, uy, S_k - 90.0, S_x, S_y);

                    if (S_inteligencja) sila = (1500.0 - zasieg) / 1000.0 * (double)abs(15 + (przeladowanie + 20)) / 50.0;//Tarcza laserowa szybciej zada wiecej uszkodzen, ale jej maksymalna moc razenia jest mala
                    else sila = (1500.0 - zasieg) / 1000.0 * (double)abs(150 + (przeladowanie - szybkostrzelnosc)) / 500.0;//sila razenia

                    if (trafienia != -1) {//po trafieniu w tarcze nie ma zadnego zadania poza animacja
                        if (S_wrog) {
                            if (S_typ == 'o') trafienia = trafienia + wrog_obl_trafienia(trafieni_tab, sila, ux, uy, uw, spr, rak_poc, RL_rakiety, tarcze, RL_tarcze, T_x + Atak_punkt_krytyczny.x, T_y + Atak_punkt_krytyczny.y, 1.5, true);//oblicza trafienia celow
                        }
                        else {
                            if (S_typ == 'o') trafienia = trafienia + obl_trafienia(trafieni_tab, rak_poc, RL_rakiety, tarcze, RL_tarcze, spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, RL_mysliwce, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, RL_ogniki, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, RL_strzelcy, T_x + Atak_punkt_krytyczny.x, T_y + Atak_punkt_krytyczny.y, 1.5, true);//oblicza trafienia celow
                            else trafienia = trafienia + obl_trafienia(trafieni_tab, rak_poc, RL_rakiety, tarcze, RL_tarcze, spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, RL_mysliwce, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, RL_ogniki, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, RL_strzelcy, S_x + Atak_punkt_krytyczny.x, S_y + Atak_punkt_krytyczny.y, 1.5, true);
                        }
                    }
                }

                if (S_inteligencja) EN_zuzycie = EN_zuzycie + ((500.0 + zasieg) / 1000.0 * (double)abs(15 + (przeladowanie + 20)) / 600.0);//Tarcza laserowa zuzywa znacznie mniej energii
                else EN_zuzycie = EN_zuzycie + 7.5 * ((500.0 + zasieg) / 1000.0 * (double)abs(150 + (przeladowanie - szybkostrzelnosc)) / 600.0);//zuzycie energii, zerowane i odbierane przez UFO

                przeladowanie = przeladowanie + 5;//przeciazanie mocy dzialka;
                if ((S_inteligencja && (przeladowanie > 20 || trafienia == 0)) || U_EN - EN_zuzycie <= TOL || przeladowanie > 1200 || (!(kl_tab[klawisz - '1'] == true) && !S_inteligencja)) {//przerwanie emisji na skutek przeciazenia broni lub przerwania aktywacji
                    //TARCZA LAEROWA: przerwanie gdy nie trafia niczego lub sie przeciazy (szybciej sie przeciaza niz dzialo, ale bron regeneruje sie niemal natychmiast)
                    S_akcja = '0';//oczekuj na dzialanie
                }
                break;


            case 'z'://zniszczony
                if (IsSoundPlaying(S_sound_atak)) StopSound(S_sound_atak);//dŸwiêk - nie strzela
                AtakRec = { (float)0, (float)0, (float)0, (float)0 };
                AtakKRRec = { (float)0, (float)0, (float)0, (float)0 };
                S_m = 0;
                EN_zuzycie = 0.0;
                break;
            default:
                break;

            }


            break;//LASER - KONIEC



        case 'r'://W.RAKIET



            //punkt wystrzalu wzgledem pozycji sprzetu/wiezy - obliczenie przesuniecia
            if (false) {
                if (S_typ == 'o') Atak_lufa = poz_linia(l_przesuniecie_lufy, ux, uy, T_k + S_k - 90.0, T_x, T_y);//punkt wystrzalu wzgledem pozycji sprzetu/wiezy - obliczenie przesuniecia
                else Atak_lufa = poz_linia(l_przesuniecie_lufy - TOWKAT, ux, uy, S_k - 90.0, S_x, S_y);
            }
            else {
                if (S_typ == 'o') Atak_lufa = poz_linia(l_przesuniecie_lufy + TOWKAT, ux, uy, T_k + S_k - 90.0, T_x, T_y);//punkt wystrzalu wzgledem pozycji sprzetu/wiezy - obliczenie przesuniecia
                else Atak_lufa = poz_linia(l_przesuniecie_lufy, ux, uy, S_k - 90.0, S_x, S_y);
            }
            if (S_w <= TOL) (S_akcja = 'z');//jesli HP<0 zniszczony
            switch (S_akcja) {//wybiera czynnosc
            case '0'://oczekuje na dzialanie

                if (IsSoundPlaying(S_sound_atak)) StopSound(S_sound_atak);//dŸwiêk - nie strzela
                if (przeladowanie > 0) przeladowanie = przeladowanie - 1;// odliczanie czasu przed mozliwoscia ponownej aktywacji
                if (przeladowanie < 0) przeladowanie = 0;

                if (przeladowanie == 0 && ((*AM_rp) > 0 || S_wrog)) {//I warunek strzalu (minelo dosc czasu od ostatniego strzalu i amunicja > 0)
                    if ((klawisz <= '5' && klawisz >= '1') || S_wrog) {//II warunek strzalu (przypisany klawisz ma przewidziana wartosc lub jest wrogiem)
                        if (kl_tab[klawisz - '1'] == true) {//Czy klawisz aktywacji wcisniety
                            S_akcja = 'a';//strzelaj
                            przeladowanie = 300;//minimalna ilosc klatek jaka musi minac by znow aktywowac
                            if (!S_wrog) (*AM_rp) = (*AM_rp) - 1;//zuzycie amunicji (jesli nie wroga
                        }
                    }
                }
                if (S_typ == 'o') AtakRec = { (float)T_x, (float)T_y, (float)0, (float)0 };//zerowanie parametrow
                else AtakRec = { (float)S_x, (float)S_y, (float)0, (float)0 };
                AtakKRRec = { (float)0, (float)0, (float)0, (float)0 };
                Atak_punkt_krytyczny = { (float)0, (float)0 };
                break;


            case 'a'://strzela

                if (przeladowanie == 300) {
                    if (S_inteligencja && rak_poc[szybkostrzelnosc].RP_aktywna) rak_poc[szybkostrzelnosc].RP_inteligencja = false;//przestaje kierowac stara rakieta inteligentna, gdy wystrzeliwuje nowa.
                    if (!(IsSoundPlaying(S_sound_atak))) PlaySound(S_sound_atak);//dŸwiêk
                    przeladowanie = przeladowanie - 1;
                    for (int j = 0; j < RL_rakiety; j++) {
                        if (rak_poc[j].RP_aktywna == 'z') {
                            if (S_typ == 'd') rak_poc[j].RP_generuj(T_x + Atak_lufa.x, T_y + Atak_lufa.y, ux, uy, S_k, S_wrog, S_inteligencja);
                            else rak_poc[j].RP_generuj(T_x + Atak_lufa.x, T_y + Atak_lufa.y, ux, uy, S_k + T_k, S_wrog, S_inteligencja);
                            szybkostrzelnosc = j;//przechowuje numer obslugiwanej rakiety inteligentnej
                            j = RL_rakiety;
                        }
                    }
                }
                else {
                    if (przeladowanie > 0) przeladowanie = przeladowanie - 1;
                    else przeladowanie = 0;
                }

                if (przeladowanie == 0) {//koniec odliczania
                    S_akcja = '0';//oczekuj na dzialanie
                }
                break;


            case 'z'://zniszczony
                if (IsSoundPlaying(S_sound_atak)) StopSound(S_sound_atak);//dŸwiêk - nie strzela
                AtakRec = { (float)0, (float)0, (float)0, (float)0 };
                AtakKRRec = { (float)0, (float)0, (float)0, (float)0 };
                S_m = 0;
                EN_zuzycie = 0.0;
                break;
            default:
                break;

            }


            break;//W>RAKIET - KONIEC




        case '#'://REFLEKTOR - START


            if (S_typ == 'o') Atak_lufa = poz_linia(l_przesuniecie_lufy - 4.8, ux, uy, T_k + S_k - 90.0, T_x, T_y);//punkt wystrzalu wzgledem pozycji sprzetu/wiezy - obliczenie przesuniecia
            else Atak_lufa = poz_linia(l_przesuniecie_lufy - TOWKAT - 4.8, ux, uy, S_k - 90.0, S_x, S_y);
            if (S_w <= TOL) (S_akcja = 'z');//jesli HP<0 zniszczony
            switch (S_akcja) {//wybiera czynnosc
            case '0'://oczekuje na dzialanie

                if (przeladowanie > 0) przeladowanie = przeladowanie - 1;// odliczanie czasu przed mozliwoscia wlaczenia swiatla
                if (przeladowanie < 0) przeladowanie = 0;

                if (przeladowanie == 0 && U_EN > TOL) {//I warunek emisji swiatla (minelo dosc czasu od wylaczenia i energia > 0)
                    if (klawisz <= '5' && klawisz >= '1') {//II warunek emisji swiatla (przypisany klawisz ma przewidziana wartosc)
                        if (kl_tab[klawisz - '1'] == true) {//Czy klawisz aktywacji wcisniety
                            S_akcja = 'a';//swiec
                            przeladowanie = 90;//minimalna ilosc klatek jak musi minac by wylaczyc
                            EN_zuzycie = EN_zuzycie + 1.2;//Dodatkowa drobna kara do energii za wlaczanie/wylaczanie
                        }
                    }
                }
                if (S_typ == 'o') AtakRec = { (float)T_x, (float)T_y, (float)0, (float)0 };//zerowanie parametrow
                else AtakRec = { (float)S_x, (float)S_y, (float)0, (float)0 };
                AtakKRRec = { (float)0, (float)0, (float)0, (float)0 };
                Atak_punkt_krytyczny = { (float)0, (float)0 };
                break;


            case 'a'://swieci

                ustaw_AtakRec();//ustawia pole swiecenia

                if (przeladowanie > 0) przeladowanie = przeladowanie - 1;// odliczanie czasu przed mozliwoscia wylaczenia swiatla
                if (przeladowanie < 0) przeladowanie = 0;

                for (double l = -45; l <= 45 + TOL; l = l + 1.0) {//luna sklada sie z wielu waskich dlugich ,,kresek"
                    for (int j = 0; j < 20; j++) {//przejscie wzdluz kazdej kreski po 7 pol (140 dlugosc, 140/7 = 20 wykonan/kreske)
                        if (S_typ == 'o') Atak_punkt_krytyczny = poz_linia(l_przesuniecie_lufy + (double)(j) * 7.0 - 4.8, ux, uy, l + S_k + T_k - 90.0, T_x, T_y);//wyznaczenie punktu badanego pod katem trafienia obiektu
                        else Atak_punkt_krytyczny = poz_linia(l_przesuniecie_lufy - TOWKAT + (double)(j) * 7.0 - 4.8, ux, uy, l + S_k - 90.0, S_x, S_y);//to samo dla stacjonarnego (wyzej obrotowy)
                        if (S_typ == 'o') trafienia = obl_trafienia(trafieni_tab, rak_poc, RL_rakiety, tarcze, RL_tarcze, spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, RL_mysliwce, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, RL_ogniki, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, RL_strzelcy, T_x + Atak_punkt_krytyczny.x, T_y + Atak_punkt_krytyczny.y, 4.5, true);//liczba bez znaczenia. Wazny jest skutek ,,uboczny" funkcji czyli odkrycie trafionych celow
                        else trafienia = obl_trafienia(trafieni_tab, rak_poc, RL_rakiety, tarcze, RL_tarcze, spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, RL_mysliwce, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, RL_ogniki, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, RL_strzelcy, S_x + Atak_punkt_krytyczny.x, S_y + Atak_punkt_krytyczny.y, 4.5, true);//to samo dla stacjonarnego (wyzej obrotowy)
                    }
                }

                EN_zuzycie = EN_zuzycie + 0.6;//zuzycie energii, zerowane i odbierane przez UFO

                if (U_EN - EN_zuzycie <= TOL || ((kl_tab[klawisz - '1'] == true) && przeladowanie == 0)) {//przerwanie emisji na skutek braku energii lub przerwania aktywacji
                    //Tutaj wlacze/wylaczenie przez klikniecie, a nie trzymanie klawisza
                    S_akcja = '0';//oczekuj na dzialanie
                    przeladowanie = 90;//minimalna ilosc klatek jak musi minac by ponownie wlaczyc
                    EN_zuzycie = EN_zuzycie + 1.2;//Dodatkowa drobna kara do energii za wlaczanie/wylaczanie
                }
                break;


            case 'z'://zniszczony
                AtakRec = { (float)0, (float)0, (float)0, (float)0 };
                AtakKRRec = { (float)0, (float)0, (float)0, (float)0 };
                S_m = 0;
                EN_zuzycie = 0.0;
                break;
            default:
                break;

            }


            break;//REFLEKTOR - KONIEC


        case '>'://DOPALACZ - START


            if (S_typ == 'o') Atak_lufa = poz_linia(l_przesuniecie_lufy - 4.8, ux, uy, T_k + S_k - 90.0, T_x, T_y);//punkt wystrzalu wzgledem pozycji sprzetu/wiezy - obliczenie przesuniecia
            else Atak_lufa = poz_linia(l_przesuniecie_lufy - TOWKAT - 4.8, ux, uy, S_k - 90.0, S_x, S_y);
            if (S_w <= TOL) (S_akcja = 'z');//jesli HP<0 zniszczony
            switch (S_akcja) {//wybiera czynnosc
            case '0'://oczekuje na dzialanie

                if (przeladowanie > 0) przeladowanie = przeladowanie - 1;// odliczanie czasu przed mozliwoscia wlaczenia swiatla
                if (przeladowanie < 0) przeladowanie = 0;

                if (przeladowanie == 0 && U_EN > TOL) {//I warunek wlaczenia (minelo dosc czasu od wylaczenia i energia > 0)
                    if (klawisz <= '5' && klawisz >= '1') {//II warunek wlaczenia (przypisany klawisz ma przewidziana wartosc)
                        if (kl_tab[klawisz - '1'] == true) {//Czy klawisz aktywacji wcisniety
                            S_akcja = 'a';//odrzuc
                            przeladowanie = 10;//minimalna ilosc klatek by moc wylaczyc
                            EN_zuzycie = EN_zuzycie + 10.0;//Dodatkowa kara do energii za wlaczanie/wylaczanie
                        }
                    }
                }
                Atak_punkt_krytyczny = { (float)0, (float)0 };
                break;


            case 'a'://odrzuca

                if (przeladowanie > 0) przeladowanie = przeladowanie - 1;// odliczanie czasu przed mozliwoscia wylaczenia swiatla
                if (przeladowanie < 0) przeladowanie = 0;

                if (S_typ == 'o') Atak_punkt_krytyczny = poz_linia(12.0, ux, uy, S_k + T_k - 90.0, S_x, S_y);//wyznaczenie wektora dodatkowej szybkosci
                else Atak_punkt_krytyczny = poz_linia(12.0, ux, uy, S_k - 90.0, S_x, S_y);//to samo dla stacjonarnego (wyzej obrotowy)

                EN_zuzycie = EN_zuzycie + 2.0;//zuzycie energii, zerowane i odbierane przez UFO

                if (U_EN - EN_zuzycie <= TOL || ((kl_tab[klawisz - '1'] == true) && przeladowanie == 0)) {//przerwanie emisji na skutek braku energii lub przerwania aktywacji
                    //Tutaj wlacze/wylaczenie przez klikniecie, a nie trzymanie klawisza
                    S_akcja = '0';//oczekuj na dzialanie
                    przeladowanie = 10;//minimalna ilosc klatek jak musi minac by ponownie wlaczyc
                    EN_zuzycie = EN_zuzycie + 1.0;//Dodatkowa drobna kara do energii za wlaczanie/wylaczanie
                }
                break;


            case 'z'://zniszczony
                AtakRec = { (float)0, (float)0, (float)0, (float)0 };
                AtakKRRec = { (float)0, (float)0, (float)0, (float)0 };
                S_m = 0;
                EN_zuzycie = 0.0;
                break;
            default:
                break;

            }


            break;//DOPALACZ - KONIEC


        case 't'://TARCZA - START


            //punkt wystrzalu wzgledem pozycji sprzetu/wiezy - obliczenie przesuniecia
            Atak_lufa = poz_linia(l_przesuniecie_lufy - TOWKAT - 4.8, ux, uy, S_k - 90.0, S_x, S_y);
            if (S_w <= TOL) (S_akcja = 'z');//jesli HP<0 zniszczony
            switch (S_akcja) {//wybiera czynnosc
            case '0'://oczekuje na dzialanie

                if (przeladowanie > 0) przeladowanie = przeladowanie - 1;// odliczanie czasu przed mozliwoscia ponownej aktywacji
                if (przeladowanie < 0) przeladowanie = 0;

                if (przeladowanie == 0 && U_EN - 100.0 > TOL) {//I warunek emisji tarczy (minelo dosc czasu od ostatniej generacji i energia > 100)
                    if (klawisz <= '5' && klawisz >= '1') {//II warunek emisji tarczy (przypisany klawisz ma przewidziana wartosc)
                        if (kl_tab[klawisz - '1'] == true) {//Czy klawisz aktywacji wcisniety
                            S_akcja = 'a';//generuj oslone
                            przeladowanie = 15;//minimalna ilosc klatek jak musi minac by znow aktywowac
                            EN_zuzycie = EN_zuzycie + 100.0;//zuzycie energii
                        }
                    }
                }
                if (S_typ == 'o') AtakRec = { (float)T_x, (float)T_y, (float)0, (float)0 };//zerowanie parametrow
                else AtakRec = { (float)S_x, (float)S_y, (float)0, (float)0 };
                AtakKRRec = { (float)0, (float)0, (float)0, (float)0 };
                Atak_punkt_krytyczny = { (float)0, (float)0 };
                break;


            case 'a'://emituje oslone

                if (przeladowanie == 15) {
                    przeladowanie = przeladowanie - 1;
                    for (int j = 0; j < RL_tarcze; j++) {
                        if (!tarcze[j].T_aktywna) {
                            tarcze[j].T_generuj(S_x + Atak_lufa.x, S_y + Atak_lufa.y, S_k);
                            j = RL_tarcze;
                        }
                    }
                }
                else {
                    if (przeladowanie > 0) przeladowanie = przeladowanie - 1;
                    else przeladowanie = 0;
                }

                if (U_EN - EN_zuzycie <= TOL || przeladowanie == 0) {//przerwanie emisji na skutek braku energii lub przerwania aktywacji
                    //Tutaj wlacze/wylaczenie przez klikniecie, a nie trzymanie klawisza
                    S_akcja = '0';//oczekuj na dzialanie
                    przeladowanie = 15;//minimalna ilosc klatek jaka musi minac by ponownie wlaczyc
                }
                break;


            case 'z'://zniszczony
                AtakRec = { (float)0, (float)0, (float)0, (float)0 };
                AtakKRRec = { (float)0, (float)0, (float)0, (float)0 };
                S_m = 0;
                EN_zuzycie = 0.0;
                break;
            default:
                break;

            }


            break;//TARCZA - KONIEC

        case 'e'://GENERATOR ENERGII

            if (S_w <= TOL) (S_akcja = 'z');//jesli HP<0 zniszczony
            switch (S_akcja) {
            case '0':
            case 'a':
                EN_zuzycie = EN_zuzycie - 5.0 * (S_w / 100.0);//daje energie do odebrania
            default:
                break;
            }
            break;

        case 'p'://PLYTA PANCERZA

            if (S_w <= TOL) (S_akcja = 'z');//jesli HP<0 zniszczony
            break;

        default:
            break;
        }



    }

    //obliczanie trafien i zadawanie uszkodzen
    int obl_trafienia(bool trafieni[], Rakieta rakiety[], int RL_rakiety, Tarcza tarcze[], int RL_tarcze, SPR spr[], char* mysliwce_a[], double* mysliwce_x[], double* mysliwce_y[], double* mysliwce_r[], double* mysliwce_w[], double* mysliwce_p[], char* mysliwce_u[], int RL_mysliwce, char* ogniki_a[], char* ogniki_charakter[], char* ogniki_kolor[], int* ogniki_sp[], double* ogniki_x[], double* ogniki_y[], double* ogniki_r[], double* ogniki_w[], double* ogniki_p[], char* ogniki_u[], int RL_ogniki, char* strzelcy_a[], double* strzelcy_x[], double* strzelcy_y[], double* strzelcy_r[], double* strzelcy_w[], double* strzelcy_p[], char* strzelcy_u[], int RL_strzelcy, double ax, double ay, double ar, bool realne) {//zlicza wrogow z wybranego zbioru, ktorych pozycje sa odlegle o nie wiecej niz promien przeciwnika + promien ataku w punkcie.
        //realne - czy zadaje uszkodzenia? Uzywane do rozroznienia sprawdzania inteligentnego i rzeczywistego strzalu.
        int a = 0;
        for (int l = 0; l < RL_tarcze; l++) {//trafienia w tarcze
            if (!trafieni[l + RL_ogniki + RL_strzelcy] && tarcze[l].T_aktywna) {//jesli tarcza aktywna/istnieje i jeszcze nie trafiona
                bool trafienie = false;//Tutaj przejscie po kilku punktach wzdluz tarczy i badanie dla nich promienia od punktu
                if (sqrt((ax - tarcze[l].T_x) * (ax - tarcze[l].T_x) + (ay - tarcze[l].T_y) * (ay - tarcze[l].T_y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                for (double k = 0; k < tarcze[l].T_Dx && !trafienie; k = k + 1.0 * tarcze[l].T_Dy) {
                    Vector2 pomprz = poz_linia(k, tarcze[l].T_x, tarcze[l].T_y, tarcze[l].T_k + 90.0, tarcze[l].T_x, tarcze[l].T_y);
                    if (sqrt((ax - tarcze[l].T_x - pomprz.x) * (ax - tarcze[l].T_x - pomprz.x) + (ay - tarcze[l].T_y - pomprz.y) * (ay - tarcze[l].T_y - pomprz.y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                    if (sqrt((ax - tarcze[l].T_x + pomprz.x) * (ax - tarcze[l].T_x + pomprz.x) + (ay - tarcze[l].T_y + pomprz.y) * (ay - tarcze[l].T_y + pomprz.y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                }
                if (trafienie) {//jesli trafil w tarcze
                    trafieni[l + RL_ogniki + RL_strzelcy] = true;
                    tarcze[l].T_zatrzymanie = 5;//zatrzymuje tarcze w miejscu
                    tarcze[l].T_w = tarcze[l].T_w + sila / 100.0;//nieznacznie wzmacnia tarcze swoja energia.
                    return -1;//kod trafienia tarczy
                }
            }
        }

        for (int l = 0; l < RL_rakiety; l++) {//trafienia w rakiety
            if (rakiety[l].RP_aktywna == 'a') {//Nie zniszczone
                if (sqrt((ax - rakiety[l].RP_x) * (ax - rakiety[l].RP_x) + (ay - rakiety[l].RP_y) * (ay - rakiety[l].RP_y)) <= rakiety[l].RP_r + ar + TOL) {
                    if (!trafieni[l + RL_strzelcy + RL_ogniki + RL_tarcze + 4 * RL_mysliwce]) {
                        trafieni[l + RL_strzelcy + RL_ogniki + RL_tarcze + 4 * RL_mysliwce] = true;
                        a = a + 1;
                        if (S_rodzaj == 'l' && S_inteligencja) rakiety[l].RP_w = -1.0;
                        else if (realne) {
                            rakiety[l].RP_w = rakiety[l].RP_w - sila;
                        }
                    }
                }
            }
        }



        for (int l = 0; l < RL_mysliwce; l++) {//przechodzi po Mysliwcach

            if ((*mysliwce_a[l] != 'z')) {//KADLUB
                if (sqrt((ax - (*mysliwce_x[l])) * (ax - (*mysliwce_x[l])) + (ay - (*mysliwce_y[l])) * (ay - (*mysliwce_y[l]))) <= (*mysliwce_r[l]) + ar + TOL) {
                    if (!trafieni[l + RL_ogniki + RL_tarcze + RL_strzelcy] && !(!realne && S_rodzaj != '#' && (*mysliwce_u[l]) == 'n')) {
                        trafieni[l + RL_ogniki + RL_tarcze + RL_strzelcy] = true;
                        a = a + 5;//dodaje trafienie
                        if (realne) {
                            if (S_rodzaj == '#') {//wykrycie reflektorem
                                if ((*mysliwce_u[l]) >= 'n' && (*mysliwce_u[l]) != '0') (*mysliwce_u[l]) = 'n' + 10;
                            }
                            else {
                                if ((*mysliwce_p[l]) >= -TOL) {//jak pancerz nie przebity, to go uszkadza, chociaz w przypadku lasera moze on zadac czesciowe uszkodzenia, gdy zbroja przebita.
                                    double redukcja = 0.0;
                                    redukcja = (double)(PlyPancerzMin + rand() % (PlyPancerzMax - PlyPancerzMin + 1));
                                    if (S_rodzaj == 'l') redukcja = redukcja / 5.0;//laser zadaje uszkodzenia co klatke, normalna redukcja bylaby niesprawiedliwa
                                    if ((sila - sila * (*mysliwce_p[l]) / 100.0) >= TOL) (*mysliwce_w[l]) = (*mysliwce_w[l]) - (sila - sila * (*mysliwce_p[l]) / 100.0);//pancerz pochlania ograniczona ilosc uszkodzen, gdy jest uszkodzony.
                                    if ((sila - redukcja) >= TOL) (*mysliwce_p[l]) = (*mysliwce_p[l]) - (sila - redukcja);

                                }
                                else {
                                    (*mysliwce_w[l]) = (*mysliwce_w[l]) - sila;//inaczej zadaje uszkodzenia
                                }
                                //else if ((sila - strzelcy[l].WS_pancerz) >= TOL) strzelcy[l].WS_w = strzelcy[l].WS_w - (sila - strzelcy[l].WS_pancerz);
                                //test skutecznosci przeciw zbroi, tolerancja by tu tylko przeszkadzala, bo chodzi o to by smieci tez nie zwiekszaly HP wroga (uszkodzenia moglybyb byc przez nie ujemne)
                            }
                        }
                    }
                }
            }

            for (int j = 0; j < 3; j++) {//trafienia na SPR mysliwca
                if (spr[3 * l + j].S_akcja != 'z') {//Nie zniszczone
                    if (spr[3 * l + j].S_typ != 'p') {//NIE PLYTY
                        if (sqrt((ax - spr[3 * l + j].T_x) * (ax - spr[3 * l + j].T_x) + (ay - spr[3 * l + j].T_y) * (ay - spr[3 * l + j].T_y)) <= 15.0 + ar + TOL) {
                            if (!trafieni[RL_tarcze + RL_ogniki + RL_strzelcy + 1 + 4 * l + j]) {
                                trafieni[RL_tarcze + RL_ogniki + RL_strzelcy + 1 + 4 * l + j] = true;
                                a = a + 5;
                                if (realne) {
                                    spr[3 * l + j].S_w = spr[3 * l + j].S_w - sila;
                                }
                            }
                        }
                    }
                    else {//PLYTY
                        if (sqrt((ax - spr[3 * l + j].T_x) * (ax - spr[3 * l + j].T_x) + (ay - spr[3 * l + j].T_y) * (ay - spr[3 * l + j].T_y)) <= PlyPancerzPro + ar + TOL) {
                            if (!trafieni[RL_tarcze + RL_ogniki + RL_strzelcy + 1 + 4 * l + j]) {
                                trafieni[RL_tarcze + RL_ogniki + RL_strzelcy + 1 + 4 * l + j] = true;
                                a = a + 5;
                                if (spr[3 * l + j].S_rodzaj == 'p') trafieni[l + RL_ogniki + RL_tarcze + RL_strzelcy] = true;//pancerz chroni korpus przed uszkodzeniami
                                if (realne) {
                                    if (spr[3 * l + j].S_rodzaj == 'p') {//DO ZROBIENIA JESLI BEDZIEMY ROBIC ZASLONE Z PLYTY DLA MYSLIWCOW
                                        double redukcja = 0.0;//ustanawia, a nastepnie ustawia redukcje z dostepnych widelek
                                        redukcja = (double)(PlyPancerzMin + rand() % (PlyPancerzMax - PlyPancerzMin + 1));
                                        if ((sila - sila * spr[3 * l + j].S_w / PlyPancerzHP) >= TOL) (*mysliwce_w[l]) = (*mysliwce_w[l]) - (sila - sila * spr[3 * l + j].S_w / PlyPancerzHP);//zbroja chrni przed uszkodzeniami, ale tylko w stopniu zaleznym od jej stanu. Im bardziej uszkodzona, tym wiecej uszkodzen przepusci.;
                                        if (sila - redukcja >= TOL) spr[3 * l + j].S_w = spr[3 * l + j].S_w - (sila - redukcja); //jesli redukcja nie jest zbyt silna, zadaje uszkodzenia
                                    }
                                }
                            }
                        }
                    }
                }
            }

        }



        for (int l = 0; l < RL_ogniki; l++) {//przechodzi po Ognikach
            if ((*ogniki_a[l] != 'z')) {
                if (sqrt((ax - (*ogniki_x[l])) * (ax - (*ogniki_x[l])) + (ay - (*ogniki_y[l])) * (ay - (*ogniki_y[l]))) <= (*ogniki_r[l]) + ar + TOL) {
                    if (!trafieni[l] && !(!realne && S_rodzaj != '#' && (*ogniki_u[l]) == 'n')) {
                        trafieni[l] = true;
                        if ((*ogniki_charakter[l]) == 'p' || (*ogniki_charakter[l]) == 'x')  a = a + 5;//pliy przeciazaja, ogniki nie
                        else a = a + 1;//dodaje trafienia. Ognikom proponuje dac +1, opancerzonym pilom ognikom +5, wiezyczkom ognikow +5, bosom +5
                        if (realne) {
                            if (S_rodzaj == '#') {//wykrycie reflektorem
                                if ((*ogniki_u[l]) >= 'n' && (*ogniki_u[l]) != '0') (*ogniki_u[l]) = 'n' + 10;
                            }
                            else {
                                if ((*ogniki_charakter[l]) == 'p' || (*ogniki_charakter[l]) == 'x') {
                                    double redukcja = 0.0;
                                    redukcja = (double)(PlyPancerzMin + rand() % (PlyPancerzMax - PlyPancerzMin + 1));
                                    if (S_rodzaj == 'l') redukcja = redukcja / 5.0;//laser zadaje uszkodzenia co klatke, normalna redukcja bylaby niesprawiedliwa
                                    if ((sila - redukcja) >= TOL) (*ogniki_p[l]) = (*ogniki_p[l]) - (sila - redukcja);

                                }
                                else {
                                    if (S_rodzaj == 'l' && (*ogniki_kolor[l]) == 'n') (*ogniki_sp[l]) = 2;//jesli laser w niebieski to gwaltowne przyspieszenie 
                                    else (*ogniki_w[l]) = (*ogniki_w[l]) - sila;//inaczej zadaje uszkodzenia
                                }
                                //else if ((sila - strzelcy[l].WS_pancerz) >= TOL) strzelcy[l].WS_w = strzelcy[l].WS_w - (sila - strzelcy[l].WS_pancerz);
                                //test skutecznosci przeciw zbroi, tolerancja by tu tylko przeszkadzala, bo chodzi o to by smieci tez nie zwiekszaly HP wroga (uszkodzenia moglybyb byc przez nie ujemne)
                            }
                        }
                    }
                }
            }
        }

        for (int l = 0; l < RL_strzelcy; l++) {//przechodzi po Strzelcach
            if ((*strzelcy_a[l] != 'z')) {
                if (sqrt((ax - (*strzelcy_x[l])) * (ax - (*strzelcy_x[l])) + (ay - (*strzelcy_y[l])) * (ay - (*strzelcy_y[l]))) <= (*strzelcy_r[l]) + ar + TOL) {
                    if (!trafieni[l + RL_ogniki] && !(!realne && S_rodzaj != '#' && (*strzelcy_u[l]) == 'n')) {
                        trafieni[l + RL_ogniki] = true;
                        a = a + 5;//dodaje trafienia. Ognikom proponuje dac +1, opancerzonym pilom ognikom +5, wiezyczkom ognikow +5, bosom +5
                        if (realne) {
                            if (S_rodzaj == '#') {//wykrycie reflektorem
                                if ((*strzelcy_u[l]) >= 'n' && (*strzelcy_u[l]) != '0') (*strzelcy_u[l]) = 'n' + 10;
                            }
                            else {
                                double redukcja = 0.0;
                                redukcja = (double)((int)((*strzelcy_p[l]) / 3 + 2 * TOL) + rand() % ((int)((*strzelcy_p[l]) * 2 / 3 + 2 * TOL) + 1));
                                if ((sila - redukcja) >= TOL) (*strzelcy_w[l]) = (*strzelcy_w[l]) - (sila - redukcja);
                                //else if ((sila - strzelcy[l].WS_pancerz) >= TOL) strzelcy[l].WS_w = strzelcy[l].WS_w - (sila - strzelcy[l].WS_pancerz);
                                //test skutecznosci przeciw zbroi, tolerancja by tu tylko przeszkadzala, bo chodzi o to by smieci tez nie zwiekszaly HP wroga (uszkodzenia moglybyb byc przez nie ujemne)
                            }
                        }
                    }
                }
            }
        }

        return a;//zwraca trafienia
    }

    int wrog_obl_trafienia(bool trafieni[], double sila, double ux, double uy, double* uw, SPR spr[], Rakieta rakiety[], int RL_rakiety, Tarcza tarcze[], int RL_tarcze, double ax, double ay, double ar, bool realne) {//zlicza trafienia od UFO i jego sprzetu zadjac im uszkodzenia, ktorych pozycje sa odlegle o nie wiecej niz promien celu + promien ataku w punkcie.
        //realne - czy zadaje uszkodzenia? Uzywane do rozroznienia sprawdzania inteligentnego i rzeczywistego strzalu.
        int a = 0;//zeruje trafienia
        for (int l = 0; l < RL_tarcze; l++) {//trafienia w tarcze
            if (!trafieni[l + 9] && tarcze[l].T_aktywna) {//jesli tarcza aktywna/istnieje i jeszcze nie trafiona
                bool trafienie = false;//Tutaj przejscie po kilku punktach wzdluz tarczy i badanie dla nich promienia od punktu
                if (sqrt((ax - tarcze[l].T_x) * (ax - tarcze[l].T_x) + (ay - tarcze[l].T_y) * (ay - tarcze[l].T_y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                for (double k = 0; k < tarcze[l].T_Dx && !trafienie; k = k + 1.0 * tarcze[l].T_Dy) {
                    Vector2 pomprz = poz_linia(k, tarcze[l].T_x, tarcze[l].T_y, tarcze[l].T_k + 90.0, tarcze[l].T_x, tarcze[l].T_y);
                    if (sqrt((ax - tarcze[l].T_x - pomprz.x) * (ax - tarcze[l].T_x - pomprz.x) + (ay - tarcze[l].T_y - pomprz.y) * (ay - tarcze[l].T_y - pomprz.y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                    if (sqrt((ax - tarcze[l].T_x + pomprz.x) * (ax - tarcze[l].T_x + pomprz.x) + (ay - tarcze[l].T_y + pomprz.y) * (ay - tarcze[l].T_y + pomprz.y)) <= tarcze[l].T_Dy / 2.0 + ar + TOL) trafienie = true;
                }
                if (trafienie) {//jesli trafil w tarcze
                    trafieni[l + 9] = true;
                    tarcze[l].T_zatrzymanie = 5;//zatrzymuje tarcze w miejscu
                    tarcze[l].T_w = tarcze[l].T_w + sila / 100.0;//nieznacznie wzmacnia tarcze swoja energia.
                    return -1;//kod trafienia tarczy
                }
            }
        }

        for (int l = 0; l < RL_rakiety; l++) {//trafienia w rakiety
            if (rakiety[l].RP_aktywna == 'a') {//Nie zniszczone
                if (sqrt((ax - rakiety[l].RP_x) * (ax - rakiety[l].RP_x) + (ay - rakiety[l].RP_y) * (ay - rakiety[l].RP_y)) <= rakiety[l].RP_r + ar + TOL) {
                    if (!trafieni[l + 9 + RL_tarcze]) {
                        trafieni[l + 9 + RL_tarcze] = true;
                        a = a + 1;
                        if (S_rodzaj == 'l' && S_inteligencja) rakiety[l].RP_w = -1.0;
                        else if (realne) {
                            rakiety[l].RP_w = rakiety[l].RP_w - sila;
                        }
                    }
                }
            }
        }

        for (int l = 0; l < 8; l++) {//trafienia na SPR
            if (spr[l].S_akcja != 'z') {//Nie zniszczone
                if (spr[l].S_typ != 'p') {//NIE PLYTY
                    if (sqrt((ax - spr[l].S_x) * (ax - spr[l].S_x) + (ay - spr[l].S_y) * (ay - spr[l].S_y)) <= 15.0 + ar + TOL) {
                        if (!trafieni[l + 1]) {
                            trafieni[l + 1] = true;
                            a = a + 5;
                            if (realne) {
                                spr[l].S_w = spr[l].S_w - sila;
                            }
                        }
                    }
                }
                else {//PLYTY
                    if (sqrt((ax - spr[l].S_x) * (ax - spr[l].S_x) + (ay - spr[l].S_y) * (ay - spr[l].S_y)) <= PlyPancerzPro + ar + TOL) {
                        if (!trafieni[l + 1]) {
                            trafieni[l + 1] = true;
                            a = a + 5;
                            if (spr[l].S_rodzaj == 'p') trafieni[0] = true;//pancerz chroni korpus przed uszkodzeniami
                            if (realne) {
                                if (spr[l].S_rodzaj == 'p') {
                                    double redukcja = 0.0;//ustanawia, a nastepnie ustawia redukcje z dostepnych widelek
                                    redukcja = (double)(PlyPancerzMin + rand() % (PlyPancerzMax - PlyPancerzMin + 1));
                                    if (S_rodzaj == 'l') redukcja = redukcja / 5.0;//laser zadaje uszkodzenia co klatke, normalna redukcja bylaby niesprawiedliwa
                                    if ((sila - sila * spr[l].S_w / PlyPancerzHP) >= TOL) *uw = *uw - (sila - sila * spr[l].S_w / PlyPancerzHP);//zbroja chrni przed uszkodzeniami, ale tylko w stopniu zaleznym od jej stanu. Im bardziej uszkodzona, tym wiecej uszkodzen przepusci.;
                                    if (sila - redukcja >= TOL) spr[l].S_w = spr[l].S_w - (sila - redukcja); //jesli redukcja nie jest zbyt silna, zadaje uszkodzenia
                                }
                                else {
                                    spr[l].S_w = spr[l].S_w - sila;//uszkadza plyte
                                    *uw = *uw - sila;//zadaje dodatkowe uszkodzenia UFO (wrazliwy punkt);
                                }
                            }
                        }
                    }
                }
            }
        }
        if (sqrt((ax - ux) * (ax - ux) + (ay - uy) * (ay - uy)) <= UFOPro + ar + TOL) {//UFO
            if (!trafieni[0]) {//jesli nie trafil w plyte pancerza
                trafieni[0] = true;//nie powiela trafienia za przesuniecie
                a = a + 5;//oznacza traienie UFO
                if (realne) {
                    *uw = *uw - sila;//zadaje uszkodzenia UFO
                }
            }
        }
        return a;//zwraca trafienia
    }

    void ustaw_AtakRec() {//ustawia parametry prostokata ataku
        switch (S_rodzaj) {
        case 'l'://LASER - START
            if (S_typ == 'o') { //wieza celuje
                AtakRec = { (float)T_x + Atak_lufa.x, (float)T_y + Atak_lufa.y, (float)3, (float)zasieg };//prostokat ataku
                if (trafienia != -1) AtakKRRec = { (float)T_x + Atak_punkt_krytyczny.x, (float)T_y + Atak_punkt_krytyczny.y, (float)5, (float)5 };//prostokat konca wiazki
                else AtakKRRec = { (float)T_x + Atak_punkt_krytyczny.x, (float)T_y + Atak_punkt_krytyczny.y, (float)7, (float)7 };//prostokat konca wiazki
            }
            else {//wieza stacjonarna
                AtakRec = { (float)S_x + Atak_lufa.x, (float)S_y + Atak_lufa.y, (float)3, (float)zasieg };// -||-
                if (trafienia != -1) AtakKRRec = { (float)S_x + Atak_punkt_krytyczny.x, (float)S_y + Atak_punkt_krytyczny.y, (float)5, (float)5 };// -||-
                else AtakKRRec = { (float)S_x + Atak_punkt_krytyczny.x, (float)S_y + Atak_punkt_krytyczny.y, (float)7, (float)7 };// -||-
            }
            break;//LASER - KONIEC
        case '#'://REFLEKTOR - START
            if (S_typ == 'o') { //wieza celuje
                AtakRec = { (float)T_x + Atak_lufa.x, (float)T_y + Atak_lufa.y, (float)7.0, (float)140.0 };//prostokat swiatla
                //AtakKRRec = { (float)T_x + Atak_punkt_krytyczny.x, (float)T_y + Atak_punkt_krytyczny.y, (float)5, (float)5 };//prostokat dodatkowego poprawienia grafiki
            }
            else {//wieza stacjonarna
                AtakRec = { (float)S_x + Atak_lufa.x, (float)S_y + Atak_lufa.y, (float)7.0, (float)140.0 };// -||-
                //AtakKRRec = { (float)S_x + Atak_punkt_krytyczny.x, (float)S_y + Atak_punkt_krytyczny.y, (float)5, (float)5 };// -||-
            }
            break;//REFLEKTOR - KONIEC
        default:
            break;
        }
    }

};


void Klaw_aktualizuj(bool tab[]) {//Aktualizuje tablice faktu czy dany klawisz aktywacji nacisniety. Tablica wykorzystana przez sprzety do sprawdzenia czy komorka oznaczona jako zmienna klawisz -1 zawiera prawde.

    if (IsKeyDown('1')) tab[0] = true;//1
    else tab[0] = false;
    if (IsKeyDown('2')) tab[1] = true;//2
    else tab[1] = false;
    if (IsKeyDown('3')) tab[2] = true;//3
    else tab[2] = false;
    if (IsKeyDown('4')) tab[3] = true;//4
    else tab[3] = false;
    if (IsKeyDown('5')) tab[4] = true;//5
    else tab[4] = false;
}

Vector2 poz_linia(double R, double ux, double uy, double kat, double x, double y) {//PRAKTYCZNE wyznacza bardziej oddalony od P(ux,uy) punkt lezacy na tej samej prostej (wyznaczonej prze kat) w podanej odleglosci R
    //x,y - wspolrzedne punktu od ktorego odliczasz odleglosc do szukanego punktu
    //kat - kat wyznaczajacy prosta przechodzaca przez oba te punkty: (x,y) i szukany punkt
    double xpom = 0.0;
    double ypom = 0.0;
    if (!(abs(kat - 90.0) <= TOL) && !(abs(kat - 270.0) <= TOL)) {
        if (ux < x) xpom = cos(kat * pi / 180.0) * R;
        else xpom = cos(kat * pi / 180.0) * R;
        if (uy < y) ypom = sin(kat * pi / 180.0) * R;
        else ypom = sin(kat * pi / 180.0) * R;
    }
    else {
        xpom = 0.0;
        if (uy < y) ypom = R;
        else ypom = -R;
    }
    return { (float)xpom,(float)ypom };//zwraca wektor przesuniecia wzgledem O(x,y).

}



int policz_sprzet(char typ, SPR spr[8]) {//Funkcja licz¹ca liczebnosc typu sprzetu - przydatne do rezerwacji miejsca na dana amunicje na poczatku misji

    int q = 0;
    for (int i = 0; i < 8; i++) {
        if (spr[i].S_rodzaj == typ) q = q + 1;
    }
    return q;

}