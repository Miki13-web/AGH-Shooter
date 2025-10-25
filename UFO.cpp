#include "raylib.h"
#include <cstdlib>
#include <math.h>
#include <cstdbool>
#include <ctime>
#include "UFO.h"
#include "PLIKI.h"
int delay(int milliseconds) {
    clock_t goal = milliseconds + clock();
    while (goal > clock());
    return 1;
}
#define GAME_DATA ""
#define JG1 "Grafiki/"
#define JG2 "Grafiki/"
#define JGG "Grafiki/"
#define JGD "dzwiek/"
#define MB1 "Grafiki/"

#define slajdy 14

#define NUM_FRAMES  2

int main(void)
{
    struct fabula ufo_f;
    gracz gracz;
    std::fstream plik;
    initialize(&gracz);
    wczytaj_fabula(&ufo_f);
    double w_wynik = 0.0;

    const int screenWidth = 1280;
    const int screenHeight = 720;
    //srand(time(NULL));//slaby efekt

    InitWindow(OknoSzer, OknoWys, "Kosmiczna droga do zaliczenia!");//nazwa gry (tymczasowa)

    InitAudioDevice();

    Sound s_laser1 = LoadSound("C:/Users/jarom/OneDrive/Pulpit/UFO4/UFO4/d�wi�k/laser.mp3");
    Sound s_pusty = LoadSound("");

    Texture2D ufo = LoadTexture(GAME_DATA JGG "UFO-korpus2.png");//wczytanie grafik
    Texture2D menu = LoadTexture(GAME_DATA MB1 "menu.png");
    Texture2D tlo = LoadTexture(GAME_DATA JGG"Tlo.png");
    Texture2D pusty = LoadTexture(GAME_DATA JGG"SPR-pusty.png");
    Texture2D pusty1 = LoadTexture(GAME_DATA "pusty1.png");

    Texture2D sta_dzialo = LoadTexture(GAME_DATA JGG"SPR-DziAlo.png");
    Texture2D obr_dzialo = LoadTexture(GAME_DATA JGG"OBR-DziAlo.png");
    Texture2D pociski_ciezkie = LoadTexture(GAME_DATA JGG"AM-ciężkiepociski.png");

    Texture2D ply_energetyczna = LoadTexture(GAME_DATA JGG"GenEne1.png");
    Texture2D ply_pancerna = LoadTexture(GAME_DATA JGG"PanCer1.png");


    Texture2D sta_karabin = LoadTexture(GAME_DATA JGG"SPR-KarAbi.png");
    Texture2D obr_karabin = LoadTexture(GAME_DATA JGG"OBR-KarAbi.png");
    Texture2D pociski_lekkie = LoadTexture(GAME_DATA JGG"AM-lekkiepociski.png");

    Texture2D obr_laser = LoadTexture(GAME_DATA JGG"OBR-laser.png");
    Texture2D laser_wiazka = LoadTexture(GAME_DATA JGG"AM-laser.png");
    Texture2D laser_boom = LoadTexture(GAME_DATA JGG"AM-laser-boom.png");
    Texture2D sta_laser = LoadTexture(GAME_DATA JGG"SPR-laser.png");

    Texture2D obr_reflektor_off = LoadTexture(GAME_DATA JGG"OBR-reflektor-off.png");
    Texture2D obr_reflektor_on = LoadTexture(GAME_DATA JGG"OBR-reflektor.png");
    Texture2D sta_reflektor_off = LoadTexture(GAME_DATA JGG"SPR-reflektor-off.png");
    Texture2D sta_reflektor_on = LoadTexture(GAME_DATA JGG"SPR-reflektor.png");
    Texture2D swiatlo = LoadTexture(GAME_DATA JGG"AM-swiatlo2.png");

    Texture2D sta_tarcza_off = LoadTexture(GAME_DATA JGG"SPR-tarcza.png");
    Texture2D sta_tarcza_on = LoadTexture(GAME_DATA JGG"SPR-tarcza-aktywna.png");
    Texture2D tarcza = LoadTexture(GAME_DATA JGG"AM-tarcza.png");
    Texture2D tarcza_pkt = LoadTexture(GAME_DATA JGG"AM-tarcza(pkt).png");

    Texture2D sta_wrakiet_off = LoadTexture(GAME_DATA JGG"SPR-rakiety.png");
    Texture2D obr_wrakiet_off = LoadTexture(GAME_DATA JGG"OBR-rakiety.png");
    Texture2D sta_wrakiet_on = LoadTexture(GAME_DATA JGG"SPR-rakiety-wystrzal.png");
    Texture2D obr_wrakiet_on = LoadTexture(GAME_DATA JGG"OBR-rakiety-wystrzal.png");

    Texture2D obr_odrzut_off = LoadTexture(GAME_DATA JGG"OBR-odrzut-off.png");
    Texture2D obr_odrzut_on = LoadTexture(GAME_DATA JGG"OBR-odrzut-on.png");
    Texture2D sta_odrzut_off = LoadTexture(GAME_DATA JGG"SPR-odrzut-off.png");
    Texture2D sta_odrzut_on = LoadTexture(GAME_DATA JGG"SPR-odrzut-on.png");

    Texture2D ognik_ciemny = LoadTexture(GAME_DATA JGG"Ognik-czarny.png");
    Texture2D ognik_jasny = LoadTexture(GAME_DATA JGG"Ognik-biały.png");
    Texture2D ognik_zielony = LoadTexture(GAME_DATA JGG"Ognik-zielony.png");
    Texture2D ognik_zolty = LoadTexture(GAME_DATA JGG"Ognik-żółty.png");
    Texture2D ognik_niebieski = LoadTexture(GAME_DATA JGG"Ognik-niebieski.png");
    Texture2D ognik_czerwony = LoadTexture(GAME_DATA JGG"Ognik-czerwony.png");
    Texture2D pojazd_wiezyczka = LoadTexture(GAME_DATA JGG"Strzelec.png");
    Texture2D pojazd_pila = LoadTexture(GAME_DATA JGG"Pila2.png");

    Texture2D M_ruch = LoadTexture(GAME_DATA JG1"M-ruch.png");
    Texture2D M_w1 = LoadTexture(GAME_DATA JG1"M-w1.png");
    Texture2D M_w2 = LoadTexture(GAME_DATA JG1"M-w2.png");
    Texture2D M_w3 = LoadTexture(GAME_DATA JG1"M-w3.png");
    Texture2D M_w4 = LoadTexture(GAME_DATA JG1"M-w4.png");
    Texture2D M_w5 = LoadTexture(GAME_DATA JG1"M-w5.png");
    Texture2D M_w6 = LoadTexture(GAME_DATA JG1"M-w6.png");
    Texture2D M_w7 = LoadTexture(GAME_DATA JG1"M-w7.png");
    Texture2D M_w8 = LoadTexture(GAME_DATA JG1"M-w8.png");
    Texture2D M_w9 = LoadTexture(GAME_DATA JG1"M-w9.png");
    Texture2D M_w10 = LoadTexture(GAME_DATA JG1 "M-w10.png");

    Texture2D rakieta = LoadTexture(GAME_DATA JGG "AM-rakieta.png");
    Texture2D rakieta_ruch = LoadTexture(GAME_DATA JGG"AM-rakieta-lot.png");
    Texture2D R_w1 = LoadTexture(GAME_DATA JG2"R-w-1.png");
    Texture2D R_w2 = LoadTexture(GAME_DATA JG2"R-w-2.png");
    Texture2D R_w3 = LoadTexture(GAME_DATA JG2"R-w-3.png");
    Texture2D R_w4 = LoadTexture(GAME_DATA JG2"R-w-4.png");
    Texture2D R_w5 = LoadTexture(GAME_DATA JG2"R-w-5.png");
    Texture2D R_w6 = LoadTexture(GAME_DATA JG2"R-w-6.png");
    Texture2D R_w7 = LoadTexture(GAME_DATA JG2"R-w-7.png");
    Texture2D R_w8 = LoadTexture(GAME_DATA JG2"R-w-8.png");
    Texture2D R_w9 = LoadTexture(GAME_DATA JG2"R-w-9.png");
    Texture2D R_w10 = LoadTexture(GAME_DATA JG2"R-w-10.png");

    //======================================================
    // Przyciski i textury Menu
    //======================================================

    Texture2D graj_button = LoadTexture(GAME_DATA MB1"graj.png");
    Texture2D tworcy_button = LoadTexture(GAME_DATA MB1"tworcy.png");
    Texture2D opcje_button = LoadTexture(GAME_DATA MB1"opcje.png");
    Texture2D tablica_wyn_button = LoadTexture(GAME_DATA MB1"tablica_wyn.png");
    Texture2D wyjdz_button = LoadTexture(GAME_DATA MB1"wyjdz.png");
    Texture2D warsztat_button = LoadTexture(GAME_DATA MB1"warsztat.png");
    Texture2D poziomy_button = LoadTexture(GAME_DATA MB1"poziomy.png");
    Texture2D samouczek_button = LoadTexture(GAME_DATA MB1"samouczek.png");
    Texture2D tworcy_tlo = LoadTexture(GAME_DATA MB1"tworcy_tlo.png");
    Texture2D powrot_button = LoadTexture(GAME_DATA MB1"powrot.png");
    Texture2D pause_button = LoadTexture(GAME_DATA MB1"pause.png");
    Texture2D opcje_tlo = LoadTexture(GAME_DATA MB1"opcje_tlo.png");
    Texture2D hard_button = LoadTexture(GAME_DATA MB1"hard.png");
    Texture2D medium_button = LoadTexture(GAME_DATA MB1"medium.png");
    Texture2D easy_button = LoadTexture(GAME_DATA MB1"easy.png");
    Texture2D impos_button = LoadTexture(GAME_DATA MB1"impos.png");
    Texture2D s1_button = LoadTexture(GAME_DATA MB1"strz1.png");
    Texture2D s2_button = LoadTexture(GAME_DATA MB1"strz2.png");
    Texture2D pusty_button = LoadTexture(GAME_DATA "pusty.png");

    //Warsztat i przyciski, i rozne polozenia sprzetu
    Texture2D warsztat_tlo = LoadTexture(GAME_DATA MB1"warsztat_tlo.png");
    Texture2D dodaj_button = LoadTexture(GAME_DATA MB1"dodawanie.png");
    Texture2D dzi1 = LoadTexture(GAME_DATA MB1"dzi1.png");
    Texture2D dzi_o = LoadTexture(GAME_DATA MB1"dzi_o.png");
    Texture2D laser = LoadTexture(GAME_DATA MB1"laser.png");
    Texture2D laser_o = LoadTexture(GAME_DATA MB1"laser_o.png");
    Texture2D karab = LoadTexture(GAME_DATA MB1"karab.png");
    Texture2D karab_o = LoadTexture(GAME_DATA MB1"karab_o.png");
    Texture2D rakiet = LoadTexture(GAME_DATA MB1"rakiet.png");
    Texture2D rakiet_o = LoadTexture(GAME_DATA MB1"rakiet_o.png");
    Texture2D ref = LoadTexture(GAME_DATA MB1"ref.png");
    Texture2D ref_o = LoadTexture(GAME_DATA MB1"ref_o.png");
    Texture2D odrzut = LoadTexture(GAME_DATA MB1"odrzut.png");
    Texture2D odrzut_o = LoadTexture(GAME_DATA MB1"odrzut_o.png");
    Texture2D tarcz = LoadTexture(GAME_DATA MB1"tarcza.png");
    Texture2D plyt = LoadTexture(GAME_DATA MB1"plyt.png");
    Texture2D plyt_e = LoadTexture(GAME_DATA MB1"plyt_e.png");

    //przycisk powrot
    float frameHeightPowrot = (float)powrot_button.height / NUM_FRAMES;
    Rectangle sourceRecPowrot = { 0, 0, (float)powrot_button.width, frameHeightPowrot };
    Rectangle powrotBounds = { screenWidth / 2.0f - powrot_button.width / 2.0f, screenHeight / 1.08f - powrot_button.height / NUM_FRAMES / 2.0f, (float)powrot_button.width, frameHeightPowrot };

    //przyciski strzalki glosnosc
    float frameHeightS1 = (float)s1_button.height / NUM_FRAMES;
    Rectangle sourceRecS1 = { 0, 0, (float)s1_button.width, frameHeightS1 };
    Rectangle s1Bounds = { screenWidth / 2.0f - s1_button.width / 2.0f - 50.0, screenHeight / 2.8f - s1_button.height / NUM_FRAMES / 2.0f, (float)s1_button.width, frameHeightS1 };
    float frameHeightS2 = (float)s2_button.height / NUM_FRAMES;
    Rectangle sourceRecS2 = { 0, 0, (float)s2_button.width, frameHeightS2 };
    Rectangle s2Bounds = { screenWidth / 2.0f - s2_button.width / 2.0f + 50.0, screenHeight / 2.8f - s2_button.height / NUM_FRAMES / 2.0f, (float)s2_button.width, frameHeightS2 };

    //Pyciski poziomow trudnosci
    float frameHeighteasy = (float)easy_button.height / NUM_FRAMES;
    Rectangle sourceReceasy = { 0, 0, (float)easy_button.width, frameHeighteasy };
    Rectangle easyBounds = { screenWidth / 2.0f - easy_button.width / 2.0f - 450.0, screenHeight / 1.7f - easy_button.height / NUM_FRAMES / 2.0f + 5.0, (float)easy_button.width, frameHeighteasy };
    float frameHeightmedium = (float)medium_button.height / NUM_FRAMES;
    Rectangle sourceRecmedium = { 0, 0, (float)medium_button.width, frameHeightmedium };
    Rectangle mediumBounds = { screenWidth / 2.0f - medium_button.width / 2.0f - 150.0, screenHeight / 1.7f - medium_button.height / NUM_FRAMES / 2.0f, (float)medium_button.width, frameHeightmedium };
    float frameHeighthard = (float)hard_button.height / NUM_FRAMES;
    Rectangle sourceRechard = { 0, 0, (float)hard_button.width, frameHeighthard };
    Rectangle hardBounds = { screenWidth / 2.0f - hard_button.width / 2.0f + 150.0, screenHeight / 1.7f - hard_button.height / NUM_FRAMES / 2.0f, (float)hard_button.width, frameHeighthard };
    float frameHeightimpos = (float)impos_button.height / NUM_FRAMES;
    Rectangle sourceRecimpos = { 0, 0, (float)impos_button.width, frameHeightimpos };
    Rectangle imposBounds = { screenWidth / 2.0f - impos_button.width / 2.0f + 450.0, screenHeight / 1.7f - impos_button.height / NUM_FRAMES / 2.0f + 10.0, (float)impos_button.width, frameHeightimpos };

    //przycisk pausa
    float frameHeightPause = (float)pause_button.height / NUM_FRAMES;
    Rectangle sourceRecPause = { 0, 0, (float)pause_button.width, frameHeightPause };
    Rectangle pauseBounds = { screenWidth / 25.0f - pause_button.width / 2.0f, screenHeight / 10.0f - pause_button.height / NUM_FRAMES / 2.0f, (float)pause_button.width, frameHeightPause };

    //pusty
    float frameHeightPusty = (float)pusty_button.height / NUM_FRAMES;
    Rectangle sourceRecPusty = { 0, 0, (float)pusty_button.width, frameHeightPusty };
    Rectangle pustyBounds = { screenWidth / 2.0f - pusty_button.width / 2.0f - 200.0, screenHeight / 1.08f - pusty_button.height / NUM_FRAMES / 2.0f, (float)pusty_button.width, frameHeightPusty };

    //dodawanie w warsztacie prawa strona
    float frameHeightDodaj = (float)dodaj_button.height / NUM_FRAMES;
    Rectangle sourceRecDodaj = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodajBounds = { screenWidth / 1.03f - dodaj_button.width / 2.0f, screenHeight / 8.8f - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle sourceRecDodaj1 = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodaj1Bounds = { screenWidth / 1.03f - dodaj_button.width / 2.0f, screenHeight / 4.8f - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle sourceRecDodaj2 = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodaj2Bounds = { screenWidth / 1.03f - dodaj_button.width / 2.0f, screenHeight / 3.4f - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle sourceRecDodaj3 = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodaj3Bounds = { screenWidth / 1.03f - dodaj_button.width / 2.0f, screenHeight / 2.5f - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle sourceRecDodaj4 = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodaj4Bounds = { screenWidth / 1.03f - dodaj_button.width / 2.0f, screenHeight / 2.0f - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle sourceRecDodaj5 = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodaj5Bounds = { screenWidth / 1.03f - dodaj_button.width / 2.0f, screenHeight / 1.65f - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle sourceRecDodaj6 = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodaj6Bounds = { screenWidth / 1.03f - dodaj_button.width / 2.0f, screenHeight / 1.45f - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle sourceRecDodaj7 = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodaj7Bounds = { screenWidth / 1.03f - dodaj_button.width / 2.0f, screenHeight / 1.3f - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle sourceRecDodaj8 = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodaj8Bounds = { screenWidth / 1.03f - dodaj_button.width / 2.0f, screenHeight / 1.18f - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle sourceRecDodaj9 = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodaj9Bounds = { screenWidth / 1.03f - dodaj_button.width / 2.0f, screenHeight / 1.05f - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };

    //lewa strona
    Rectangle sourceRecDodajL = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodajLBounds = { screenWidth / 5.0f - dodaj_button.width / 2.0f, screenHeight / 7.0f - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle sourceRecDodajL1 = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodajL1Bounds = { screenWidth / 5.0f - dodaj_button.width / 2.0f, screenHeight / 4.2f - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle sourceRecDodajL2 = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodajL2Bounds = { screenWidth / 5.0f - dodaj_button.width / 2.0f, screenHeight / 2.8f - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle sourceRecDodajL3 = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodajL3Bounds = { screenWidth / 5.0f - dodaj_button.width / 2.0f, screenHeight / 2.2f - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle sourceRecDodajL4 = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodajL4Bounds = { screenWidth / 5.0f - dodaj_button.width / 2.0f, screenHeight / 1.7f - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle sourceRecDodajL5 = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodajL5Bounds = { screenWidth / 4.4f - dodaj_button.width / 2.0f, screenHeight / 1.316f - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle sourceRecDodajL6 = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodajL6Bounds = { screenWidth / 4.4f - dodaj_button.width / 2.0f, screenHeight / 1.2f - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle sourceRecDodajL7 = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodajL7Bounds = { screenWidth / 4.4f - dodaj_button.width / 2.0f, screenHeight / 1.12f - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle sourceRecDodajL8 = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodajL8Bounds = { screenWidth / 4.4f - dodaj_button.width / 2.0f, screenHeight / 1.05f - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };

    Rectangle sourceRecDodajAM = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodajAMBounds = { screenWidth / 3.0f - dodaj_button.width / 2.0f + 30.0, screenHeight / 2.0f - 30.0 - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle sourceRecDodajAM1 = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodajAM1Bounds = { screenWidth / 3.0f - dodaj_button.width / 2.0f + 30.0, screenHeight / 2.0f + 10 - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle sourceRecDodajAM2 = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodajAM2Bounds = { screenWidth / 3.0f - dodaj_button.width / 2.0f + 30.0, screenHeight / 2.0f + 52.0 - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle sourceRecDodajAM3 = { 0, 0, (float)dodaj_button.width, frameHeightDodaj };
    Rectangle dodajAM3Bounds = { screenWidth / 3.0f - dodaj_button.width / 2.0f + 30.0, screenHeight / 2.0f + 93.0 - dodaj_button.height / NUM_FRAMES / 2.0f, (float)dodaj_button.width, frameHeightDodaj };

    //Jaromir
    void DODAJ_STRZELEC(char bron, char inteligencja, double X, double Y, char charakter, char trudnosc, SPR strzelcy_spr[], Strzelec strzelcy[], int RL_strzelcy);//protorypy
    void DODAJ_MYSLIWIEC(char bron1, bool IQ1, char bron2, bool IQ2, char bron3, bool IQ3, double X, double Y, char charakter, char trudnosc, SPR mysliwce_spr[], Mysliwiec mysliwce[], int RL_mysliwce);
    void DODAJ_OGNIK(double X, double Y, char charakter, char kolor, char trudnosc, Ognik ogniki[], int RL_ogniki);
    int INS_prez = 0;//do switch prezentacji
    int POZIOM = 1;
    double droga = 0.0;
    bool rozgrywka;

    class przycisk {
    public:
        Rectangle DeRec = { 0,0,0,0 };
        int nr = 0;
        int kl = 0;
        bool dot = false;

        void P_inicjuj(int i) {
            nr = i;
            switch (i) {
            case 0://przycisk inteligencja - warsztat.
                DeRec = { OknoSzer / 5.0 * 3.0 + 150.0, OknoWys / 5.0 * 4.0 + 50.0, 50.0, 50.0 };
                break;
            case 1://przycisk klawisz - warsztat.
                DeRec = { OknoSzer / 5.0 * 3.0 - 75.0 + 150.0, OknoWys / 5.0 * 4.0 + 50.0, 50.0, 50.0 };
                break;
            case 2://przycisk prez + 1.
                DeRec = { OknoSzer / 2.0 + 300.0, OknoWys / 5.0 * 4.0, 300.0, 50.0 };
                break;
            case 3://przycisk prez - 1.
                DeRec = { OknoSzer / 2.0 - 600.0, OknoWys / 5.0 * 4.0, 300.0, 50.0 };
                break;
            case 4://przycisk prez - otworz.
                DeRec = { OknoSzer / 2.0 - 150.0 + 40.0, OknoWys / 5.0 * 4.0 + 15.0, 210.0 , 20.0 };
                break;
            case 5://poziom 1
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14://poziom 10
                DeRec = { OknoSzer / 2.0 - 400.0, (float)(OknoWys / 5.0 + (double)((nr - 4) * 36)) , 110.0 , 24.0 };
                break;
            case 15://Graj
                DeRec = { OknoSzer / 2.0 + 300.0, OknoWys / 5.0 * 4.0, 210.0, 50.0 };
                break;
            default:
                break;
            }
        }

        void P_aktualizuj(char sys[], int i, SPR spr[], int* kasa) {
            if (CheckCollisionPointRec(GetMousePosition(), DeRec)) {
                dot = true;
                if (kl == 0 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                {
                    kl = 20;
                    switch (nr) {
                    case 0://przycisk inteligencja - warsztat
                        if ((spr[i].S_rodzaj == 'r' || spr[i].S_rodzaj == 'l') && (sys[0] == 'i' || sys[1] == 'i')) {
                            if (!spr[i].S_inteligencja) {
                                if (spr[i].S_rodzaj == 'r' && (*kasa) >= 1250) {
                                    (*kasa) = (*kasa) - 1250;
                                    spr[i].S_inteligencja = !spr[i].S_inteligencja;
                                }
                                else if (spr[i].S_rodzaj == 'l' && (*kasa) >= 750) {
                                    (*kasa) = (*kasa) - 750;
                                    spr[i].S_inteligencja = !spr[i].S_inteligencja;
                                }
                            }
                            else {
                                if (spr[i].S_rodzaj == 'r') {
                                    (*kasa) = (*kasa) + 1250;
                                }
                                else if (spr[i].S_rodzaj == 'l') {
                                    (*kasa) = (*kasa) + 750;
                                }
                                spr[i].S_inteligencja = !spr[i].S_inteligencja;
                            }
                        }
                        break;
                    case 1://przycisk klawisz - warsztat
                        if (!(spr[i].S_typ == 'p' || (spr[i].S_rodzaj == 'l' && spr[i].S_inteligencja))) {
                            if (spr[i].klawisz == '5') spr[i].klawisz = '1';
                            else spr[i].klawisz = spr[i].klawisz + 1;
                        }
                        break;
                    default:
                        break;
                    }
                }
            }
            else dot = false;
            if (kl > 0) kl = kl - 1;
        }


        void P_aktualizuj2(int* i) {
            if (CheckCollisionPointRec(GetMousePosition(), DeRec)) {
                dot = true;
                if (kl == 0 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                {
                    kl = 20;
                    switch (nr) {
                    case 2://prez + 1
                        if ((*i) < slajdy) {
                            (*i) = (*i) + 1;
                        }
                        break;
                    case 3://prez - 1
                        if ((*i) > 0) {
                            (*i) = (*i) - 1;
                        }
                        break;
                    case 4://prez - otworz
                        system(GAME_DATA "Prezentacja_gry.pptx");
                        break;
                    default:
                        break;
                    }
                }
            }
            else dot = false;
            if (kl > 0) kl = kl - 1;
        }

        void P_aktualizuj3(int* poziom) {
            if (CheckCollisionPointRec(GetMousePosition(), DeRec)) {
                dot = true;
                if (kl == 0 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                {
                    kl = 20;
                    if (nr > 4 && nr < 15) {//widelki przyciskow z poziomami

                        (*poziom) = nr - 4;//ustawia POZIOM na okreslony poziom

                    }

                }
            }
            else dot = false;
            if (kl > 0) kl = kl - 1;
        }

        void P_aktualizuj4(bool* BTN, bool* NAC) {//Graj - poziomy
            if (CheckCollisionPointRec(GetMousePosition(), DeRec)) {
                dot = true;
                if (kl == 0 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                {
                    kl = 20;
                    if (nr == 15) {//widelki przyciskow z poziomami

                        (*BTN) = true;
                        *NAC = 1;

                    }

                }
            }
            else dot = false;
            if (kl > 0) kl = kl - 1;
        }


    };

    przycisk JG_P[16];//10 od poziomow + 1 GRaj, 5 od moich
    for (int i = 0; i < 16; i++) {
        JG_P[i].P_inicjuj(i);
    }
    //koniec pracy JG

    //przyciski menu
    float frameHeight = (float)graj_button.height / NUM_FRAMES;
    Rectangle sourceRec = { 0, 0, (float)graj_button.width, frameHeight };
    Rectangle btnBounds = { screenWidth / 2.0f - graj_button.width / 2.0f, screenHeight / 1.18f - graj_button.height / NUM_FRAMES / 2.0f, (float)graj_button.width, frameHeight };
    float frameHeight1 = (float)opcje_button.height / NUM_FRAMES;
    Rectangle sourceRec1 = { 0, 0, (float)opcje_button.width, frameHeight1 };
    Rectangle btnBounds1 = { screenWidth / 2.0f - opcje_button.width / 2.0f, screenHeight / 1.8f - opcje_button.height / NUM_FRAMES / 2.0f, (float)opcje_button.width, frameHeight1 };
    float frameHeight2 = (float)tworcy_button.height / NUM_FRAMES;
    Rectangle sourceRec2 = { 0, 0, (float)tworcy_button.width, frameHeight2 };
    Rectangle btnBounds2 = { screenWidth / 2.0f - tworcy_button.width / 2.0f, screenHeight / 1.6f - tworcy_button.height / NUM_FRAMES / 2.0f, (float)tworcy_button.width, frameHeight2 };
    float frameHeight3 = (float)poziomy_button.height / NUM_FRAMES;
    Rectangle sourceRec3 = { 0, 0, (float)poziomy_button.width, frameHeight3 };
    Rectangle btnBounds3 = { screenWidth / 2.0f - poziomy_button.width / 2.0f, screenHeight / 2.09f - poziomy_button.height / NUM_FRAMES / 2.0f, (float)poziomy_button.width, frameHeight3 };
    float frameHeight4 = (float)samouczek_button.height / NUM_FRAMES;
    Rectangle sourceRec4 = { 0, 0, (float)samouczek_button.width, frameHeight4 };
    Rectangle btnBounds4 = { screenWidth / 2.0f - samouczek_button.width / 2.0f, screenHeight / 3.0f - samouczek_button.height / NUM_FRAMES / 2.0f, (float)samouczek_button.width, frameHeight4 };
    float frameHeight5 = (float)wyjdz_button.height / NUM_FRAMES;
    Rectangle sourceRec5 = { 0, 0, (float)wyjdz_button.width, frameHeight5 };
    Rectangle btnBounds5 = { screenWidth / 2.0f - wyjdz_button.width / 2.0f, screenHeight / 1.3f - wyjdz_button.height / NUM_FRAMES / 2.0f, (float)wyjdz_button.width, frameHeight5 };
    float frameHeight6 = (float)tablica_wyn_button.height / NUM_FRAMES;
    Rectangle sourceRec6 = { 0, 0, (float)tablica_wyn_button.width, frameHeight6 };
    Rectangle btnBounds6 = { screenWidth / 2.0f - tablica_wyn_button.width / 2.0f, screenHeight / 1.45f - tablica_wyn_button.height / NUM_FRAMES / 2.0f, (float)tablica_wyn_button.width, frameHeight6 };
    float frameHeight7 = (float)warsztat_button.height / NUM_FRAMES;
    Rectangle sourceRec7 = { 0, 0, (float)warsztat_button.width, frameHeight7 };
    Rectangle btnBounds7 = { screenWidth / 2.0f - warsztat_button.width / 2.0f, screenHeight / 2.5f - warsztat_button.height / NUM_FRAMES / 2.0f, (float)warsztat_button.width, frameHeight7 };

    //Stan przyciskow do menu
    int btnState = 0;               // Button state: 0-NORMAL, 1-MOUSE_HOVER, 2-PRESSED
    bool btnAction = false;
    int btnState1 = 0;
    bool btnAction1 = false;
    int btnState2 = 0;
    bool btnAction2 = false;
    int btnState3 = 0;
    bool btnAction3 = false;
    int btnState4 = 0;
    bool btnAction4 = false;
    int btnState5 = 0;
    bool btnAction5 = false;
    int btnState6 = 0;
    bool btnAction6 = false;
    int btnState7 = 0;
    bool btnAction7 = false;

    // powrot
    int powrotState = 0;
    bool powrotAction = false;

    int s1State = 0;
    bool s1Action = false;
    int s2State = 0;
    bool s2Action = false;

    int easyState = 0;
    bool easyAction = false;
    int mediumState = 0;
    bool mediumAction = false;
    int hardState = 0;
    bool hardAction = false;
    int imposState = 0;
    bool imposAction = false;

    //pausa
    int pauseState = 0;
    bool pauseAction = false;
    bool pausa = 0;

    //pusty
    int pustyState = 0;
    bool pustyAction = false;

    //Przyciski dodawania do warsztatu
    int dodajState = 0;
    bool dodajAction = false;
    int dodaj1State = 0;
    bool dodaj1Action = false;
    int dodaj2State = 0;
    bool dodaj2Action = false;
    int dodaj3State = 0;
    bool dodaj3Action = false;
    int dodaj4State = 0;
    bool dodaj4Action = false;
    int dodaj5State = 0;
    bool dodaj5Action = false;
    int dodaj6State = 0;
    bool dodaj6Action = false;
    int dodaj7State = 0;
    bool dodaj7Action = false;
    int dodaj8State = 0;
    bool dodaj8Action = false;
    int dodaj9State = 0;
    bool dodaj9Action = false;

    //lewa strona
    int dodajLState = 0;
    bool dodajLAction = false;
    int dodajL1State = 0;
    bool dodajL1Action = false;
    int dodajL2State = 0;
    bool dodajL2Action = false;
    int dodajL3State = 0;
    bool dodajL3Action = false;
    int dodajL4State = 0;
    bool dodajL4Action = false;
    int dodajL5State = 0;
    bool dodajL5Action = false;
    int dodajL6State = 0;
    bool dodajL6Action = false;
    int dodajL7State = 0;
    bool dodajL7Action = false;
    int dodajL8State = 0;
    bool dodajL8Action = false;
    int dodajAMState = 0;
    bool dodajAMAction = false;
    int dodajAM1State = 0;
    bool dodajAM1Action = false;
    int dodajAM2State = 0;
    bool dodajAM2Action = false;
    int dodajAM3State = 0;
    bool dodajAM3Action = false;

    Vector2 mousePoint = { 0.0f, 0.0f };

    //=======================================================================
    //       Koniec przyciskow
    //=======================================================================


    char Usys[2] = { '0','0' };//systemy, na razie testowo. Do testu stabilizatora trzeba wpisac 's' w przynajmniej 1 okienku
    bool Klaw[5] = { false };//przypis klawiszy do sprzetu
    int Strzelcy_maks = 4;//limit przeciwnikow na danym poziomie
    int Ogniki_maks = 100;//limit przeciwnikow na danym poziomie
    int Mysliwce_maks = 3;//limit przeciwnikow na danym poziomie






    UFO UFO = { 0 };//tablice obiektow
    SPR spr[8];
    //Strzelec *strzelcy = new Strzelec[Strzelcy_maks];//tworzy tablice strzelajacych wrogow
    //Mysliwiec* mysliwce = new Mysliwiec[Mysliwce_maks];//tworzy tablice strzelajacych wrogow
    //Ognik* ogniki = new Ognik[Ogniki_maks];//tworzy tablice wrogow walczacych w zwarciu
    //SPR* strzelcy_spr = new SPR[Strzelcy_maks];//tworzy tablice broni strzelajacych wrogow
    //SPR* mysliwce_spr = new SPR[3*Mysliwce_maks];//tworzy tablice broni mysliwcow
    //bool* strzelcy_ster = new bool[Strzelcy_maks];//tworzy tablice sterowania wrogow strzelajacyxh
    //bool* mysliwce_ster = new bool[3*Mysliwce_maks];//tworzy tablice sterowania mysliwcow
    //for (int i = 0; i < Strzelcy_maks; i++) {
    //    strzelcy_ster[i] = false;
  /*  }*/

    // Defaultowy ufo bronie i amunicja
    UFO.U_lek_pociski = 0;//dane do testow, w grze beda pochodzic z ustawien z warsztatu
    UFO.U_cie_pociski = 0;
    UFO.U_rakiety = 0;
    UFO.U_akumulatory = 0;
    for (int i = 0; i < 8; i++) {
        spr[i].S_typ = 'p';
        spr[i].S_rodzaj = '0';
        spr[i].klawisz = '1';
        spr[i].S_inteligencja = false;
        spr[i].S_inicjuj(false);
    }
    //for (int i = 0; i < 2; i++) {
    //    spr[4 * i+2].S_typ = 'o';
    ////    spr[4 * i+2].S_rodzaj = 'd';
    ////    spr[4 * i + 2].klawisz = '1';
    ////    //spr[4 * i + 2].S_inteligencja = true;
    ////    spr[4 * i+2].S_inicjuj(false);
    ////}

    //spr[2].S_typ = 'd';
    //spr[2].S_rodzaj = 'k';
    //spr[2].klawisz = '1';
    ////spr[2].S_inteligencja = true;
    //spr[2].S_inicjuj(false);

    //spr[6].S_typ = 'p';
    //spr[6].S_rodzaj = 'p';
    //spr[6].klawisz = '4';
    ////spr[2].S_inteligencja = true;
    //spr[6].S_inicjuj(false);


    //for (int i = 0; i < 4; i++) {
    //    spr[2 * i + 1].S_typ = 'p';
    //    spr[2 * i + 1].S_rodzaj = 'e';
    //    spr[2 * i + 1].klawisz = '3';
    //    spr[2 * i + 1].S_inicjuj(false);


    //    /*spr[2 * i+1].S_typ = 'p';
    //    spr[2 * i+1].S_rodzaj = 'e';
    //    spr[2 * i+1].S_x = 0.0;
    //    spr[2 * i+1].S_y = 0.0;
    //    spr[2 * i+1].S_m = 5;
    //    spr[2 * i+1].S_k = 0;
    //    spr[2 * i+1].S_akcja = '0';
    //    spr[2 * i+1].S_w = 100;
    //    spr[2 * i+1].T_k = 0;*/
    //}//koniec danych testowych


    /*int mysliwce_tarcze = 5 * Mysliwce_maks;
    Tarcza* M_tarcze = new Tarcza[mysliwce_tarcze];
    CiezkiPocisk* M_cie_poc = new CiezkiPocisk[3 * Mysliwce_maks];
    LekkiPocisk* M_lek_poc = new LekkiPocisk[12 * 3 * Mysliwce_maks];
    Rakieta* W_rak_poc = new Rakieta[6 * Mysliwce_maks + 2 * Strzelcy_maks];

    CiezkiPocisk* WS_cie_poc = new CiezkiPocisk[Strzelcy_maks];
    LekkiPocisk* WS_lek_poc = new LekkiPocisk[12 * Strzelcy_maks];*/

    //glosnosc poczatkowa
    SetMasterVolume(0.5);
    float volume = 0.5;

    // poczatkowa trudnosc
    mediumAction = true;
    mediumState = 1;
    char trudnosc = 'n';
    int budzet = 15000;

menugoing:

    UFO.U_ladunek = 0;
    UFO.U_ladownosc = 1000;

    //=============================================================================================
    //// Glowne Menu
    //==============================================================================================
    //==============================================================================================
    btnAction = false;
    bool nacisniety = 0;
    while (nacisniety == 0 && !WindowShouldClose())
    {
        mousePoint = GetMousePosition();
        if (btnAction) nacisniety = 1;//JG - poziomy - przejscie do gry
        else btnAction = false;
        btnAction1 = false;
        btnAction2 = false;
        btnAction3 = false;
        btnAction4 = false;
        btnAction5 = false;
        btnAction6 = false;
        btnAction7 = false;

        // Sprawdzanie kolizji z poszczegoolnymi przyciskami menu
        //graj
        if (CheckCollisionPointRec(mousePoint, btnBounds))
        {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) btnState = 2;
            else btnState = 1;

            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
            {
                btnAction = true;
                nacisniety = 1;
            }
        }
        else btnState = 0;
        //opcje
        if (CheckCollisionPointRec(mousePoint, btnBounds1))
        {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) btnState1 = 2;
            else btnState1 = 1;

            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
            {
                btnAction1 = true;
                nacisniety = 1;
            }
        }
        else btnState1 = 0;
        //tworcy
        if (CheckCollisionPointRec(mousePoint, btnBounds2))
        {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) btnState2 = 2;
            else btnState2 = 1;

            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
            {
                btnAction2 = true;
                nacisniety = 1;
            }
        }
        else btnState2 = 0;
        //poziomy
        if (CheckCollisionPointRec(mousePoint, btnBounds3))
        {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) btnState3 = 2;
            else btnState3 = 1;

            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
            {
                btnAction3 = true;
                nacisniety = 1;
            }
        }
        else btnState3 = 0;
        //samouczek
        if (CheckCollisionPointRec(mousePoint, btnBounds4))
        {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) btnState4 = 2;
            else btnState4 = 1;

            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
            {
                btnAction4 = true;
                nacisniety = 1;
            }
        }
        else btnState4 = 0;
        //wyjdz
        if (CheckCollisionPointRec(mousePoint, btnBounds5))
        {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) btnState5 = 2;
            else btnState5 = 1;

            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
            {
                btnAction5 = true;
                nacisniety = 1;
            }
        }
        else btnState5 = 0;
        //tab_wyn
        if (CheckCollisionPointRec(mousePoint, btnBounds6))
        {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) btnState6 = 2;
            else btnState6 = 1;

            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
            {
                btnAction6 = true;
                nacisniety = 1;
            }
        }
        else btnState6 = 0;

        //warsztat
        if (CheckCollisionPointRec(mousePoint, btnBounds7))
        {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) btnState7 = 2;
            else btnState7 = 1;

            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
            {
                btnAction7 = true;
                nacisniety = 1;
            }
        }
        else btnState7 = 0;

        sourceRec.y = btnState * frameHeight;
        sourceRec1.y = btnState1 * frameHeight1;
        sourceRec2.y = btnState2 * frameHeight2;
        sourceRec3.y = btnState3 * frameHeight3;
        sourceRec4.y = btnState4 * frameHeight4;
        sourceRec5.y = btnState5 * frameHeight5;
        sourceRec6.y = btnState6 * frameHeight6;
        sourceRec7.y = btnState7 * frameHeight7;

        BeginDrawing();//rysowanie

        ClearBackground(RAYWHITE);
        DrawTexture(menu, 0, 0, WHITE);//menu
        DrawTextureRec(graj_button, sourceRec, { btnBounds.x, btnBounds.y }, WHITE);
        DrawTextureRec(opcje_button, sourceRec1, { btnBounds1.x, btnBounds1.y }, WHITE);
        DrawTextureRec(tworcy_button, sourceRec2, { btnBounds2.x, btnBounds2.y }, WHITE);
        DrawTextureRec(poziomy_button, sourceRec3, { btnBounds3.x, btnBounds3.y }, WHITE);
        DrawTextureRec(samouczek_button, sourceRec4, { btnBounds4.x, btnBounds4.y }, WHITE);
        DrawTextureRec(wyjdz_button, sourceRec5, { btnBounds5.x, btnBounds5.y }, WHITE);
        DrawTextureRec(tablica_wyn_button, sourceRec6, { btnBounds6.x, btnBounds6.y }, WHITE);
        DrawTextureRec(warsztat_button, sourceRec7, { btnBounds7.x, btnBounds7.y }, WHITE);

        EndDrawing();

        //tworcy
        if (btnAction2)
        {
            while (!WindowShouldClose() && nacisniety == 1)
            {
                powrotAction = false;
                mousePoint = GetMousePosition();
                if (CheckCollisionPointRec(mousePoint, powrotBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) powrotState = 2;
                    else powrotState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        powrotAction = true;
                        nacisniety = 0;
                    }
                }
                else powrotState = 0;

                sourceRecPowrot.y = powrotState * frameHeightPowrot;

                BeginDrawing();//rysowanie
                ClearBackground(RAYWHITE);
                DrawTexture(tworcy_tlo, 0, 0, WHITE);
                DrawTextureRec(powrot_button, sourceRecPowrot, { powrotBounds.x, powrotBounds.y }, WHITE);
                EndDrawing();

            }
            btnAction2 = false;
        }
        //samouczek
        if (btnAction4)
        {
            INS_prez = 0;
            while (!WindowShouldClose() && nacisniety == 1)
            {
                powrotAction = false;
                mousePoint = GetMousePosition();
                if (CheckCollisionPointRec(mousePoint, powrotBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) powrotState = 2;
                    else powrotState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        powrotAction = true;
                        nacisniety = 0;
                    }
                }
                else powrotState = 0;

                //JG>
                for (int i = 2; i < 5; i++) {
                    JG_P[i].P_aktualizuj2(&INS_prez);
                }

                sourceRecPowrot.y = powrotState * frameHeightPowrot;

                BeginDrawing();//rysowanie
                ClearBackground(RAYWHITE);
                DrawTexture(tlo, 0, 0, WHITE);
                DrawTextureRec(powrot_button, sourceRecPowrot, { powrotBounds.x, powrotBounds.y }, WHITE);

                for (int i = 2; i < 5; i++) {
                    switch (i) {
                    case 2:
                        if (INS_prez == slajdy) {
                            DrawText("Nastepny >", JG_P[i].DeRec.x, JG_P[i].DeRec.y, 50, DARKGRAY);
                        }
                        else {
                            if (JG_P[i].dot) {
                                DrawText("Nastepny >", JG_P[i].DeRec.x, JG_P[i].DeRec.y, 50, GREEN);
                            }
                            else {
                                DrawText("Nastepny >", JG_P[i].DeRec.x, JG_P[i].DeRec.y, 50, WHITE);
                            }
                        }
                        break;
                    case 3:
                        if (INS_prez == 0) {
                            DrawText("Poprzedni <", JG_P[i].DeRec.x, JG_P[i].DeRec.y, 50, DARKGRAY);
                        }
                        else {
                            if (JG_P[i].dot) {
                                DrawText("Poprzedni <", JG_P[i].DeRec.x, JG_P[i].DeRec.y, 50, GREEN);
                            }
                            else {
                                DrawText("Poprzedni <", JG_P[i].DeRec.x, JG_P[i].DeRec.y, 50, WHITE);
                            }
                        }
                        break;
                    case 4:
                        if (JG_P[i].kl > 0) {
                            DrawText("Otworz prezentacje", JG_P[i].DeRec.x, JG_P[i].DeRec.y, 20, DARKGREEN);
                        }
                        else {
                            if (JG_P[i].dot) {
                                DrawText("Otworz prezentacje", JG_P[i].DeRec.x, JG_P[i].DeRec.y, 20, GREEN);
                            }
                            else {
                                DrawText("Otworz prezentacje", JG_P[i].DeRec.x, JG_P[i].DeRec.y, 20, WHITE);
                            }
                        }
                        break;
                    default:
                        break;
                    }
                }
                DrawText(TextFormat("Strona: %d", INS_prez + 1), 30.0, 30.0, 40.0, WHITE);//numer slajdu

                switch (INS_prez) {//RYSUJE INSTRUKCJE (ODPOWIEDNIA STRONA)
                case 0://1
                    DrawText("Witaj w grze \"Kosmiczna droga do zaliczenia\"!", OknoSzer / 2.0 - 400.0, 95.0, 35.0, WHITE);
                    DrawText("W niniejszej instrukcji zapoznam Cie z podstawami rozgrywki.", OknoSzer / 2.0 - 300.0, 175.0, 20.0, WHITE);
                    DrawText("Jesli chcesz dowiedziec sie wiecej na temat nawigacji, menu i innych zagadnien", OknoSzer / 2.0 - 390.0, 200.0, 20.0, WHITE);
                    DrawText("zwiazanych z gra, wybierz \"Otworz prezentacje\".", OknoSzer / 2.0 - 270.0, 225.0, 20.0, WHITE);

                    DrawText("Celem gry jest zrealizowanie tajemniczej misji, zleconej przez obca cywilizacje.", OknoSzer / 2.0 - 390.0, 275.0, 20.0, WHITE);
                    DrawText("By moc tego dokonac, bedziesz musial/musiala odwiedzic 10 miejsc, unikajac po drodze wszelkich zagrozen.", OknoSzer / 2.0 - 570.0, 300.0, 20.0, WHITE);
                    DrawText("Na szczescie mozesz liczyc na bogaty wybor gadzetow i uzbrojenia, ktore Ci w tym pomoga.", OknoSzer / 2.0 - 480.0, 325.0, 20.0, WHITE);
                    DrawText("Znajdziesz je wszystkie w warsztacie.", OknoSzer / 2.0 - 200.0, 350.0, 20.0, WHITE);

                    DrawText("Teraz sprobuje Ci przyblizyc dzialanie kazdego z nich.", OknoSzer / 2.0 - 280.0, 400.0, 20.0, WHITE);
                    DrawText("Natomiast sposob nawigacji w warsztacie mozesz znalezc w prezentacji.", OknoSzer / 2.0 - 360.0, 425.0, 20.0, WHITE);
                    DrawText("Zacznijmy wiec!", OknoSzer / 2.0 - 120.0, 470.0, 30.0, WHITE);
                    break;

                case 1://2
                    DrawText("Sterowanie", OknoSzer / 2.0 - 100.0, 95.0, 35.0, WHITE);
                    DrawText("Zanim jednak zaczniemy omawianie sprzetu, omowmy sobie sterowanie Twoim UFO. Wbrew pozorom", OknoSzer / 2.0 - 495.0, 175.0, 20.0, WHITE);
                    DrawText("nie jest to zadanie latwe i wielu poczatkujacych pilotow rozbilo sie juz na skalach kosmicznych...", OknoSzer / 2.0 - 497.0, 200.0, 20.0, WHITE);

                    DrawText("Do sterowania UFO sluza nastepujace klawisze:", OknoSzer / 2.0 - 600.0, 250.0, 20.0, WHITE);
                    DrawText("Q - zmniejsza predkosc pojazdu.", OknoSzer / 2.0 - 600.0, 275.0, 20.0, WHITE);
                    DrawText("E - zwieksza predkosc pojazdu.", OknoSzer / 2.0 - 600.0, 300.0, 20.0, WHITE);
                    DrawText("W - blokuje ruch. Do czasu ponownego wcisniecia na ruch UFO moga miec wplyw jedynie odrzuty.", OknoSzer / 2.0 - 600.0, 325.0, 20.0, WHITE);
                    DrawText("A - wymaga systemu stabilizacji. Obraca o 1 sprzet w lewo.", OknoSzer / 2.0 - 600.0, 350.0, 20.0, WHITE);
                    DrawText("D - wymaga systemu stabilizacji. Obraca o 1 sprzet w prawo.", OknoSzer / 2.0 - 600.0, 375.0, 20.0, WHITE);
                    DrawText("S - powoduje utrate energii za zle sterowanie.", OknoSzer / 2.0 - 600.0, 400.0, 20.0, WHITE);
                    DrawText("R - wyrzuca czesc amunicji, zmniejszajac mase i zuzycie energii za podroz.", OknoSzer / 2.0 - 600.0, 425.0, 20.0, WHITE);
                    DrawText("P - wlacza/wylacza pauze.", OknoSzer / 2.0 - 600.0, 450.0, 20.0, WHITE);
                    DrawText("Jesli nie zablokujesz ruchu, UFO bedzie automatycznie podazac za kursorem.", OknoSzer / 2.0 - 600.0, 475.0, 20.0, WHITE);
                    DrawText("Nie moze ono wyleciec jednak poza widoczna czesc ekranu.", OknoSzer / 2.0 - 600.0, 500.0, 20.0, WHITE);
                    DrawText("Do aktywacji sprzetow sluza klawisze od 1 do 5. Mozesz je za darmo dobrac dla kazdego sprzetu w warsztacie.", OknoSzer / 2.0 - 600.0, 525.0, 20.0, WHITE);
                    DrawText("Uzyj do tego przycisku w krztalcie dzialka. Niektore sprzety dzialaja pasywnie i nie potrzebuja przypisania klawisza.", OknoSzer / 2.0 - 600.0, 550.0, 20.0, WHITE);
                    break;

                case 2://3
                    DrawText("Karabiny:", OknoSzer / 2.0 - 75.0, 95.0, 35.0, WHITE);
                    DrawText("Karabiny sa tanie, lekkie i korzystaja rowniez z bardzo taniej amunicji.", OknoSzer / 2.0 - 360.0, 175.0, 20.0, WHITE);
                    DrawText("Kazda sztuka wykorzystywanych przez nie magazynkow lekkich pociskow pozwala", OknoSzer / 2.0 - 390.0, 200.0, 20.0, WHITE);
                    DrawText("na oddanie 12 strzalow. Bron ta jest bardzo szybkostrzelna, ale ma mala sile ognia.", OknoSzer / 2.0 - 430.0, 225.0, 20.0, WHITE);
                    DrawText("Jej zasieg rowniez jest ograniczony.", OknoSzer / 2.0 - 180.0, 250.0, 20.0, WHITE);

                    DrawText("Najlepiej sprawdza sie przeciwko malym, licznym, pozbawionym pancerza celom.", OknoSzer / 2.0 - 375.0, 300.0, 20.0, WHITE);
                    DrawText("Swietnie tez sobie radza z rozpraszaniem pol ochronnych.", OknoSzer / 2.0 - 300.0, 325.0, 20.0, WHITE);
                    DrawText("Sa jednak wyjatkowo nieefektywne przeciw pacerzom i zoltym ognikom.", OknoSzer / 2.0 - 350.0, 350.0, 20.0, WHITE);
                    DrawText("Zadaja dodatkowe uszkodzenia rakietom, ognikom i strzelcom.", OknoSzer / 2.0 - 315.0, 375.0, 20.0, WHITE);

                    DrawText("\"BRRRRRRR\"", OknoSzer / 2.0 - 95.0, 425.0, 30.0, WHITE);
                    DrawTexturePro(sta_karabin, { 0,0,20.0,20.0 }, { OknoSzer / 2.0 + 470.0 ,OknoWys / 2.0 + 55.0, 100.0, 100.0 }, { 0.0, 0.0 }, 0.0, WHITE);
                    break;

                case 3://4
                    DrawText("Dziala:", OknoSzer / 2.0 - 55.0, 95.0, 35.0, WHITE);
                    DrawText("Dziala to tania bron o duzym zasiegu i sile razenia. Wykorzystywane przez nie ciezkie pociski", OknoSzer / 2.0 - 460.0, 175.0, 20.0, WHITE);
                    DrawText("sa stosunkowo tanie i zajmuja malo miejsca. Jednak czas przeladowania tej broni jest na tyle", OknoSzer / 2.0 - 455.0, 200.0, 20.0, WHITE);
                    DrawText("dlugi, ze nie nadaje sie ona przeciw licznym, malym i trudnym do trafienia celom.", OknoSzer / 2.0 - 392.5, 225.0, 20.0, WHITE);
                    DrawText("Niskie koszty i duza sila razenia czyni z nich jednak doskonaly sposob na radzenie", OknoSzer / 2.0 - 420.0, 250.0, 20.0, WHITE);
                    DrawText("sobie ze zbrojami. Zolte ogniki sa niewrazliwe na ich ataki.", OknoSzer / 2.0 - 275.0, 275.0, 20.0, WHITE);

                    DrawText("Ze wzgledu na niska szybkostrzelnosc, najlepiej stosowac je przy systemach celowania.", OknoSzer / 2.0 - 440.0, 325.0, 20.0, WHITE);

                    DrawText("\"Ciezka bron = lepsza bron\"", OknoSzer / 2.0 - 200.0, 375.0, 30.0, WHITE);
                    DrawTexturePro(sta_dzialo, { 0,0,20.0,20.0 }, { OknoSzer / 2.0 + 470.0 ,OknoWys / 2.0 + 55.0, 100.0, 100.0 }, { 0.0, 0.0 }, 0.0, WHITE);
                    break;

                case 4://5
                    DrawText("Laser:", OknoSzer / 2.0 - 50.0, 95.0, 35.0, WHITE);
                    DrawText("Laser to potezna, ale droga bron, emitujaca pojedyncza wiazke zadajaca uszkodzenia w czasie.", OknoSzer / 2.0 - 470.0, 175.0, 20.0, WHITE);
                    DrawText("Zuzycie energii, sila razenia i zasieg broni zaleza od czasu aktywnosci dziala laserowego.", OknoSzer / 2.0 - 445.0, 200.0, 20.0, WHITE);
                    DrawText("Bron posiada ograniczona, zgromadzona moc, po ktorej zuzyciu nalezy odczekac dluzszy czas,", OknoSzer / 2.0 - 480.0, 225.0, 20.0, WHITE);
                    DrawText("nim bedzie ja mozna wykorzystac ponownie. Mocniejsze strzaly zuzywaja ogromne ilosci energii.", OknoSzer / 2.0 - 468.0, 250.0, 20.0, WHITE);

                    DrawText("Tylko wiazki o dluzszym czasie aktywnosci sprawdzaja sie przeciw zbrojom, moga jednak zadac", OknoSzer / 2.0 - 470.0, 300.0, 20.0, WHITE);
                    DrawText("ogromne uszkodzenia. Inwestujac w laser warto zainwestowac tez w akumulatory lub generatory", OknoSzer / 2.0 - 480.0, 325.0, 20.0, WHITE);
                    DrawText("energii. Dziala laserowe najlepiej wesprzec systemem celowania i oddzielnym klawiszem aktywacji.", OknoSzer / 2.0 - 472.0, 350.0, 20.0, WHITE);
                    DrawText("Pozwala to zaoszczedzic energie. Niebieskie ogniki i tarcze energetyczne sa odporne na laser.", OknoSzer / 2.0 - 472.0, 375.0, 20.0, WHITE);

                    DrawText("Po zakupie systemu inteligencji, mozesz zaienic wybrane dziala laserowe (przycisk z \"I\" w warsztacie)", OknoSzer / 2.0 - 490.0, 425.0, 20.0, WHITE);
                    DrawText("by zamienic umieszczone dzialo laserowe w tarcze laserowa. Tarcze laserowe maja mniejszy zasieg,", OknoSzer / 2.0 - 475.0, 450.0, 20.0, WHITE);
                    DrawText("zuzywaja znacznie mniej energii i maja wielokrotnie lepsza szybkostrzelnosc kosztem sily razenia.", OknoSzer / 2.0 - 478.0, 475.0, 20.0, WHITE);
                    DrawText("Nie mozna nimi kierowac recznie, same wyszukuja i raza cele. Najlepiej radza sobie z rakietami", OknoSzer / 2.0 - 468.0, 500.0, 20.0, WHITE);
                    DrawText("wroga. Moga korzystac z systmu celowania, co zwieksza ich kat wykrywania celow.", OknoSzer / 2.0 - 387.0, 525.0, 20.0, WHITE);

                    DrawTexturePro(sta_laser, { 0,0,20.0,20.0 }, { OknoSzer / 2.0 + 490.0 , 45.0, 100.0, 100.0 }, { 0.0, 0.0 }, 0.0, WHITE);
                    break;

                case 5://6
                    DrawText("Wyrzutnia rakiet:", OknoSzer / 2.0 - 150.0, 95.0, 35.0, WHITE);
                    DrawText("Wyrzutnia rakiet to najdrozsza i najpotezniejsza bron. Pozwala strzelac drogimi, zajmujacymi", OknoSzer / 2.0 - 475.0, 175.0, 20.0, WHITE);
                    DrawText("duzo miejsca, ale szybkimi rakietami wybuchajacymi przy kontakcie z celem. Warto jednak", OknoSzer / 2.0 - 448.0, 200.0, 20.0, WHITE);
                    DrawText("korzystac z niej rozwaznie, gdyz wybuchajacy pocisk zadaje uszkodzenia wszystkiemu co znajdzie", OknoSzer / 2.0 - 495.0, 225.0, 20.0, WHITE);
                    DrawText("sie w poblizu, a mozna go latwo zdetonowac rowniez przy pomocy innych pociskow i lasera.", OknoSzer / 2.0 - 452.0, 250.0, 20.0, WHITE);

                    DrawText("Rakiety zadaja ogromne uszkodzenia na duzym obszarze, ale wykonanie odpowiedniego uniku po", OknoSzer / 2.0 - 485.0, 300.0, 20.0, WHITE);
                    DrawText("trafieniu moze zminimalizowac straty. Jesli cel pozostanie w zasiegu eksplozji przez caly", OknoSzer / 2.0 - 448.0, 325.0, 20.0, WHITE);
                    DrawText("czas jej aktywnosci, otrzyma jednak olbrzymie uszkodzenia. Czerwone ogniki sa niewrazliwe", OknoSzer / 2.0 - 460.0, 350.0, 20.0, WHITE);
                    DrawText("na rakiety i wybuchy, co wiecej mnoza sie pod wplywem ich energii.", OknoSzer / 2.0 - 320.0, 375.0, 20.0, WHITE);

                    DrawText("Po zakupie systemu inteligencji, mozesz zmienic wybrane w.rakiet (przycisk z \"I\" w warsztacie)", OknoSzer / 2.0 - 475.0, 425.0, 20.0, WHITE);
                    DrawText("by pozwolic im na strzelanie rakietami kierowanymi. Takie pociski beda podazac za kursorem, az", OknoSzer / 2.0 - 482.0, 450.0, 20.0, WHITE);
                    DrawText("trafia w cel, zostana zestrzelone, skonczy im sie paliwo, lub nacisniesz lewy klawisz myszy.", OknoSzer / 2.0 - 469.0, 475.0, 20.0, WHITE);

                    DrawText("\"Wiecej eksplozji, wiecej zabawy!\"", OknoSzer / 2.0 - 260.0, 525.0, 30.0, WHITE);

                    DrawTexturePro(sta_wrakiet_on, { 0,0,20.0,20.0 }, { OknoSzer / 2.0 + 490.0 , 45.0, 100.0, 100.0 }, { 0.0, 0.0 }, 0.0, WHITE);
                    break;

                case 6://7
                    DrawText("Reflektory:", OknoSzer / 2.0 - 95.0, 95.0, 35.0, WHITE);
                    DrawText("Reflektory to tani i skuteczny sposob na ukrytych, strachliwych przeciwnikow.", OknoSzer / 2.0 - 400.0, 175.0, 20.0, WHITE);
                    DrawText("Sa lekkie i pozwalaja na oswietlenie duzego oszaru na ograniczonym dystansie.", OknoSzer / 2.0 - 400.0, 200.0, 20.0, WHITE);
                    DrawText("Po aktywacji pozostaja aktywne, az do deaktywacji. Zuzywaja male ilosci energii.", OknoSzer / 2.0 - 405.0, 225.0, 20.0, WHITE);

                    DrawText("Ciemne ogniki sa trudne do wykrycia, ale reflektory pozwalaja latwo je dostrzec", OknoSzer / 2.0 - 410.0, 275.0, 20.0, WHITE);
                    DrawText("i odstraszyc. Pod ich wplywem zmieniaja barwe na biala.", OknoSzer / 2.0 - 270.0, 300.0, 20.0, WHITE);

                    DrawText("\"Rzucmy na ten problem troche swiatla!\"", OknoSzer / 2.0 - 290.0, 350.0, 30.0, WHITE);
                    DrawTexturePro(sta_reflektor_on, { 0,0,20.0,20.0 }, { OknoSzer / 2.0 + 470.0 ,OknoWys / 2.0 + 55.0, 100.0, 100.0 }, { 0.0, 0.0 }, 0.0, WHITE);
                    break;

                case 7://8
                    DrawText("Odrzuty:", OknoSzer / 2.0 - 75.0, 95.0, 35.0, WHITE);
                    DrawText("Odrzut to przydatny sprzet defensywny, pozwalajacy szybciej przebyc mape,", OknoSzer / 2.0 - 400.0, 175.0, 20.0, WHITE);
                    DrawText("lub uciec w sytuacji zagrozenia. Powoduje gwaltowne przyspieszenie w strone", OknoSzer / 2.0 - 400.0, 200.0, 20.0, WHITE);
                    DrawText("przeciwna, do tej, w ktora jest skierowany. Zuzywa srednie ilosci energii.", OknoSzer / 2.0 - 385.0, 225.0, 20.0, WHITE);

                    DrawText("Odrzut pozwala latwo zgubic problematycznych przeciwnikow, dobrze wspolgra", OknoSzer / 2.0 - 410.0, 275.0, 20.0, WHITE);
                    DrawText("z tarczami laserowymi. Nie mozna jednak zgubic wrogow, uciekajac w strone poczatku mapy.", OknoSzer / 2.0 - 465.0, 300.0, 20.0, WHITE);

                    DrawText("\"Czasem najlawiej jest po prostu uciec.\"", OknoSzer / 2.0 - 290.0, 350.0, 30.0, WHITE);
                    DrawTexturePro(sta_odrzut_on, { 0,0,20.0,20.0 }, { OknoSzer / 2.0 + 470.0 ,OknoWys / 2.0 + 55.0, 100.0, 100.0 }, { 0.0, 0.0 }, 0.0, WHITE);
                    break;

                case 8://9
                    DrawText("Tarcze:", OknoSzer / 2.0 - 70.0, 95.0, 35.0, WHITE);
                    DrawText("Tarcze to najdrozsze, ale najskuteczniesze zabezpieczenie przed atakami. Pozwala generowac", OknoSzer / 2.0 - 475.0, 175.0, 20.0, WHITE);
                    DrawText("za srednie ilosci energii stacjonarne pola ochronne, blokujace wiazki lasera, odbijajace", OknoSzer / 2.0 - 446.0, 200.0, 20.0, WHITE);
                    DrawText("przeciwnikow i pociski, oraz detonujace rakiety. Moga one zostac jednak rozproszone.", OknoSzer / 2.0 - 426.0, 225.0, 20.0, WHITE);
                    DrawText("Najlepiej znosza niewielkie liczby pociskow i przeciwnikow. Bardzo zle znosza ataki z karabinow i pil-ognikow.", OknoSzer / 2.0 - 535.0, 250.0, 20.0, WHITE);

                    DrawText("Blokowane wiazki lasera przedluzaja aktywnosc i zwiekszaj wytrzymalosc tarcz swoja energia.", OknoSzer / 2.0 - 475.0, 300.0, 20.0, WHITE);
                    DrawText("Tarcze nie detonuja rakiet swojego wlasciciela.", OknoSzer / 2.0 - 260.0, 325.0, 20.0, WHITE);

                    DrawText("\"Oto niewzruszona potega fizyki!\"", OknoSzer / 2.0 - 275.0, 375.0, 30.0, WHITE);

                    DrawTexturePro(sta_tarcza_on, { 0,0,20.0,20.0 }, { OknoSzer / 2.0 + 470.0 ,OknoWys / 2.0 + 55.0, 100.0, 100.0 }, { 0.0, 0.0 }, 0.0, WHITE);
                    break;

                case 9://10
                    DrawText("Generatory energii:", OknoSzer / 2.0 - 170.0, 95.0, 35.0, WHITE);
                    DrawText("Generatory energii dostarczaja Twojemu UFO tak potrzebnej energii w trakcie podrozy, czynia", OknoSzer / 2.0 - 475.0, 175.0, 20.0, WHITE);
                    DrawText("jednak lokalny korpus pojazdu latwym celem dla wrogow, zwiekszajac otrzymywane uszkodzenia.", OknoSzer / 2.0 - 475.0, 200.0, 20.0, WHITE);
                    DrawText("Najlepiej sprawdzaja sie przy posiadaniu laserow i tarcz energetycznych. Dobrze je ochraniac", OknoSzer / 2.0 - 475.0, 225.0, 20.0, WHITE);
                    DrawText("trzymajac z tylu za pomoca systemu stabilizacji, lub korzystajac z wyposazenia obronnego.", OknoSzer / 2.0 - 465.0, 250.0, 20.0, WHITE);

                    DrawText("Plyta ta zwieksza wrazliwosc tylko w miejscu, w ktorym sie znajduje.", OknoSzer / 2.0 - 340.0, 300.0, 20.0, WHITE);

                    DrawText("\"Zarzadanie zaopatrzeniem i zdolnoscia jego", OknoSzer / 2.0 - 330.0, 350.0, 30.0, WHITE);
                    DrawText("uzupelniania to polowa sukcesu.\"", OknoSzer / 2.0 - 260.0, 380.0, 30.0, WHITE);

                    DrawTexturePro(ply_energetyczna, { 0,0,35.0,34.0 }, { OknoSzer / 2.0 + 470.0 ,OknoWys / 2.0 + 55.0, 100.0, 100.0 }, { 0.0, 0.0 }, 0.0, WHITE);
                    break;

                case 10://11
                    DrawText("Plyty pancerza:", OknoSzer / 2.0 - 140.0, 95.0, 35.0, WHITE);
                    DrawText("Pancerz chroni lokalny korpus pojadzu przed uszkodzeniami, przyjmujac czesc, lub calosc z nich", OknoSzer / 2.0 - 482.0, 175.0, 20.0, WHITE);
                    DrawText("na siebie. Posiada olbrzymia wytrzymalosc i otrzymuje mniejsze uszkodzenia od kazdego trafienia,", OknoSzer / 2.0 - 478.0, 200.0, 20.0, WHITE);
                    DrawText("zapewnia wiec fantastyczna ochrone prze slabszymi wiazkami lasera, karabinami i ognikami.", OknoSzer / 2.0 - 455.0, 225.0, 20.0, WHITE);
                    DrawText("Jest jednak bardzo ciezki, co powoduje zwiekszenie zuzycia energii na podroz.", OknoSzer / 2.0 - 400.0, 250.0, 20.0, WHITE);

                    DrawText("Plyta ta zapewnia ochrone tylko w miejscu, w ktorym sie znajduje.", OknoSzer / 2.0 - 335.0, 300.0, 20.0, WHITE);

                    DrawText("\"ZOLWIOWEUFO: najnowszy pojazd bojowy!\"", OknoSzer / 2.0 - 330.0, 350.0, 30.0, WHITE);

                    DrawTexturePro(ply_pancerna, { 0,0,35.0,34.0 }, { OknoSzer / 2.0 + 470.0 ,OknoWys / 2.0 + 55.0, 100.0, 100.0 }, { 0.0, 0.0 }, 0.0, WHITE);
                    break;

                case 11://12
                    DrawText("Systemy", OknoSzer / 2.0 - 80.0, 95.0, 35.0, WHITE);
                    DrawText("Systemy to potezne ulepszenia Twojego pojazdu, niestety sa drogie i mozesz posiadac tylko 2 z nich na raz.", OknoSzer / 2.0 - 600.0, 175.0, 20.0, WHITE);
                    DrawText("Sa one oznaczone literkami na dwoch ikonkach UFO w warsztacie:", OknoSzer / 2.0 - 600.0, 200.0, 20.0, WHITE);
                    DrawText("s - stabilizacji: powoduje, ze UFO nie bedzie sie obracac samoczynnie. Obrot bedzie kontrolowany recznie", OknoSzer / 2.0 - 600.0, 225.0, 20.0, WHITE);
                    DrawText("i mozliwy w obie strony. ", OknoSzer / 2.0 - 600.0, 250.0, 20.0, WHITE);
                    DrawText("c - celowania: pozwala na zakup obrotowych wiezyczek. Automatycznie obracaja sie one w strone kursora, gdy", OknoSzer / 2.0 - 600.0, 275.0, 20.0, WHITE);
                    DrawText("ten jest w ich zasiegu. W przypadku tarcz laserowych zwieksza dostepny kat szukania celow.", OknoSzer / 2.0 - 600.0, 300.0, 20.0, WHITE);
                    DrawText("i - inteligencji: pozwala na montowanie na UFO rakiet kierowanych i tarcz laserowych.", OknoSzer / 2.0 - 600.0, 325.0, 20.0, WHITE);
                    DrawText("n - samonaprawy: zapewnia pasywna naprawe pojazdu w czasie.", OknoSzer / 2.0 - 600.0, 350.0, 20.0, WHITE);

                    DrawText("\"Sprzymierzenicem moim jest komputer.", OknoSzer / 2.0 - 280.0, 400.0, 30.0, WHITE);
                    DrawText("A potezny to sprzymierzeniec...\"", OknoSzer / 2.0 - 220.0, 430.0, 30.0, WHITE);

                    DrawTexturePro(ufo, { 0,0,100.0,100.0 }, { OknoSzer / 2.0 + 470.0 ,OknoWys / 2.0 + 55.0, 100.0, 100.0 }, { 0.0, 0.0 }, 0.0, WHITE);
                    break;

                case 12://13
                    DrawText("Ogniki", OknoSzer / 2.0 - 80.0, 95.0, 35.0, WHITE);
                    DrawText("Przejdzmy do teraz do przeciwnikow. Ogniki - ci krwizerczy kosmici wyslani przez cywilizacje kolosow,", OknoSzer / 2.0 - 600.0, 175.0, 20.0, WHITE);
                    DrawText("beda starac sie przeszkodzic Ci w twojej misji. Sa male i trudne do trafienia, ale malo wytrzymale.", OknoSzer / 2.0 - 600.0, 200.0, 20.0, WHITE);
                    DrawText("Mozna wyroznic az 5 rozniacych sie gatunkow ognikow, posiadajacych wlasne, specjalne zdolnosci:", OknoSzer / 2.0 - 600.0, 225.0, 20.0, WHITE);
                    DrawTexturePro(ognik_ciemny, { 0,0,10.0,10.0 }, { OknoSzer / 2.0 - 550.0 , 255.0, 10.0, 10.0 }, { -5.0, -5.0 }, 0.0, WHITE);
                    DrawText("ciemne - niezwykle trudne do wypatrzenia i wytrzymale, ale powolne i strachliwe. Oswietlone uciekaja", OknoSzer / 2.0 - 500.0, 255.0, 20.0, WHITE);
                    DrawTexturePro(ognik_jasny, { 0,0,10.0,10.0 }, { OknoSzer / 2.0 - 550.0 , 280.0, 10.0, 10.0 }, { -5.0, -5.0 }, 0.0, WHITE);
                    DrawText("i zmieniaja swoja jasnosc na biala.", OknoSzer / 2.0 - 500.0, 280.0, 20.0, WHITE);
                    DrawTexturePro(ognik_zielony, { 0,0,10.0,10.0 }, { OknoSzer / 2.0 - 550.0 , 310.0, 10.0, 10.0 }, { -5.0, -5.0 }, 0.0, WHITE);
                    DrawText("zielone - niezwykle szybkie i agresywne, moga Cie wykryc nawet z duzej odleglosci.", OknoSzer / 2.0 - 500.0, 310.0, 20.0, WHITE);
                    DrawTexturePro(ognik_zolty, { 0,0,10.0,10.0 }, { OknoSzer / 2.0 - 550.0 , 340.0, 10.0, 10.0 }, { -5.0, -5.0 }, 0.0, WHITE);
                    DrawText("zolte - odporne na pociski z dzial i karabinow. Trafione jednym z nich, zostaja ogluszone na krotki czas.", OknoSzer / 2.0 - 500.0, 340.0, 20.0, WHITE);
                    DrawTexturePro(ognik_niebieski, { 0,0,10.0,10.0 }, { OknoSzer / 2.0 - 550.0 , 370.0, 10.0, 10.0 }, { -5.0, -5.0 }, 0.0, WHITE);
                    DrawText("niebieskie - odporne na lasery. Pod wplywem ich wiazek gwaltownie przyspieszaja i staja sie grozniejsze.", OknoSzer / 2.0 - 500.0, 370.0, 20.0, WHITE);
                    DrawTexturePro(ognik_czerwony, { 0,0,10.0,10.0 }, { OknoSzer / 2.0 - 550.0 , 400.0, 10.0, 10.0 }, { -5.0, -5.0 }, 0.0, WHITE);
                    DrawText("czerwone - odporne na rakiety i eksplozje. Pod wplywem ich energi mnoza sie, zwiekszajac swoja liczbe.", OknoSzer / 2.0 - 500.0, 400.0, 20.0, WHITE);
                    DrawText("Niezaleznie od gatunku ogniki moga miec rozna agresywnosc i spostrzegawczosc.", OknoSzer / 2.0 - 600.0, 430.0, 20.0, WHITE);

                    DrawTexturePro(pojazd_pila, { 0,0,30.0,30.0 }, { OknoSzer / 2.0 - 560.0 , 480.0, 30.0, 30.0 }, { 0.0, 0.0 }, 0.0, WHITE);
                    DrawText("Niektore ogniki korzystaja ze specjalnych pojazdow - pil, zapewniajacych im ochrone w postaci solidnej", OknoSzer / 2.0 - 500.0, 460.0, 20.0, WHITE);
                    DrawText("zbroi i znaczaco zwiekszajace ich sile w bezposrednim starciu. Ograniczaja one jednak ich specjalne", OknoSzer / 2.0 - 500.0, 485.0, 20.0, WHITE);
                    DrawText("zdolnosci i szybkosc. Mimo to stanowia olbrzymie zagrozenie! Po zniszczeniu pojazdu, ognik opuszcza go.", OknoSzer / 2.0 - 500.0, 510.0, 20.0, WHITE);

                    break;

                case 13://14
                    DrawText("Pozostale pojazdy ognikow", OknoSzer / 2.0 - 210.0, 95.0, 35.0, WHITE);
                    DrawText("Ogniki to niezwykle grozni przeciwnicy, ale jeszcze grozniejsze sa ich pojazdy. Oprocz pil, mozesz sie", OknoSzer / 2.0 - 600.0, 175.0, 20.0, WHITE);
                    DrawText("natknac na tzw. strzelcow - ogniki kierujace szybkimi, malymi statkami z pojedynczym zamocowanym dzialkiem.", OknoSzer / 2.0 - 600.0, 200.0, 20.0, WHITE);
                    DrawText("Poza nimi mozesz tez natknac sie na zrabowane i opanowane przez tych kosmitow mysliwce sil obronnych.", OknoSzer / 2.0 - 600.0, 225.0, 20.0, WHITE);

                    DrawTexturePro(obr_karabin, { 0,0,20.0,20.0 }, { OknoSzer / 2.0 - 550.0 , 280.0, 20.0, 20.0 }, { 10.0, 20.0 }, 45.0, WHITE);
                    DrawTexturePro(ognik_zolty, { 0,0,10.0,10.0 }, { OknoSzer / 2.0 - 550.0 , 280.0, 10.0, 10.0 }, { 5.0, 5.0 }, 0.0, WHITE);
                    DrawTexturePro(pojazd_wiezyczka, { 0,0,15.0,15.0 }, { OknoSzer / 2.0 - 550.0 , 280.0, 15.0, 15.0 }, { 7.5, 7.5 }, 0.0, WHITE);
                    DrawTexturePro(obr_laser, { 0,0,20.0,20.0 }, { OknoSzer / 2.0 - 550.0 , 315.0, 20.0, 20.0 }, { 10.0, 20.0 }, 45.0, WHITE);
                    DrawTexturePro(ognik_czerwony, { 0,0,10.0,10.0 }, { OknoSzer / 2.0 - 550.0 , 315.0, 10.0, 10.0 }, { 5.0, 5.0 }, 0.0, WHITE);
                    DrawTexturePro(pojazd_wiezyczka, { 0,0,15.0,15.0 }, { OknoSzer / 2.0 - 550.0 , 315.0, 15.0, 15.0 }, { 7.5, 7.5 }, 0.0, WHITE);
                    DrawTexturePro(obr_wrakiet_off, { 0,0,20.0,20.0 }, { OknoSzer / 2.0 - 550.0 , 350.0, 20.0, 20.0 }, { 10.0, 20.0 }, 45.0, WHITE);
                    DrawTexturePro(ognik_zielony, { 0,0,10.0,10.0 }, { OknoSzer / 2.0 - 550.0 , 350.0, 10.0, 10.0 }, { 5.0, 5.0 }, 0.0, WHITE);
                    DrawTexturePro(pojazd_wiezyczka, { 0,0,15.0,15.0 }, { OknoSzer / 2.0 - 550.0 , 350.0, 15.0, 15.0 }, { 7.5, 7.5 }, 0.0, WHITE);
                    DrawText("Strzelcy moga byc uzbrojeni w rozna bron: karabiny, lasery, dziala, wyrzutnie rakiet, a nawet", OknoSzer / 2.0 - 500.0, 255.0, 20.0, WHITE);
                    DrawText("wyrzutnie rakiet kierowanych. Moga tez sie zachowywac w rozny sposob - niektorzy beda tylko", OknoSzer / 2.0 - 500.0, 280.0, 20.0, WHITE);
                    DrawText("strzelac do Twojego UFO mijajac je, inni beda starali trzymac sie na dystans i strzelac z odleglosci,", OknoSzer / 2.0 - 500.0, 305.0, 20.0, WHITE);
                    DrawText("a jeszcze inni flankowac Twoja pozycje. Najlepiej wykorzystac ich niska wytrzymalosc i od razu ich", OknoSzer / 2.0 - 500.0, 330.0, 20.0, WHITE);
                    DrawText("pokonac. Sa mali i trudni do trafienia.", OknoSzer / 2.0 - 500.0, 355.0, 20.0, WHITE);

                    DrawTexturePro(M_ruch, { 0,0,100.0,100.0 }, { OknoSzer / 2.0 - 590 , 400, 100.0, 100.0 }, { 0.0, 0.0 }, 30.0, WHITE);
                    DrawText("Mysliwce Obroncow Galaktyki przejete przez ogniki sa solidnie opancerzone, szybkie i niezwykle", OknoSzer / 2.0 - 500.0, 405.0, 20.0, WHITE);
                    DrawText("wytrzymale. Zwykle sa uzbrojone w od 2 do 3 dzialek, podobnych do tych jakie moga miec strzelcy.", OknoSzer / 2.0 - 500.0, 430.0, 20.0, WHITE);
                    DrawText("Ogniki moga korzystac z nich na rozne sposoby: moga jedynie mijac Cie i strzelac, atakowac", OknoSzer / 2.0 - 500.0, 455.0, 20.0, WHITE);
                    DrawText("frontalnie, zastapic Ci droge, lub nawet krazyc wokol Twojej pozycji strzelajac od boku.", OknoSzer / 2.0 - 500.0, 480.0, 20.0, WHITE);
                    DrawText("Rozbrojone i zgubione mysliwce wracaja do swoich baz by sie przezbroic i powrocic, dlatego", OknoSzer / 2.0 - 500.0, 505.0, 20.0, WHITE);
                    DrawText("najlepiej je zestrzelic. To najgrozniejszy przeciwnik jakiego spotkasz na swej drodze.", OknoSzer / 2.0 - 500.0, 530.0, 20.0, WHITE);

                    break;

                case 14://15

                    //JAK KOMUS COKOLWIEK POMINALEM NAJMOCNIEJ PRZEPRASZAM I PROSZE SIE UPOMINAC :D!
                    //Na razie czesc tego co do zrobienia rozdzielilem miedzy Was.
                    //to zostawilbym tu, a w Tworcach tak jak jest nasze nazwiska i imiona itd.
                    DrawText("Podziekowania", OknoSzer / 2.0 - 120.0, 95.0, 35.0, WHITE);
                    DrawText("Teraz jestes juz gotowy na kosmiczne przygody!", OknoSzer / 2.0 - 330.0, 180.0, 30.0, WHITE);
                    DrawText("Zyczymy duzo raodsci i satysfakcji, oraz powodzenia w czekajacej Cie podrozy!", OknoSzer / 2.0 - 600.0, 215.0, 30.0, WHITE);
                    DrawText("I niech KOX bedzie z Toba :D!", OknoSzer / 2.0 - 240.0, 250.0, 30.0, WHITE);
                    DrawText("Tworcy: Jaromir Gas, Mikolaj Bednarczyk, Bartosz Bodulski, AGH Wydzial Inzynieri Metali i Informatyki Przemyslowej, rok I, semestr I, grupa 2, 2024.", OknoSzer / 2.0 - 450.0, 295.0, 12.0, GRAY);

                    DrawText("Niniejsza gra zostala opracowana jako projekt na przedmiot podstawy informatyki. Wykorzystuje darmowa biblioteke raylib. Do stworzenia gry wykorzystalismy wiedze zdobyta na studiach,", OknoSzer / 2.0 - 600.0, 320.0, 12.0, GRAY);
                    DrawText("wczesniejsze doswiadczenia i wiedze z wczesniejszych etapow edukacji, bardzo pomocne przyklady ze strony \"https://www.raylib.com\", z ktorej pochodzi rowniez wspomniana biblioteka.", OknoSzer / 2.0 - 600.0, 340.0, 12.0, GRAY);
                    DrawText("Do programowania wykorzystalismy udostepniona nam w ramach studiow platformy Visual Studio. Wykorzystalismy tez poradniki niezbedne do pobrania wspomnianej biblioteki,", OknoSzer / 2.0 - 600.0, 360.0, 12.0, GRAY);
                    DrawText("ktore mozna znalezc na youtube, glownie \"https://www.youtube.com/shorts/q0gxwjBSmX4\". Do tworzenia grafik uzylismy darmowych programow Gimp i Paint3D. ", OknoSzer / 2.0 - 600.0, 380.0, 12.0, GRAY);
                    //MYSLE, ZE  NIE ZASZKODZI
                    DrawText("Przeciwnikow, sprzety, UFO, pociski, wszystkie pierwotne i ostateczne grafiki do wczesniej wymienionych, wstepne zalozenia gry, oraz testy, niniejsza instrukcje,", OknoSzer / 2.0 - 600.0, 405.0, 12.0, GRAY);
                    DrawText("tlo rozgrywki i instrukcji, grafiki skladowe UFO (szablony) i skal w MENU, przyciski zmiany klawisza i intelgencji, wyswietlanie wybranych systemow w warsztacie,", OknoSzer / 2.0 - 600.0, 425.0, 12.0, GRAY);
                    DrawText("funkcje dodawania przeciwnikow, oraz mechanike gry opracowal, zaprogramowal i narysowal Jaromir Gas.", OknoSzer / 2.0 - 600.0, 445.0, 12.0, GRAY);

                    DrawText("MENU, warsztat, zakladki tworcy, opcje wraz z funkcjonalnosciami, podpiecie prezentacji pod gre, zwiazane z nimi grafiki, modyfikacje lub kompozycje grafik, nawigacje miedzy MENU i gra,", OknoSzer / 2.0 - 600.0, 470.0, 12.0, GRAY);
                    DrawText("ustawianie glosnosci, czesc poziomow i interfejsu wyswietlania amunicji, drogi, predkosci, pauzy i opcji powrotu w rozgrywce opracowal, zaprogramowal i narysowal Mikolaj Bednarczyk.", OknoSzer / 2.0 - 600.0, 490.0, 12.0, GRAY);

                    DrawText("Zapis, szyfrowanie, odczyt i zarzadanie danymi gracza, fabule gry, podpiecie fabuly do gry, dzwieki i muzyke, wiekszosc poziomow, research bibliotek i narzedzi przed rozpoczeciem prac,", OknoSzer / 2.0 - 600.0, 515.0, 12.0, GRAY);
                    DrawText("system wynikow w grze, czesc interfejsu wyswietlania amunicji, drogi, predkosci, pauzy i opcji powrotu w rozgrywce opracowal, zbadal, pozyksal, napisal, zmodyfikowal i zaprogramowal Bartosz Bodulski.", OknoSzer / 2.0 - 600.0, 535.0, 12.0, GRAY);

                    break;

                }

                EndDrawing();

            }
            btnAction4 = false;

            /*system(GAME_DATA "Kinematyka.pptx");
            nacisniety = 0;*/
        }
        //JG>

        //Poziomy
        if (btnAction3)
        {
            POZIOM = 1;//modyfikacja po wejsciu do skecji
            while (!WindowShouldClose() && nacisniety == 1)//MB>
            {
                powrotAction = false;//przycisk powrot MB
                mousePoint = GetMousePosition();
                if (CheckCollisionPointRec(mousePoint, powrotBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) powrotState = 2;
                    else powrotState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        powrotAction = true;
                        nacisniety = 0;
                    }
                }
                else powrotState = 0;

                //JG poziomy>
                for (int i = 5; i < 15; i++) {
                    JG_P[i].P_aktualizuj3(&POZIOM);
                }
                JG_P[15].P_aktualizuj4(&btnAction, &nacisniety);

                sourceRecPowrot.y = powrotState * frameHeightPowrot;

                BeginDrawing();//rysowanie
                ClearBackground(RAYWHITE);
                DrawTexture(tlo, 0, 0, WHITE);
                DrawTextureRec(powrot_button, sourceRecPowrot, { powrotBounds.x, powrotBounds.y }, WHITE);//MB

                for (int i = 5; i < 15; i++) {//RYSOWANIE PRZYCISKOW. TRZEBA TYLKO USTAWIC ODPOWIEDNIE POZYCJE W CASE DLA INICJUJ W CLASS JG_P ORAZ EWENTUALNIE PODSTAWIC ZMIENNE (NIE WIEM JAK PRZECHOWUJESZ WYNIKI POZIOMOW) DO ZAKOMENTOWANEGO PONIZEJ
                    //if (zmienna wyniku za poprzedni poziom == 0 && poziom != 1)
                    //    DrawText(TextFormat("Poziom %d", (JG_P[i].nr - 4)), JG_P[i].DeRec.x, JG_P[i].DeRec.y, 50, DARKGRAY);
                    //}
                    //else {
                    if (JG_P[i].dot) {
                        DrawText(TextFormat("Poziom %d", (JG_P[i].nr - 4)), JG_P[i].DeRec.x, JG_P[i].DeRec.y, 24, GREEN);
                    }
                    else {
                        DrawText(TextFormat("Poziom %d", (JG_P[i].nr - 4)), JG_P[i].DeRec.x, JG_P[i].DeRec.y, 24, WHITE);

                    }
                    //}
                }


                if (JG_P[15].dot) {
                    DrawText("GRAJ >", JG_P[15].DeRec.x, JG_P[15].DeRec.y, 50, GREEN);
                }
                else {
                    DrawText("GRAJ >", JG_P[15].DeRec.x, JG_P[15].DeRec.y, 50, WHITE);
                }

                DrawText("Misje", OknoSzer / 2.0 - 60.0, 30.0, 40.0, WHITE);//numer slajdu
                DrawText(TextFormat("Wybrana misja: %d", POZIOM), JG_P[15].DeRec.x, JG_P[15].DeRec.y - 50.0, 25, WHITE);

                switch (POZIOM - 1) {
                case 0: if (CheckCollisionPointRec(mousePoint, JG_P[5].DeRec))
                    DrawText("Na pierwszej planecie, Viridia, gracz odkrywa, ze zasoby potrzebne do starozytnej broni to rzadkie krysztaly,\nrosnace jedynie w dalekiej orbicie ciala niebieskiego.Spotyka wrogie istoty, ktore przeszkadzaja mu w zebraniu\npierwszych krysztalow, uczac jednoczesnie podstawowych umiejetnosci latania i strzelania.", 150, 100, 19, WHITE);
                    break;
                case 1: if (CheckCollisionPointRec(mousePoint, JG_P[6].DeRec))
                    DrawText("Ignis to planeta o niebezpiecznej troposferze,\na gracz musi unikac poteznych meteorytow i walki z istotami przystosowanymi do skrajnych warunkow.\nZnajduje nowe uzbrojenie, pozwalajace na przetrwanie w ekstremalnych temperaturach.", 150, 100, 19, WHITE);
                    break;
                case 2: if (CheckCollisionPointRec(mousePoint, JG_P[7].DeRec))
                    DrawText("Na Nimbusie gracz eksploruje chmurzaste obszary niskiej orbity planety,\nstarajac sie zdobyc gazowy skladnik niezbedny do zasilenia tarczy ochronnej dla statku UFO.\nWalka z nowymi przeciwnikami wymaga zwinnosci i umiejetnosci unikania.", 150, 100, 19, WHITE);
                    break;
                case 3: if (CheckCollisionPointRec(mousePoint, JG_P[8].DeRec))
                    DrawText("Planeta Terranova zawiera pozostalosci po rasie ludzkiej, szczegolnie zasmiecona ich starsza technologia.\nGracz musi odnalezc stary transmitter aby, ponownie uzyskac polaczenie z centrala,\ngdyz podczas skoku nadswietlnego sztorm solarny zniszczyl systemy komunikacyjne.\nTu glownie problemem sa duze sterty latajacych smieci kosmicznych.", 150, 100, 19, WHITE);
                    break;
                case 4: if (CheckCollisionPointRec(mousePoint, JG_P[9].DeRec))
                    DrawText("W orbicie planety Aqualis gracz odkrywa,ze planete nawiedzaja potezne burze magnetyczne,\nktore zaklocaja uklad komunikacyjny i energetyczny statku.\nGracz musi zebrac magnetyczne mineraly z kilku zniszczonych satelitow w orbicie,\naby uchronic sie przed sztormem magnetycznym,znajdujac przy tym kolejna czesc starozytnej broni.", 150, 100, 19, WHITE);
                    break;
                case 5: if (CheckCollisionPointRec(mousePoint, JG_P[10].DeRec))
                    DrawText("Na planecie Mechanika, stacja orbitalna jest zainfekowana przez wirusa,\nktory zagraza planecie i jej ksiezycu. Gracz musi zlokalizowac i zniszczyc zakazone czesci stacji kosmicznej,\naby zapobiec katastrofie biologicznej.", 150, 100, 19, WHITE);
                    break;
                case 6: if (CheckCollisionPointRec(mousePoint, JG_P[11].DeRec))
                    DrawText("Gracz dociera do orbity planety Cybersilva,\nna ktorej istnieje zaawansowana sztuczna inteligencja gotowa do zniszczenia calej planety.\nGracz musi zlamac kody bezpieczenstwa i skonfigurowac systemy obronne,\naby zapobiec atakowi SI na planete.", 150, 100, 19, WHITE);
                    break;
                case 7: if (CheckCollisionPointRec(mousePoint, JG_P[12].DeRec))
                    DrawText("Na orbicie planety Obscura gracz musi uzywac reflektorow zainstalowanych na statku,\naby przelamac ciemnosc i odkryc ukryte zloza energii.\nJednak podczas tego zadania napotyka na obce sondy,\nktore probuja przeszkodzic w zdobywaniu informacji.", 150, 100, 19, WHITE);
                    break;
                case 8: if (CheckCollisionPointRec(mousePoint, JG_P[13].DeRec))
                    DrawText("Orbita Luminary jest pelna zaskakujacych zjawisk kosmicznych.\nGracz musi unikac sztormow solarnych w postaci naładowanych ognikow oraz kolejnych asteroid,\nzdobywajac jednoczesnie energie z gwiazd, aby zasilic systemy obronne i przetrwac zle warunki lotu w jej orbicie.", 150, 100, 19, WHITE);
                    break;
                case 9: if (CheckCollisionPointRec(mousePoint, JG_P[14].DeRec))
                    DrawText("Ostateczne starcie odbywa sie na planecie Xylon,gdzie gracz musi zintegrowac wszystkie zdobyte technologie i zasoby,\naby pokonac bossa i zatrzymac nadchodzaca katastrofe.\nJednak na drodze staja mu rowniez niebezpieczne asteroidy i inne przeszkody.", 150, 100, 19, WHITE);
                    break;
                    /*case 10:
                        if(++POZIOM == 11)
                        DrawText("Po udanym zabezpieczeniu wszystkich dziesieciu planet,\ngracz patrzy,jak potezna fala energetyczna przeszywa przestrzen kosmiczna,\nale zatrzymuje sie na obreczy ochronnej wokol kazdej planety.\n Gracz zyskuje uznanie jako straznik kosmosu, a starozytna cywilizacja pozostawia mu w spadku zdolnosc do podrozy miedzygwiazdowej,\n aby kontynuowac misje ochrony galaktyki przed niebezpieczenstwami.\n Gra konczy sie widokiem statku gracza, oddalajacego sie w kosmosie, gotowego na kolejne wyzwania.", 250, 100, 15, WHITE);
                        break;*/
                default:
                    break;
                }


                EndDrawing();

                if (btnAction) {
                    powrotAction = true;
                    nacisniety = 0;
                }

            }
            btnAction3 = false;

            /*system(GAME_DATA "Kinematyka.pptx");
            nacisniety = 0;*/
        }

        //JG&&BB<

        //opcje
        if (btnAction1)
        {
            while (!WindowShouldClose() && nacisniety == 1)
            {
                powrotAction = false;
                mousePoint = GetMousePosition();
                if (CheckCollisionPointRec(mousePoint, powrotBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) powrotState = 2;
                    else powrotState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        powrotAction = true;
                        nacisniety = 0;
                    }
                }
                else powrotState = 0;

                s1Action = false;
                if (CheckCollisionPointRec(mousePoint, s1Bounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) s1State = 2;
                    else s1State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        s1Action = true;
                    }
                }
                else s1State = 0;

                s2Action = false;
                if (CheckCollisionPointRec(mousePoint, s2Bounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) s2State = 2;
                    else s2State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        s2Action = true;
                    }
                }
                else s2State = 0;

                //Poziomy
                if (CheckCollisionPointRec(mousePoint, easyBounds))
                {
                    easyState = 1;
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
                    {
                        easyState = 2;
                        mediumState = 0;
                        hardState = 0;
                        imposState = 0;
                    }
                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        easyAction = true;
                        easyState = 1;
                        mediumAction = false;
                        hardAction = false;
                        imposAction = false;
                    }
                    if (easyAction == false)  easyState = 0;

                }

                if (CheckCollisionPointRec(mousePoint, mediumBounds))
                {
                    mediumState = 1;
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
                    {
                        mediumState = 2;
                        easyState = 0;
                        hardState = 0;
                        imposState = 0;
                    }
                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        mediumAction = true;
                        mediumState = 1;
                        easyAction = false;
                        hardAction = false;
                        imposAction = false;
                    }
                    if (mediumAction == false)  mediumState = 0;
                }

                if (CheckCollisionPointRec(mousePoint, hardBounds))
                {
                    hardState = 1;
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
                    {
                        hardState = 2;
                        mediumState = 0;
                        easyState = 0;
                        imposState = 0;
                    }
                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        hardAction = true;
                        hardState = 1;
                        mediumAction = false;
                        easyAction = false;
                        imposAction = false;
                    }
                    if (hardAction == false)  hardState = 0;
                }

                if (CheckCollisionPointRec(mousePoint, imposBounds))
                {
                    imposState = 1;
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
                    {
                        imposState = 2;
                        mediumState = 0;
                        hardState = 0;
                        easyState = 0;
                    }
                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        imposAction = true;
                        imposState = 1;
                        mediumAction = false;
                        hardAction = false;
                        easyAction = false;
                    }
                    if (imposAction == false)  imposState = 0;
                }

                //do glosnosci strzalki
                if (s2Action && volume < 1.0)
                {
                    volume += 0.1;
                }
                if (s1Action && volume > 0.1)
                {
                    volume -= 0.1;
                }

                //ustawia glosnosc
                SetMasterVolume(volume);


                // Poziomy trudnosci
                if (easyAction)
                {
                    trudnosc = 'l';
                    budzet = 30000;
                }

                if (mediumAction)
                {
                    trudnosc = 'n';
                    budzet = 20000;
                }
                if (hardAction)
                {
                    trudnosc = 't';
                    budzet = 15000;
                }

                if (imposAction)
                {
                    trudnosc = '0';
                    budzet = 12000;
                }

                sourceRecPowrot.y = powrotState * frameHeightPowrot;
                sourceRecS1.y = s1State * frameHeightS1;
                sourceRecS2.y = s2State * frameHeightS2;
                sourceReceasy.y = easyState * frameHeighteasy;
                sourceRecmedium.y = mediumState * frameHeightmedium;
                sourceRechard.y = hardState * frameHeighthard;
                sourceRecimpos.y = imposState * frameHeightimpos;

                BeginDrawing();//rysowanie
                ClearBackground(RAYWHITE);
                DrawTexture(opcje_tlo, 0, 0, WHITE);

                //poziom glosnosci
                int volume1 = (int)(volume * 10.0);
                switch (volume1)
                {
                case 0:
                    DrawText("0", screenWidth / 2.0 - 13.0, screenHeight / 3.2, 60, WHITE);
                    break;
                case 1:
                    DrawText("1", screenWidth / 2.0 - 13.0, screenHeight / 3.2, 60, WHITE);
                    break;
                case 2:
                    DrawText("2", screenWidth / 2.0 - 13.0, screenHeight / 3.2, 60, WHITE);
                    break;
                case 3:
                    DrawText("3", screenWidth / 2.0 - 13.0, screenHeight / 3.2, 60, WHITE);
                    break;
                case 4:
                    DrawText("4", screenWidth / 2.0 - 13.0, screenHeight / 3.2, 60, WHITE);
                    break;
                case 5:
                    DrawText("5", screenWidth / 2.0 - 13.0, screenHeight / 3.2, 60, WHITE);
                    break;
                case 6:
                    DrawText("6", screenWidth / 2.0 - 13.0, screenHeight / 3.2, 60, WHITE);
                    break;
                case 7:
                    DrawText("7", screenWidth / 2.0 - 13.0, screenHeight / 3.2, 60, WHITE);
                    break;
                case 8:
                    DrawText("8", screenWidth / 2.0 - 13.0, screenHeight / 3.2, 60, WHITE);
                    break;
                case 9:
                    DrawText("9", screenWidth / 2.0 - 13.0, screenHeight / 3.2, 60, WHITE);
                    break;
                case 10:
                    DrawText("10", screenWidth / 2.0 - 20.0, screenHeight / 3.2, 60, WHITE);
                    break;
                default: break;
                }

                DrawTextureRec(powrot_button, sourceRecPowrot, { powrotBounds.x, powrotBounds.y }, WHITE);
                DrawTextureRec(s1_button, sourceRecS1, { s1Bounds.x, s1Bounds.y }, WHITE);
                DrawTextureRec(s2_button, sourceRecS2, { s2Bounds.x, s2Bounds.y }, WHITE);

                DrawTextureRec(easy_button, sourceReceasy, { easyBounds.x, easyBounds.y }, WHITE);
                DrawTextureRec(medium_button, sourceRecmedium, { mediumBounds.x, mediumBounds.y }, WHITE);
                DrawTextureRec(hard_button, sourceRechard, { hardBounds.x, hardBounds.y }, WHITE);
                DrawTextureRec(impos_button, sourceRecimpos, { imposBounds.x, imposBounds.y }, WHITE);
                EndDrawing();

            }
            btnAction1 = false;
        }

        //============================
      //         warsztat
      //============================
        if (btnAction7)
        {

            //JG>zeruje ustawienia
            Usys[0] = '0';//moznaby to przeniesc pod jakis 1 przycisk resetujacy warsztat.  Ale to juz jak chcecie.
            Usys[1] = '0';
            UFO.U_ladunek = 0;
            UFO.U_ladownosc = 1000;
            UFO.U_lek_pociski = 0;
            UFO.U_cie_pociski = 0;
            UFO.U_rakiety = 0;
            UFO.U_akumulatory = 0;
            switch (trudnosc) {//przydalo by sie dodac dodatkowa kase za ukonczenie poziomow. Jak chcesz ten kod to moja propozycja na rozwiazanie problemu ponownego otwarcia warsztatu.
            case 'l':
                budzet = 30000 * 2.0;
                break;
            default:
            case 'n':
                budzet = 20000 * 2.0;
                break;
            case 't':
                budzet = 15000 * 2.0;
                break;
            case '0':
                budzet = 12000 * 2.0;
                break;
            }
            for (int i = 0; i < 8; i++) {
                spr[i].S_typ = 'p';
                spr[i].S_rodzaj = '0';
                spr[i].klawisz = '1';
                spr[i].S_inteligencja = false;
                spr[i].S_inicjuj(false);
            }//JG<zeruje ustawienia

            int licznik = 0;
            int licznik_systemy = 0;
            while (!WindowShouldClose() && nacisniety == 1)
            {
                powrotAction = false;
                mousePoint = GetMousePosition();
                if (CheckCollisionPointRec(mousePoint, powrotBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) powrotState = 2;
                    else powrotState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        powrotAction = true;
                        nacisniety = 0;
                    }
                }
                else powrotState = 0;

                dodajAction = false;
                if (CheckCollisionPointRec(mousePoint, dodajBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodajState = 2;
                    else dodajState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodajAction = true;
                        licznik++;
                    }
                }
                else dodajState = 0;

                dodaj1Action = false;
                if (CheckCollisionPointRec(mousePoint, dodaj1Bounds) && (Usys[0] == 'c' || Usys[1] == 'c'))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodaj1State = 2;
                    else dodaj1State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodaj1Action = true;
                        licznik++;
                    }
                }
                else dodaj1State = 0;

                dodaj2Action = false;
                if (CheckCollisionPointRec(mousePoint, dodaj2Bounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodaj2State = 2;
                    else dodaj2State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodaj2Action = true;
                        licznik++;
                    }
                }
                else dodaj2State = 0;

                dodaj3Action = false;
                if (CheckCollisionPointRec(mousePoint, dodaj3Bounds) && (Usys[0] == 'c' || Usys[1] == 'c'))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodaj3State = 2;
                    else dodaj3State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodaj3Action = true;
                        licznik++;
                    }
                }
                else dodaj3State = 0;

                dodaj4Action = false;
                if (CheckCollisionPointRec(mousePoint, dodaj4Bounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodaj4State = 2;
                    else dodaj4State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodaj4Action = true;
                        licznik++;
                    }
                }
                else dodaj4State = 0;

                dodaj5Action = false;
                if (CheckCollisionPointRec(mousePoint, dodaj5Bounds) && (Usys[0] == 'c' || Usys[1] == 'c'))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodaj5State = 2;
                    else dodaj5State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodaj5Action = true;
                        licznik++;
                    }
                }
                else dodaj5State = 0;

                dodaj6Action = false;
                if (CheckCollisionPointRec(mousePoint, dodaj6Bounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodaj6State = 2;
                    else dodaj6State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodaj6Action = true;
                        licznik++;
                    }
                }
                else dodaj6State = 0;

                dodaj7Action = false;
                if (CheckCollisionPointRec(mousePoint, dodaj7Bounds) && (Usys[0] == 'c' || Usys[1] == 'c'))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodaj7State = 2;
                    else dodaj7State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodaj7Action = true;
                        licznik++;
                    }
                }
                else dodaj7State = 0;

                dodaj8Action = false;
                if (CheckCollisionPointRec(mousePoint, dodaj8Bounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodaj8State = 2;
                    else dodaj8State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodaj8Action = true;
                        licznik++;
                    }
                }
                else dodaj8State = 0;

                dodaj9Action = false;
                if (CheckCollisionPointRec(mousePoint, dodaj9Bounds) && (Usys[0] == 'c' || Usys[1] == 'c'))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodaj9State = 2;
                    else dodaj9State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodaj9Action = true;
                        licznik++;
                    }
                }
                else dodaj9State = 0;

                dodajLAction = false;
                if (CheckCollisionPointRec(mousePoint, dodajLBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodajLState = 2;
                    else dodajLState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodajLAction = true;
                        licznik++;
                    }
                }
                else dodajLState = 0;

                dodajL1Action = false;
                if (CheckCollisionPointRec(mousePoint, dodajL1Bounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodajL1State = 2;
                    else dodajL1State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodajL1Action = true;
                        licznik++;
                    }
                }
                else dodajL1State = 0;

                dodajL2Action = false;
                if (CheckCollisionPointRec(mousePoint, dodajL2Bounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodajL2State = 2;
                    else dodajL2State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodajL2Action = true;
                        licznik++;
                    }
                }
                else dodajL2State = 0;

                dodajL3Action = false;
                if (CheckCollisionPointRec(mousePoint, dodajL3Bounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodajL3State = 2;
                    else dodajL3State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodajL3Action = true;
                        licznik++;
                    }
                }
                else dodajL3State = 0;

                dodajL4Action = false;
                if (CheckCollisionPointRec(mousePoint, dodajL4Bounds) && (Usys[0] == 'c' || Usys[1] == 'c'))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodajL4State = 2;
                    else dodajL4State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodajL4Action = true;
                        licznik++;
                    }
                }
                else dodajL4State = 0;

                dodajL5Action = false;
                if (CheckCollisionPointRec(mousePoint, dodajL5Bounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodajL5State = 2;
                    else dodajL5State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodajL5Action = true;
                        licznik_systemy++;
                    }
                }
                else dodajL5State = 0;

                dodajL6Action = false;
                if (CheckCollisionPointRec(mousePoint, dodajL6Bounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodajL6State = 2;
                    else dodajL6State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodajL6Action = true;
                        licznik_systemy++;
                    }
                }
                else dodajL6State = 0;

                dodajL7Action = false;
                if (CheckCollisionPointRec(mousePoint, dodajL7Bounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodajL7State = 2;
                    else dodajL7State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodajL7Action = true;
                        licznik_systemy++;
                    }
                }
                else dodajL7State = 0;

                dodajL8Action = false;
                if (CheckCollisionPointRec(mousePoint, dodajL8Bounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodajL8State = 2;
                    else dodajL8State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodajL8Action = true;
                        licznik_systemy++;
                    }
                }
                else dodajL8State = 0;

                dodajAM3Action = false;
                if (CheckCollisionPointRec(mousePoint, dodajAM3Bounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodajAM3State = 2;
                    else dodajAM3State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodajAM3Action = true;

                    }
                }
                else dodajAM3State = 0;

                dodajAMAction = false;
                if (CheckCollisionPointRec(mousePoint, dodajAMBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodajAMState = 2;
                    else dodajAMState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodajAMAction = true;

                    }
                }
                else dodajAMState = 0;

                dodajAM1Action = false;
                if (CheckCollisionPointRec(mousePoint, dodajAM1Bounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodajAM1State = 2;
                    else dodajAM1State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodajAM1Action = true;

                    }
                }
                else dodajAM1State = 0;

                dodajAM2Action = false;
                if (CheckCollisionPointRec(mousePoint, dodajAM2Bounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) dodajAM2State = 2;
                    else dodajAM2State = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        dodajAM2Action = true;

                    }
                }
                else dodajAM2State = 0;

                pustyAction = false;
                if (CheckCollisionPointRec(mousePoint, pustyBounds))
                {
                    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) pustyState = 2;
                    else pustyState = 1;

                    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
                    {
                        pustyAction = true;
                        licznik++;
                    }
                }
                else pustyState = 0;

                char wybrany_p[8];

                if (pustyAction)
                {
                    wybrany_p[licznik - 1] = 'X';
                }

                //Sprzety dodawanie
                if (licznik <= 8)
                {
                    //dzialko
                    if (dodajAction)
                    {
                        if (budzet >= 750)
                        {
                            spr[licznik - 1].S_typ = 'd';
                            spr[licznik - 1].S_rodzaj = 'd';
                            spr[licznik - 1].klawisz = '1';
                            //spr[4 * i].S_inteligencja = true;
                            spr[licznik - 1].S_inicjuj(false);
                            wybrany_p[licznik - 1] = 'd';
                            budzet -= 750;
                        }
                        else licznik--;
                    }

                    //dzialko obrotowe
                    if (dodaj1Action)
                    {
                        if (budzet >= 1050)
                        {
                            spr[licznik - 1].S_typ = 'o';
                            spr[licznik - 1].S_rodzaj = 'd';
                            spr[licznik - 1].klawisz = '1';
                            //spr[4 * i].S_inteligencja = true;
                            spr[licznik - 1].S_inicjuj(false);
                            wybrany_p[licznik - 1] = 'D';
                            budzet -= 1050;
                        }
                        else licznik--;
                    }

                    //karabin
                    if (dodaj2Action)
                    {
                        if (budzet >= 750)
                        {
                            spr[licznik - 1].S_typ = 'd';
                            spr[licznik - 1].S_rodzaj = 'k';
                            spr[licznik - 1].klawisz = '2';
                            //spr[4 * i].S_inteligencja = true;
                            spr[licznik - 1].S_inicjuj(false);
                            wybrany_p[licznik - 1] = 'k';
                            budzet -= 750;
                        }
                        else licznik--;
                    }

                    //karabin obrotowy
                    if (dodaj3Action)
                    {
                        if (budzet >= 1050)
                        {
                            spr[licznik - 1].S_typ = 'o';
                            spr[licznik - 1].S_rodzaj = 'k';
                            spr[licznik - 1].klawisz = '2';
                            //spr[4 * i].S_inteligencja = true;
                            spr[licznik - 1].S_inicjuj(false);
                            wybrany_p[licznik - 1] = 'K';
                            budzet -= 1050;
                        }
                        else licznik--;
                    }

                    //laser
                    if (dodaj4Action)
                    {
                        if (budzet >= 1500)
                        {
                            spr[licznik - 1].S_typ = 'd';
                            spr[licznik - 1].S_rodzaj = 'l';
                            spr[licznik - 1].klawisz = '3';
                            //spr[4 * i].S_inteligencja = true;
                            spr[licznik - 1].S_inicjuj(false);
                            wybrany_p[licznik - 1] = 'l';
                            budzet -= 1500;
                        }
                        else licznik--;
                    }

                    //laser obrotowy
                    if (dodaj5Action)
                    {
                        if (budzet >= 2250)
                        {
                            spr[licznik - 1].S_typ = 'o';
                            spr[licznik - 1].S_rodzaj = 'l';
                            spr[licznik - 1].klawisz = '3';
                            //spr[4 * i].S_inteligencja = true;
                            spr[licznik - 1].S_inicjuj(false);
                            wybrany_p[licznik - 1] = 'L';
                            budzet -= 2250;
                        }
                        else licznik--;
                    }

                    //wyrzutnia rakiety
                    if (dodaj6Action)
                    {
                        if (budzet >= 2500)
                        {
                            spr[licznik - 1].S_typ = 'd';
                            spr[licznik - 1].S_rodzaj = 'r';
                            spr[licznik - 1].klawisz = '4';
                            //spr[4 * i].S_inteligencja = true;
                            spr[licznik - 1].S_inicjuj(false);
                            wybrany_p[licznik - 1] = 'r';
                            budzet -= 2500;
                        }
                        else licznik--;
                    }

                    //wyrzutnia obrotowa
                    if (dodaj7Action)
                    {
                        if (budzet >= 3750)
                        {
                            spr[licznik - 1].S_typ = 'd';
                            spr[licznik - 1].S_rodzaj = 'r';
                            spr[licznik - 1].klawisz = '4';
                            //spr[4 * i].S_inteligencja = true;
                            spr[licznik - 1].S_inicjuj(false);
                            wybrany_p[licznik - 1] = 'R';
                            budzet -= 3750;
                        }
                        else licznik--;
                    }

                    //reflektor
                    if (dodaj8Action)
                    {
                        if (budzet >= 400)
                        {
                            spr[licznik - 1].S_typ = 'd';
                            spr[licznik - 1].S_rodzaj = '#';
                            spr[licznik - 1].klawisz = '5';
                            //spr[4 * i].S_inteligencja = true;
                            spr[licznik - 1].S_inicjuj(false);
                            wybrany_p[licznik - 1] = '#';
                            budzet -= 400;
                        }
                        else licznik--;
                    }

                    //reflektor obrotowy
                    if (dodaj9Action)
                    {
                        if (budzet >= 600)
                        {
                            spr[licznik - 1].S_typ = 'o';
                            spr[licznik - 1].S_rodzaj = '#';
                            spr[licznik - 1].klawisz = '5';
                            //spr[4 * i].S_inteligencja = true;
                            spr[licznik - 1].S_inicjuj(false);
                            wybrany_p[licznik - 1] = '$';
                            budzet -= 600;
                        }
                        else licznik--;
                    }

                    //tarcza
                    if (dodajLAction)
                    {
                        if (budzet >= 4000)
                        {
                            spr[licznik - 1].S_typ = 'd';
                            spr[licznik - 1].S_rodzaj = 't';
                            spr[licznik - 1].klawisz = '5';
                            spr[licznik - 1].S_inicjuj(false);
                            wybrany_p[licznik - 1] = 't';
                            budzet -= 4000;
                        }
                        else licznik--;
                    }

                    //plyta pancerna
                    if (dodajL1Action)
                    {
                        if (budzet >= 1000)
                        {
                            spr[licznik - 1].S_typ = 'p';
                            spr[licznik - 1].S_rodzaj = 'p';
                            //spr[4 * i].S_inteligencja = true;
                            spr[licznik - 1].S_inicjuj(false);
                            wybrany_p[licznik - 1] = 'p';
                            budzet -= 1000;
                        }
                        else licznik--;
                    }

                    //plyta energia
                    if (dodajL2Action)
                    {
                        if (budzet >= 2000)
                        {
                            spr[licznik - 1].S_typ = 'p';
                            spr[licznik - 1].S_rodzaj = 'e';
                            //spr[4 * i].S_inteligencja = true;
                            spr[licznik - 1].S_inicjuj(false);
                            wybrany_p[licznik - 1] = 'e';
                            budzet -= 2000;
                        }
                        else licznik--;
                    }

                    //odrzut
                    if (dodajL3Action)
                    {
                        if (budzet >= 900)
                        {
                            spr[licznik - 1].S_typ = 'd';
                            spr[licznik - 1].S_rodzaj = '>';
                            spr[licznik - 1].klawisz = '5';
                            //spr[4 * i].S_inteligencja = true;
                            spr[licznik - 1].S_inicjuj(false);
                            wybrany_p[licznik - 1] = '>';
                            budzet -= 900;
                        }
                        else licznik--;
                    }

                    //odrzut obrotowy
                    if (dodajL4Action)
                    {
                        if (budzet >= 1200)
                        {
                            spr[licznik - 1].S_typ = 'o';
                            spr[licznik - 1].S_rodzaj = '>';
                            spr[licznik - 1].klawisz = '5';
                            //spr[4 * i].S_inteligencja = true;
                            spr[licznik - 1].S_inicjuj(false);
                            wybrany_p[licznik - 1] = '<';
                            budzet -= 1200;
                        }
                        else licznik--;
                    }

                }

                //AMUNICJA DODAWANIE
                if (dodajAMAction && UFO.U_ladunek < 1000)
                {
                    if (budzet >= 200)
                    {
                        UFO.U_ladunek += 100;
                        budzet -= 200;
                        UFO.U_lek_pociski += 100;
                    }
                }

                if (dodajAM1Action && UFO.U_ladunek < 1000)
                {
                    if (budzet >= 200)
                    {
                        UFO.U_ladunek += 100;
                        budzet -= 200;
                        UFO.U_cie_pociski += 100;
                    }
                }

                if (dodajAM2Action && UFO.U_ladunek < 1000)
                {
                    if (budzet >= 500)
                    {
                        UFO.U_ladunek += 100;
                        budzet -= 500;
                        UFO.U_rakiety += 5;
                    }
                }

                if (dodajAM3Action && UFO.U_ladunek < 1000)
                {
                    if (budzet >= 350)
                    {
                        UFO.U_ladunek += 100;
                        budzet -= 350;
                        UFO.U_akumulatory += 100;
                    }
                }

                //JG>
                for (int i = 0; i < 2; i++) {
                    JG_P[i].P_aktualizuj(Usys, licznik - 1, spr, &budzet);
                }//JG<

                // sys stbilizacji
                if (dodajL5Action && licznik_systemy <= 2)
                {
                    if (budzet >= 400)
                    {
                        Usys[licznik_systemy - 1] = 's';
                        budzet -= 400;
                    }
                    else licznik_systemy--;
                }
                //sys celowania
                if (dodajL6Action && licznik_systemy <= 2)
                {
                    if (budzet >= 1000)
                    {
                        Usys[licznik_systemy - 1] = 'c';
                        budzet -= 1000;
                    }
                    else licznik_systemy--;
                }
                //sys inteligentny
                if (dodajL7Action && licznik_systemy <= 2)
                {
                    if (budzet >= 1500)
                    {
                        Usys[licznik_systemy - 1] = 'i';
                        budzet -= 1500;
                    }
                    else licznik_systemy--;
                }
                //sys samonaprawy//dodalem bo chyba nie bylo (JG)
                if (dodajL8Action && licznik_systemy <= 2)
                {
                    if (budzet >= 1000)
                    {
                        Usys[licznik_systemy - 1] = 'n';
                        budzet -= 1000;
                    }
                    else licznik_systemy--;
                }

                // do przyciskow
                sourceRecPowrot.y = powrotState * frameHeightPowrot;
                sourceRecDodaj.y = dodajState * frameHeightDodaj;
                sourceRecDodaj1.y = dodaj1State * frameHeightDodaj;
                sourceRecDodaj2.y = dodaj2State * frameHeightDodaj;
                sourceRecDodaj3.y = dodaj3State * frameHeightDodaj;
                sourceRecDodaj4.y = dodaj4State * frameHeightDodaj;
                sourceRecDodaj5.y = dodaj5State * frameHeightDodaj;
                sourceRecDodaj6.y = dodaj6State * frameHeightDodaj;
                sourceRecDodaj7.y = dodaj7State * frameHeightDodaj;
                sourceRecDodaj8.y = dodaj8State * frameHeightDodaj;
                sourceRecDodaj9.y = dodaj9State * frameHeightDodaj;

                sourceRecDodajL.y = dodajLState * frameHeightDodaj;
                sourceRecDodajL1.y = dodajL1State * frameHeightDodaj;
                sourceRecDodajL2.y = dodajL2State * frameHeightDodaj;
                sourceRecDodajL3.y = dodajL3State * frameHeightDodaj;
                sourceRecDodajL4.y = dodajL4State * frameHeightDodaj;
                sourceRecDodajL5.y = dodajL5State * frameHeightDodaj;
                sourceRecDodajL6.y = dodajL6State * frameHeightDodaj;
                sourceRecDodajL7.y = dodajL7State * frameHeightDodaj;
                sourceRecDodajL8.y = dodajL8State * frameHeightDodaj;
                sourceRecDodajAM.y = dodajAMState * frameHeightDodaj;
                sourceRecDodajAM2.y = dodajAM2State * frameHeightDodaj;
                sourceRecDodajAM3.y = dodajAM3State * frameHeightDodaj;
                sourceRecDodajAM1.y = dodajAM1State * frameHeightDodaj;

                sourceRecPusty.y = pustyState * frameHeightPusty;

                //JG - uzywasz? Bo to dla mysliwcow, by mogly trafic gracza jak cos
                double** u_spr_x = new double* [8];//przekazanie wskaznikow do funkcji aktualizujacej - ufo - spr
                double** u_spr_y = new double* [8];
                double** u_spr_w = new double* [8];
                char** u_spr_t = new char* [8];
                char** u_spr_r = new char* [8];
                char** u_spr_a = new char* [8];
                for (int i = 0; i < 8; i++) {
                    u_spr_x[i] = (&spr[i].S_x);
                    u_spr_y[i] = (&spr[i].S_y);
                    u_spr_w[i] = (&spr[i].S_w);
                    u_spr_t[i] = (&spr[i].S_typ);
                    u_spr_r[i] = (&spr[i].S_rodzaj);
                    u_spr_a[i] = (&spr[i].S_akcja);
                }//JG

                BeginDrawing();//rysowanie
                ClearBackground(RAYWHITE);
                DrawTexture(warsztat_tlo, 0, 0, WHITE);
                DrawTextureRec(powrot_button, sourceRecPowrot, { powrotBounds.x, powrotBounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodaj, { dodajBounds.x, dodajBounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodaj1, { dodaj1Bounds.x, dodaj1Bounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodaj2, { dodaj2Bounds.x, dodaj2Bounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodaj3, { dodaj3Bounds.x, dodaj3Bounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodaj4, { dodaj4Bounds.x, dodaj4Bounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodaj5, { dodaj5Bounds.x, dodaj5Bounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodaj6, { dodaj6Bounds.x, dodaj6Bounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodaj7, { dodaj7Bounds.x, dodaj7Bounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodaj8, { dodaj8Bounds.x, dodaj8Bounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodaj9, { dodaj9Bounds.x, dodaj9Bounds.y }, WHITE);

                DrawTextureRec(dodaj_button, sourceRecDodajL, { dodajLBounds.x, dodajLBounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodajL1, { dodajL1Bounds.x, dodajL1Bounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodajL2, { dodajL2Bounds.x, dodajL2Bounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodajL3, { dodajL3Bounds.x, dodajL3Bounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodajL4, { dodajL4Bounds.x, dodajL4Bounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodajL5, { dodajL5Bounds.x, dodajL5Bounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodajL6, { dodajL6Bounds.x, dodajL6Bounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodajL7, { dodajL7Bounds.x, dodajL7Bounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodajL8, { dodajL8Bounds.x, dodajL8Bounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodajAM, { dodajAMBounds.x, dodajAMBounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodajAM1, { dodajAM1Bounds.x, dodajAM1Bounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodajAM2, { dodajAM2Bounds.x, dodajAM2Bounds.y }, WHITE);
                DrawTextureRec(dodaj_button, sourceRecDodajAM3, { dodajAM3Bounds.x, dodajAM3Bounds.y }, WHITE);

                DrawTextureRec(pusty_button, sourceRecPusty, { pustyBounds.x, pustyBounds.y }, WHITE);

                //JG>
                for (int i = 0; i < 2; i++) {
                    switch (i) {
                    case 0:
                        if (licznik - 1 < 0 || licznik - 1 > 8 || !(spr[licznik - 1].S_rodzaj == 'r' || spr[licznik - 1].S_rodzaj == 'l') || !(Usys[0] == 'i' || Usys[1] == 'i')) {
                            DrawTexturePro(sta_dzialo, { 0,0,20.0,20.0 }, JG_P[i].DeRec, { 0.0, 0.0 }, 0.0, DARKGRAY);
                            spr[licznik - 1].S_inteligencja = false;//dodatkowa wizualizacja i kontrola
                        }
                        else {
                            if (JG_P[i].dot) DrawTexturePro(sta_dzialo, { 0,0,20.0,20.0 }, JG_P[i].DeRec, { 0.0, 0.0 }, 0.0, BLUE);
                            else {
                                if (spr[licznik - 1].S_inteligencja) DrawTexturePro(sta_dzialo, { 0,0,20.0,20.0 }, JG_P[i].DeRec, { 0.0, 0.0 }, 0.0, DARKBLUE);
                                else DrawTexturePro(sta_dzialo, { 0,0,20.0,20.0 }, JG_P[i].DeRec, { 0.0, 0.0 }, 0.0, WHITE);
                            }

                            if (!spr[licznik - 1].S_inteligencja) {//cennik
                                if (spr[licznik - 1].S_rodzaj == 'r') DrawText("-1250", JG_P[i].DeRec.x + 0.0, JG_P[i].DeRec.y + 50.0, 20, WHITE);
                                else if (spr[licznik - 1].S_rodzaj == 'l') DrawText("-750", JG_P[i].DeRec.x + 0.0, JG_P[i].DeRec.y + 50.0, 20, WHITE);
                            }
                            else {
                                if (spr[licznik - 1].S_rodzaj == 'r') DrawText("+1250", JG_P[i].DeRec.x + 0.0, JG_P[i].DeRec.y + 50.0, 20, WHITE);
                                else if (spr[licznik - 1].S_rodzaj == 'l') DrawText("+750", JG_P[i].DeRec.x + 0.0, JG_P[i].DeRec.y + 50.0, 20, WHITE);
                            }
                        }
                        DrawText("I", JG_P[i].DeRec.x + 25.0, JG_P[i].DeRec.y + 25.0, 20, WHITE);
                        break;
                    case 1:
                        if (licznik - 1 < 0 || licznik - 1 > 8 || spr[licznik - 1].S_typ == 'p' || (spr[licznik - 1].S_rodzaj == 'l' && spr[licznik - 1].S_inteligencja)) {
                            DrawTexturePro(sta_dzialo, { 0,0,20.0,20.0 }, JG_P[i].DeRec, { 0.0, 0.0 }, 0.0, DARKGRAY);
                            DrawText("?", JG_P[i].DeRec.x + 25.0, JG_P[i].DeRec.y + 25.0, 20, WHITE);//testy
                        }
                        else {
                            if (JG_P[i].dot) DrawTexturePro(sta_dzialo, { 0,0,20.0,20.0 }, JG_P[i].DeRec, { 0.0, 0.0 }, 0.0, BLUE);
                            else {
                                DrawTexturePro(sta_dzialo, { 0,0,20.0,20.0 }, JG_P[i].DeRec, { 0.0, 0.0 }, 0.0, WHITE);
                            }
                            DrawText(TextFormat("%c", spr[licznik - 1].klawisz), JG_P[i].DeRec.x + 25.0, JG_P[i].DeRec.y + 25.0, 20, WHITE);//testy
                        }
                        break;
                    default:
                        break;
                    }
                }
                DrawTexturePro(ufo, { 0,0,100.0,100.0 }, { OknoSzer / 5.0 * 3.0 - 300.0, OknoWys / 5.0 * 4.0, 50.0, 50.0 }, { 0.0, 0.0 }, 0.0, WHITE);
                DrawText(TextFormat("%c", Usys[1]), OknoSzer / 5.0 * 3.0 - 300.0 + 25.0, OknoWys / 5.0 * 4.0, 20, WHITE);//testy
                DrawTexturePro(ufo, { 0,0,100.0,100.0 }, { OknoSzer / 5.0 * 3.0 - 75.0 - 300.0, OknoWys / 5.0 * 4.0, 50.0, 50.0 }, { 0.0, 0.0 }, 0.0, WHITE);
                DrawText(TextFormat("%c", Usys[0]), OknoSzer / 5.0 * 3.0 - 75.0 - 300.0 + 25.0, OknoWys / 5.0 * 4.0, 20, WHITE);//testy//<JG

                DrawText(TextFormat("%d", budzet), OknoSzer / 1.5 - 190.0, OknoWys / 8.0 * 0.9 - 5.0, 40, GREEN);//testy
                DrawText(TextFormat("%d", UFO.U_ladownosc - UFO.U_ladunek), OknoSzer / 1.5 + 20.0, OknoWys / 8.0 * 0.9 - 5.0, 40, GREEN);//testy

                //Amunicja posiadana
                DrawText(TextFormat("%d", UFO.U_lek_pociski), OknoSzer / 2.0 - 100.0, OknoWys / 10.0 - 58.0, 24, GREEN);//testy
                DrawText(TextFormat("%d", UFO.U_cie_pociski), OknoSzer / 2.0 - 100.0, OknoWys / 10.0 - 32.0, 24, GREEN);//testy
                DrawText(TextFormat("%d", UFO.U_akumulatory), OknoSzer / 2.0 - 100.0, OknoWys / 10.0 - 5.0, 24, GREEN);//testy
                DrawText(TextFormat("%d", UFO.U_rakiety), OknoSzer / 2.0 - 100.0, OknoWys / 10.0 + 20.0, 24, GREEN);//testy

                float rotacja = 0;

                for (int i = 0; i < licznik; i++)
                {
                    Texture2D bron = dzi1;
                    switch (wybrany_p[i])
                    {
                    case 'd':
                        bron = dzi1;
                        break;
                    case 'D':
                        bron = dzi_o;
                        break;
                    case 'k':
                        bron = karab;
                        break;
                    case 'K':
                        bron = karab_o;
                        break;
                    case 'l':
                        bron = laser;
                        break;
                    case 'L':
                        bron = laser_o;
                        break;
                    case 'r':
                        bron = rakiet;
                        break;
                    case 'R':
                        bron = rakiet_o;
                        break;
                    case '#':
                        bron = ref;
                        break;
                    case '$':
                        bron = ref_o;
                        break;
                    case 't':
                        bron = tarcz;
                        break;
                    case 'p':
                        bron = plyt;
                        break;
                    case 'e':
                        bron = plyt_e;
                        break;
                    case '>':
                        bron = odrzut;
                        break;
                    case '<':
                        bron = odrzut_o;
                        break;
                    case 'X':
                        bron = pusty1;
                        break;
                    default: break;
                    }
                    switch (i)
                    {
                    case 0:
                        DrawTextureEx(bron, { screenWidth / 2.0 - 10.0 , screenHeight / 3.0 + 10.0 }, rotacja, 1.0, WHITE);
                        break;
                    case 1:
                        DrawTextureEx(bron, { screenWidth / 2.0 + 160.0 , screenHeight / 3.0 + 25.0 }, rotacja, 1.0, WHITE);
                        break;
                    case 2:
                        DrawTextureEx(bron, { screenWidth / 2.0 + 250.0 , screenHeight / 3.0 + 144.0 }, rotacja, 1.0, WHITE);
                        break;
                    case 3:
                        DrawTextureEx(bron, { screenWidth / 2.0 + 234.0 , screenHeight / 2.0 + 175.0 }, rotacja, 1.0, WHITE);
                        break;
                    case 4:
                        DrawTextureEx(bron, { screenWidth / 2.0 + 100.0 , screenHeight / 2.0 + 270.0 }, rotacja, 1.0, WHITE);
                        break;
                    case 5:
                        DrawTextureEx(bron, { screenWidth / 2.0 - 60.0 , screenHeight / 2.0 + 250 }, rotacja, 1.0, WHITE);
                        break;
                    case 6:
                        DrawTextureEx(bron, { screenWidth / 2.0 - 170.0 , screenHeight / 2.0 + 140.0 }, rotacja, 1.0, WHITE);
                        break;
                    case 7:
                        DrawTextureEx(bron, { screenWidth / 2.0 - 152.0 , screenHeight / 3.0 + 105.0 }, rotacja, 1.0, WHITE);
                        break;
                    default: break;
                    }
                    rotacja += 45;
                }
                EndDrawing();
            }
            btnAction7 = false;
        }
    }

    int rezerwacja_tarcze = 5 * policz_sprzet('t', spr);//potrzebne do oznaczenia rozmiaru tablicy dynamicznej w przechodzacych po niej funkcjach
    Tarcza* tarcze = new Tarcza[rezerwacja_tarcze];

    int rezerwacja_cie_poc = policz_sprzet('d', spr);//potrzebne do oznaczenia rozmiaru tablicy dynamicznej w przechodzacych po niej funkcjach
    CiezkiPocisk* cie_poc = new CiezkiPocisk[rezerwacja_cie_poc];

    int rezerwacja_lek_poc = 12 * policz_sprzet('k', spr);//potrzebne do oznaczenia rozmiaru tablicy dynamicznej w przechodzacych po niej funkcjach
    LekkiPocisk* lek_poc = new LekkiPocisk[rezerwacja_lek_poc];

    int rezerwacja_rak_poc = 2 * policz_sprzet('r', spr);//potrzebne do oznaczenia rozmiaru tablicy dynamicznej w przechodzacych po niej funkcjach
    Rakieta* rak_poc = new Rakieta[rezerwacja_rak_poc];

    UFO.U_inicjuj(spr);//inicjacja danych
    for (int i = 0; i < 8; i++) {
        spr[i].S_inicjuj(false);
    }


    //// wyjdz
    // if (btnAction5) goto koniec;

    //=====================================================
    //=========    Glowny while, program
    //=====================================================


    switch (POZIOM) {//DROGA I WROGOWIE
    default:
    case 1:
        droga = 10000.0;
        Ogniki_maks = 20.0;
        Mysliwce_maks = 0.0;
        Strzelcy_maks = 0.0;
        break;
    case 2:
        droga = 12000.0;
        Ogniki_maks = 40.0;
        Mysliwce_maks = 0.0;
        Strzelcy_maks = 0.0;
        break;
    case 3:
        droga = 13000.0;
        Ogniki_maks = 40.0;
        Mysliwce_maks = 0.0;
        Strzelcy_maks = 0.0;
        break;
    case 4:
        droga = 14000.0;
        Ogniki_maks = 60.0;
        Mysliwce_maks = 0.0;
        Strzelcy_maks = 5.0;
        break;
    case 5:
        droga = 15000.0;
        Ogniki_maks = 100.0;
        Mysliwce_maks = 0.0;
        Strzelcy_maks = 2.0;
        break;

    case 6:
        droga = 16000.0;
        Ogniki_maks = 120.0;
        Mysliwce_maks = 0.0;
        Strzelcy_maks = 10.0;
        break;

    case 7:
        droga = 17000.0;
        Ogniki_maks = 120.0;
        Mysliwce_maks = 2.0;
        Strzelcy_maks = 10.0;
        break;
    case 8:
        droga = 18000.0;
        Ogniki_maks = 200.0;
        Mysliwce_maks = 0.0;
        Strzelcy_maks = 0.0;
        break;
    case 9:
        droga = 30000.0;
        Ogniki_maks = 100.0;
        Mysliwce_maks = 8.0;
        Strzelcy_maks = 20.0;
        break;

    case 10:
        droga = 24000.0;
        Ogniki_maks = 200.0;
        Mysliwce_maks = 12.0;
        Strzelcy_maks = 20.0;
        break;

    }



    UFO.U_inicjuj(spr);//JG>inicjacja danych
    for (int i = 0; i < 8; i++) {
        spr[i].S_inicjuj(false);
    }


    Strzelec* strzelcy = new Strzelec[Strzelcy_maks];//tworzy tablice strzelajacych wrogow
    Mysliwiec* mysliwce = new Mysliwiec[Mysliwce_maks];//tworzy tablice strzelajacych wrogow
    Ognik* ogniki = new Ognik[Ogniki_maks];//tworzy tablice wrogow walczacych w zwarciu
    SPR* strzelcy_spr = new SPR[Strzelcy_maks];//tworzy tablice broni strzelajacych wrogow
    SPR* mysliwce_spr = new SPR[3 * Mysliwce_maks];//tworzy tablice broni mysliwcow
    bool* strzelcy_ster = new bool[Strzelcy_maks];//tworzy tablice sterowania wrogow strzelajacyxh
    bool* mysliwce_ster = new bool[3 * Mysliwce_maks];//tworzy tablice sterowania mysliwcow
    for (int i = 0; i < Strzelcy_maks; i++) {
        strzelcy_ster[i] = false;
    }
    for (int i = 0; i < 3 * Mysliwce_maks; i++) {
        mysliwce_ster[i] = false;
    }

    int mysliwce_tarcze = 5 * Mysliwce_maks;
    Tarcza* M_tarcze = new Tarcza[mysliwce_tarcze];
    CiezkiPocisk* M_cie_poc = new CiezkiPocisk[3 * Mysliwce_maks];
    LekkiPocisk* M_lek_poc = new LekkiPocisk[12 * 3 * Mysliwce_maks];
    Rakieta* W_rak_poc = new Rakieta[6 * Mysliwce_maks + 2 * Strzelcy_maks];

    CiezkiPocisk* WS_cie_poc = new CiezkiPocisk[Strzelcy_maks];
    LekkiPocisk* WS_lek_poc = new LekkiPocisk[12 * Strzelcy_maks];


    switch (POZIOM) {//WROGOWIE NA MAPIE
    default:
    case 1:
        for (int i = 0; i < 10; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 8000, 40 + rand() % (OknoWys + 1), 'z', 'n', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 5; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 8000, 40 + rand() % (OknoWys + 1), 'z', 'c', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 5; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 8000, 40 + rand() % (OknoWys + 1), 'z', 'z', trudnosc, ogniki, Ogniki_maks);
        }

        break;
    case 2:
        for (int i = 0; i < 20; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 9000, 40 + rand() % (OknoWys + 1), 'z', 'r', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 5; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 9000, 40 + rand() % (OknoWys + 1), 'z', 'y', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 5; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 9000, 40 + rand() % (OknoWys + 1), 'z', 'n', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 5; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 9000, 40 + rand() % (OknoWys + 1), 'z', 'c', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 5; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 9000, 40 + rand() % (OknoWys + 1), 'z', 'z', trudnosc, ogniki, Ogniki_maks);
        }

        break;
        ;
    case 3:
        for (int i = 0; i < 20; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 10000, 40 + rand() % (OknoWys + 1), 'z', 'y', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 10; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 10000, 40 + rand() % (OknoWys + 1), 'z', 'z', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 10; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 10000, 40 + rand() % (OknoWys + 1), 'p', 'y', trudnosc, ogniki, Ogniki_maks);
        }

        break;
    case 4:
        for (int i = 0; i < 20; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 12000, 40 + rand() % (OknoWys + 1), 'z', 'c', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 20; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 12000, 40 + rand() % (OknoWys + 1), 'z', 'r', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 10; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 12000, 40 + rand() % (OknoWys + 1), 'a', 'r', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 10; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 12000, 40 + rand() % (OknoWys + 1), 'p', 'r', trudnosc, ogniki, Ogniki_maks);
        }


        for (int i = 0; i < 5; i++) {
            DODAJ_STRZELEC('d', false, OknoSzer + 2000.0 + rand() % 12000, 50 + rand() % (OknoWys + 1), 'z', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }

        break;
    case 5:
        for (int i = 0; i < 30; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 14000, 40 + rand() % (OknoWys + 1), 'z', 'c', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 20; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 14000, 40 + rand() % (OknoWys + 1), 'z', 'y', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 20; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 14000, 40 + rand() % (OknoWys + 1), 'z', 'r', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 20; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 14000, 40 + rand() % (OknoWys + 1), 'z', 'n', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 10; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 14000, 40 + rand() % (OknoWys + 1), 'z', 'z', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 2; i++) {
            DODAJ_STRZELEC('k', false, OknoSzer + 2000.0 + rand() % 12000, 50 + rand() % (OknoWys + 1), 'z', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }
        break;
    case 6:
        for (int i = 0; i < 60; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 15000, 40 + rand() % (OknoWys + 1), 'z', 'n', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 60; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 15000, 40 + rand() % (OknoWys + 1), 'z', 'r', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 2; i++) {
            DODAJ_STRZELEC('l', false, OknoSzer + 2000.0 + rand() % 15000, 50 + rand() % (OknoWys + 1), 'z', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }
        for (int i = 0; i < 2; i++) {
            DODAJ_STRZELEC('k', false, OknoSzer + 2000.0 + rand() % 15000, 50 + rand() % (OknoWys + 1), 's', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }
        for (int i = 0; i < 2; i++) {
            DODAJ_STRZELEC('d', false, OknoSzer + 2000.0 + rand() % 15000, 50 + rand() % (OknoWys + 1), 's', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }
        for (int i = 0; i < 2; i++) {
            DODAJ_STRZELEC('k', false, OknoSzer + 2000.0 + rand() % 15000, 50 + rand() % (OknoWys + 1), 'z', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }
        for (int i = 0; i < 2; i++) {
            DODAJ_STRZELEC('d', false, OknoSzer + 2000.0 + rand() % 15000, 50 + rand() % (OknoWys + 1), 'z', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }
        break;
    case 7:
        for (int i = 0; i < 60; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 15000, 40 + rand() % (OknoWys + 1), 'z', 'y', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 60; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 15000, 40 + rand() % (OknoWys + 1), 'z', 'c', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 2; i++) {
            DODAJ_STRZELEC('l', false, OknoSzer + 2000.0 + rand() % 15000, 50 + rand() % (OknoWys + 1), 'z', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }
        for (int i = 0; i < 2; i++) {
            DODAJ_STRZELEC('k', false, OknoSzer + 2000.0 + rand() % 15000, 50 + rand() % (OknoWys + 1), 'n', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }
        for (int i = 0; i < 2; i++) {
            DODAJ_STRZELEC('d', false, OknoSzer + 2000.0 + rand() % 15000, 50 + rand() % (OknoWys + 1), 'n', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }
        for (int i = 0; i < 2; i++) {
            DODAJ_STRZELEC('k', false, OknoSzer + 2000.0 + rand() % 15000, 50 + rand() % (OknoWys + 1), 'z', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }
        for (int i = 0; i < 2; i++) {
            DODAJ_STRZELEC('d', false, OknoSzer + 2000.0 + rand() % 15000, 50 + rand() % (OknoWys + 1), 'z', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }
        for (int i = 0; i < 2; i++) {
            DODAJ_MYSLIWIEC('k', false, 'k', false, '0', false, OknoSzer + 5000.0 + rand() % 18000, 50 + rand() % (OknoWys + 1), 'z', trudnosc, mysliwce_spr, mysliwce, Mysliwce_maks);
        }

        break;
    case 8:
        for (int i = 0; i < 50; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 17000, 40 + rand() % (OknoWys + 1), 'z', 'y', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 50; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 17000, 40 + rand() % (OknoWys + 1), 'z', 'n', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 50; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 17000, 40 + rand() % (OknoWys + 1), 'z', 'r', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 5; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 17000, 40 + rand() % (OknoWys + 1), 'a', 'r', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 5; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 17000, 40 + rand() % (OknoWys + 1), 'a', 'n', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 5; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 17000, 40 + rand() % (OknoWys + 1), 'a', 'y', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 5; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 17000, 40 + rand() % (OknoWys + 1), 'a', 'z', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 10; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 17000, 40 + rand() % (OknoWys + 1), 'p', 'r', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 5; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 17000, 40 + rand() % (OknoWys + 1), 'x', 'n', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 5; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 17000, 40 + rand() % (OknoWys + 1), 'p', 'z', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 10; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 17000, 40 + rand() % (OknoWys + 1), 'a', 'c', trudnosc, ogniki, Ogniki_maks);
        }
        break;
    case 9:
        for (int i = 0; i < 100; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 29000, 40 + rand() % (OknoWys + 1), 'a', 'c', trudnosc, ogniki, Ogniki_maks);
        }

        for (int i = 0; i < 2; i++) {
            DODAJ_MYSLIWIEC('l', false, 'l', false, '0', true, OknoSzer + 4000.0 + rand() % 34000, 50 + rand() % (OknoWys + 1), 'z', trudnosc, mysliwce_spr, mysliwce, Mysliwce_maks);
        }
        for (int i = 0; i < 2; i++) {
            DODAJ_MYSLIWIEC('k', false, 'k', false, '0', true, OknoSzer + 4000.0 + rand() % 34000, 50 + rand() % (OknoWys + 1), 's', trudnosc, mysliwce_spr, mysliwce, Mysliwce_maks);
        }
        for (int i = 0; i < 2; i++) {
            DODAJ_MYSLIWIEC('d', false, 'd', false, '0', true, OknoSzer + 4000.0 + rand() % 34000, 50 + rand() % (OknoWys + 1), 'o', trudnosc, mysliwce_spr, mysliwce, Mysliwce_maks);
        }
        for (int i = 0; i < 2; i++) {
            DODAJ_MYSLIWIEC('d', false, 'd', false, 'd', true, OknoSzer + 4000.0 + rand() % 34000, 50 + rand() % (OknoWys + 1), 'n', trudnosc, mysliwce_spr, mysliwce, Mysliwce_maks);
        }

        for (int i = 0; i < 8; i++) {
            DODAJ_STRZELEC('k', false, OknoSzer + 2000.0 + rand() % 27000, 50 + rand() % (OknoWys + 1), 'z', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }
        for (int i = 0; i < 8; i++) {
            DODAJ_STRZELEC('d', false, OknoSzer + 2000.0 + rand() % 27000, 50 + rand() % (OknoWys + 1), 'z', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }
        for (int i = 0; i < 2; i++) {
            DODAJ_STRZELEC('r', false, OknoSzer + 2000.0 + rand() % 27000, 50 + rand() % (OknoWys + 1), 's', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }
        for (int i = 0; i < 2; i++) {
            DODAJ_STRZELEC('k', false, OknoSzer + 2000.0 + rand() % 27000, 50 + rand() % (OknoWys + 1), 'n', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }
        break;

    case 10:
        for (int i = 0; i < 50; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 5000, 40 + rand() % (OknoWys + 1), 'a', 'z', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 50; i++) {
            DODAJ_OGNIK(OknoSzer + 2000 + rand() % 5000, 40 + rand() % (OknoWys + 1), 'a', 'y', trudnosc, ogniki, Ogniki_maks);
        }

        for (int i = 0; i < 5; i++) {
            DODAJ_STRZELEC('k', false, OknoSzer + 2000.0 + rand() % 20000, 50 + rand() % (OknoWys + 1), 'n', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }

        for (int i = 0; i < 5; i++) {
            DODAJ_STRZELEC('d', false, OknoSzer + 2000.0 + rand() % 20000, 50 + rand() % (OknoWys + 1), 's', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }

        for (int i = 0; i < 5; i++) {
            DODAJ_STRZELEC('l', false, OknoSzer + 2000.0 + rand() % 20000, 50 + rand() % (OknoWys + 1), 'n', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }

        for (int i = 0; i < 3; i++) {
            DODAJ_STRZELEC('r', false, OknoSzer + 2000.0 + rand() % 20000, 50 + rand() % (OknoWys + 1), 's', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }

        for (int i = 0; i < 2; i++) {
            DODAJ_STRZELEC('r', true, OknoSzer + 2000.0 + rand() % 20000, 50 + rand() % (OknoWys + 1), 's', trudnosc, strzelcy_spr, strzelcy, Strzelcy_maks);
        }

        for (int i = 0; i < 20; i++) {
            DODAJ_OGNIK(OknoSzer + 7000.0 + rand() % 5000, 40 + rand() % (OknoWys + 1), 'x', 'c', trudnosc, ogniki, Ogniki_maks);
        }

        for (int i = 0; i < 50; i++) {
            DODAJ_OGNIK(OknoSzer + 12000.0 + rand() % 5000, 40 + rand() % (OknoWys + 1), 'r', 'z', trudnosc, ogniki, Ogniki_maks);
        }
        for (int i = 0; i < 50; i++) {
            DODAJ_OGNIK(OknoSzer + 12000.0 + rand() % 5000, 40 + rand() % (OknoWys + 1), 'n', 'y', trudnosc, ogniki, Ogniki_maks);
        }

        for (int i = 0; i < 20; i++) {
            DODAJ_OGNIK(OknoSzer + 17000.0 + rand() % 5000, 40 + rand() % (OknoWys + 1), 'x', 'c', trudnosc, ogniki, Ogniki_maks);
        }

        for (int i = 0; i < 2; i++) {
            DODAJ_MYSLIWIEC('k', false, 'k', false, 'd', false, OknoSzer + 2000.0 + rand() % 10000, 50 + rand() % (OknoWys + 1), 'z', trudnosc, mysliwce_spr, mysliwce, Mysliwce_maks);
        }

        for (int i = 0; i < 2; i++) {
            DODAJ_MYSLIWIEC('k', false, 'k', false, 'r', true, OknoSzer + 12000.0 + rand() % 10000, 50 + rand() % (OknoWys + 1), 'z', trudnosc, mysliwce_spr, mysliwce, Mysliwce_maks);
        }

        for (int i = 0; i < 2; i++) {
            DODAJ_MYSLIWIEC('l', false, 'l', false, 'l', false, OknoSzer + 22000.0 + rand() % 10000, 50 + rand() % (OknoWys + 1), 'z', trudnosc, mysliwce_spr, mysliwce, Mysliwce_maks);
        }

        for (int i = 0; i < 4; i++) {
            DODAJ_MYSLIWIEC('l', false, 'l', false, 'l', false, OknoSzer + 22000.0 + rand() % 10000, 50 + rand() % (OknoWys + 1), 's', trudnosc, mysliwce_spr, mysliwce, Mysliwce_maks);
        }

        for (int i = 0; i < 2; i++) {
            DODAJ_MYSLIWIEC('r', false, 'r', false, 'r', false, OknoSzer + 22000.0 + rand() % 10000, 50 + rand() % (OknoWys + 1), 'n', trudnosc, mysliwce_spr, mysliwce, Mysliwce_maks);
        }

        break;//KONIEC POZIOM 10

    }



    w_wynik = POZIOM * 100 + 2 * (int)trudnosc;//JG<

    // wyjdz
    if (btnAction5 || UFO.U_energia < TOL || UFO.U_korpus < TOL) {
        for (int i = 0; i < 3 * Mysliwce_maks; i++) {
            UnloadSound(mysliwce_spr[i].S_sound_atak);
        }
        for (int i = 0; i < Strzelcy_maks; i++) {
            UnloadSound(strzelcy_spr[i].S_sound_atak);
        }
        delete mysliwce_spr;
        delete strzelcy_spr;
        delete mysliwce;
        delete strzelcy;
        delete ogniki;
        delete M_cie_poc;
        delete M_lek_poc;
        delete M_tarcze;
        delete W_rak_poc;
        delete WS_lek_poc;
        delete WS_cie_poc;
        goto koniec;
    }
    rozgrywka = true;
    SetTargetFPS(60);//liczba klatek na sekunde
    //--------------------------------------------------------------------------------------

    while (!WindowShouldClose() && rozgrywka)    // Wylacza przy ESC lub X przycisk
    {
        // uruchamia sie gdy przycisk graj zostal wcisniety
        if (btnAction)
        {
            //Pausa
            Klaw_aktualizuj(Klaw);
            if (IsKeyPressed('P'))
            {
                if (pausa == 0)
                {
                    pausa = 1;
                }
                else
                    pausa = 0;
            }

            if (pausa == 0)
            {
                UFO.U_aktualizuj(Usys, spr);//dynamiczna aktualizacja danych; U


                double** strzelcy_x = new double* [Strzelcy_maks];//przekazanie wskaznikow do funkcji aktualizujacej - strzelcy
                double** strzelcy_y = new double* [Strzelcy_maks];
                double** strzelcy_r = new double* [Strzelcy_maks];
                double** strzelcy_w = new double* [Strzelcy_maks];
                double** strzelcy_p = new double* [Strzelcy_maks];
                char** strzelcy_u = new char* [Strzelcy_maks];
                char** strzelcy_a = new char* [Strzelcy_maks];
                for (int i = 0; i < Strzelcy_maks; i++) {
                    strzelcy_x[i] = (&strzelcy[i].WS_x);
                    strzelcy_y[i] = (&strzelcy[i].WS_y);
                    strzelcy_r[i] = (&strzelcy[i].WS_r);
                    strzelcy_w[i] = (&strzelcy[i].WS_w);
                    strzelcy_p[i] = (&strzelcy[i].WS_pancerz);
                    strzelcy_u[i] = (&strzelcy[i].WS_ukryty);
                    strzelcy_a[i] = (&strzelcy[i].WS_aktywnosc);
                }
                double** m_spr_x = new double* [3 * Mysliwce_maks];//przekazanie wskaznikow do funkcji aktualizujacej - mysliwce - spr
                double** m_spr_y = new double* [3 * Mysliwce_maks];
                double** m_spr_w = new double* [3 * Mysliwce_maks];
                char** m_spr_t = new char* [3 * Mysliwce_maks];
                char** m_spr_r = new char* [3 * Mysliwce_maks];
                char** m_spr_a = new char* [3 * Mysliwce_maks];
                for (int i = 0; i < 3 * Mysliwce_maks; i++) {
                    m_spr_x[i] = (&mysliwce_spr[i].T_x);
                    m_spr_y[i] = (&mysliwce_spr[i].T_y);
                    m_spr_w[i] = (&mysliwce_spr[i].S_w);
                    m_spr_t[i] = (&mysliwce_spr[i].S_typ);
                    m_spr_r[i] = (&mysliwce_spr[i].S_rodzaj);
                    m_spr_a[i] = (&mysliwce_spr[i].S_akcja);
                }
                double** u_spr_x = new double* [8];//przekazanie wskaznikow do funkcji aktualizujacej - ufo - spr
                double** u_spr_y = new double* [8];
                double** u_spr_w = new double* [8];
                char** u_spr_t = new char* [8];
                char** u_spr_r = new char* [8];
                char** u_spr_a = new char* [8];
                for (int i = 0; i < 8; i++) {
                    u_spr_x[i] = (&spr[i].S_x);
                    u_spr_y[i] = (&spr[i].S_y);
                    u_spr_w[i] = (&spr[i].S_w);
                    u_spr_t[i] = (&spr[i].S_typ);
                    u_spr_r[i] = (&spr[i].S_rodzaj);
                    u_spr_a[i] = (&spr[i].S_akcja);
                }
                double** ogniki_x = new double* [Ogniki_maks];//przekazanie wskaznikow do funkcji aktualizujacej - ogniki
                double** ogniki_y = new double* [Ogniki_maks];
                double** ogniki_r = new double* [Ogniki_maks];
                double** ogniki_w = new double* [Ogniki_maks];
                double** ogniki_p = new double* [Ogniki_maks];
                char** ogniki_u = new char* [Ogniki_maks];
                char** ogniki_a = new char* [Ogniki_maks];
                char** ogniki_charakter = new char* [Ogniki_maks];
                char** ogniki_kolor = new char* [Ogniki_maks];
                int** ogniki_sp = new int* [Ogniki_maks];
                for (int i = 0; i < Ogniki_maks; i++) {
                    ogniki_x[i] = (&ogniki[i].W_x);
                    ogniki_y[i] = (&ogniki[i].W_y);
                    ogniki_r[i] = (&ogniki[i].W_r);
                    ogniki_w[i] = (&ogniki[i].W_w);
                    ogniki_p[i] = (&ogniki[i].W_pancerz);
                    ogniki_u[i] = (&ogniki[i].W_ukryty);
                    ogniki_a[i] = (&ogniki[i].W_aktywnosc);
                    ogniki_charakter[i] = (&ogniki[i].W_charakter);
                    ogniki_kolor[i] = (&ogniki[i].W_kolor);
                    ogniki_sp[i] = (&ogniki[i].W_specjalne);
                }
                double** mysliwce_x = new double* [Mysliwce_maks];//Mysliwce
                double** mysliwce_y = new double* [Mysliwce_maks];
                double** mysliwce_r = new double* [Mysliwce_maks];
                double** mysliwce_w = new double* [Mysliwce_maks];
                double** mysliwce_p = new double* [Mysliwce_maks];
                char** mysliwce_u = new char* [Mysliwce_maks];
                char** mysliwce_a = new char* [Mysliwce_maks];
                for (int i = 0; i < Mysliwce_maks; i++) {
                    mysliwce_x[i] = (&mysliwce[i].WM_x);
                    mysliwce_y[i] = (&mysliwce[i].WM_y);
                    mysliwce_r[i] = (&mysliwce[i].WM_r);
                    mysliwce_w[i] = (&mysliwce[i].WM_w);
                    mysliwce_p[i] = (&mysliwce[i].WM_pancerz);
                    mysliwce_u[i] = (&mysliwce[i].WM_ukryty);
                    mysliwce_a[i] = (&mysliwce[i].WM_aktywnosc);
                }

                /*if(droga < TOL) gracz.wyniki[POZIOM - 1] = w_wynik;
                goto koniec;*/
                for (int i = 0; i < 8; i++) {//SPRZET UFO
                    if (spr[i].S_rodzaj != 't' && spr[i].S_rodzaj != 'r') spr[i].S_aktualizuj(Klaw, UFO.U_x, UFO.U_y, &UFO.U_korpus, UFO.U_energia, mysliwce_spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, Strzelcy_maks, M_tarcze, mysliwce_tarcze, cie_poc, &UFO.U_cie_pociski, rezerwacja_cie_poc, lek_poc, &UFO.U_lek_pociski, rezerwacja_lek_poc, W_rak_poc, &UFO.U_rakiety, 6 * Mysliwce_maks + 2 * Strzelcy_maks);
                    else {
                        if (spr[i].S_rodzaj != 'r') spr[i].S_aktualizuj(Klaw, UFO.U_x, UFO.U_y, &UFO.U_korpus, UFO.U_energia, mysliwce_spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, Strzelcy_maks, tarcze, rezerwacja_tarcze, cie_poc, &UFO.U_cie_pociski, rezerwacja_cie_poc, lek_poc, &UFO.U_lek_pociski, rezerwacja_lek_poc, W_rak_poc, &UFO.U_rakiety, 6 * Mysliwce_maks + 2 * Strzelcy_maks);
                        else spr[i].S_aktualizuj(Klaw, UFO.U_x, UFO.U_y, &UFO.U_korpus, UFO.U_energia, mysliwce_spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, Strzelcy_maks, M_tarcze, mysliwce_tarcze, cie_poc, &UFO.U_cie_pociski, rezerwacja_cie_poc, lek_poc, &UFO.U_lek_pociski, rezerwacja_lek_poc, rak_poc, &UFO.U_rakiety, rezerwacja_rak_poc);
                    }
                }
                for (int i = 0; i < rezerwacja_tarcze; i++) {//TARCZE
                    if (tarcze[i].T_aktywna) tarcze[i].T_aktualizuj(UFO.U_x, UFO.U_y);
                }
                for (int i = 0; i < rezerwacja_cie_poc; i++) {//CIEZKIE POCISKI
                    if (cie_poc[i].CP_aktywny) cie_poc[i].CP_aktualizuj(UFO.U_x, UFO.U_y, &UFO.U_korpus, W_rak_poc, 6 * Mysliwce_maks + 2 * Strzelcy_maks, M_tarcze, mysliwce_tarcze, m_spr_x, m_spr_y, m_spr_w, m_spr_t, m_spr_r, m_spr_a, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, Strzelcy_maks);
                }
                for (int i = 0; i < rezerwacja_lek_poc; i++) {//LEKKIE POCISKI
                    if (lek_poc[i].LP_aktywny) lek_poc[i].LP_aktualizuj(UFO.U_x, UFO.U_y, &UFO.U_korpus, W_rak_poc, 6 * Mysliwce_maks + 2 * Strzelcy_maks, M_tarcze, mysliwce_tarcze, m_spr_x, m_spr_y, m_spr_w, m_spr_t, m_spr_r, m_spr_a, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, Strzelcy_maks);
                }
                for (int i = 0; i < rezerwacja_rak_poc; i++) {//RAKIETY
                    if (rak_poc[i].RP_aktywna != 'z') rak_poc[i].RP_aktualizuj(&w_wynik, UFO.U_predkosc_tla, UFO.U_x, UFO.U_y, &UFO.U_korpus, rak_poc, rezerwacja_rak_poc, tarcze, rezerwacja_tarcze, u_spr_x, u_spr_y, u_spr_w, u_spr_t, u_spr_r, u_spr_a, W_rak_poc, 6 * Mysliwce_maks + 2 * Strzelcy_maks, M_tarcze, mysliwce_tarcze, m_spr_x, m_spr_y, m_spr_w, m_spr_t, m_spr_r, m_spr_a, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, Strzelcy_maks);
                }

                for (int i = 0; i < Strzelcy_maks; i++) {//aktualizacja - strzelcy
                    if (strzelcy[i].WS_aktywnosc != 'z') {
                        strzelcy[i].WS_aktualizuj(&w_wynik, strzelcy_ster, UFO.U_x, UFO.U_y, UFO.U_predkosc_tla, strzelcy_spr);
                        if (strzelcy_spr[i].S_rodzaj != 'r') strzelcy_spr[i].S_aktualizuj(strzelcy_ster, UFO.U_x, UFO.U_y, &UFO.U_korpus, 10000.0, spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, Strzelcy_maks, tarcze, rezerwacja_tarcze, WS_cie_poc, &UFO.U_cie_pociski, Strzelcy_maks, WS_lek_poc, &UFO.U_lek_pociski, 12 * Strzelcy_maks, rak_poc, &UFO.U_rakiety, rezerwacja_rak_poc);
                        else strzelcy_spr[i].S_aktualizuj(strzelcy_ster, UFO.U_x, UFO.U_y, &UFO.U_korpus, 10000.0, spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, Strzelcy_maks, tarcze, rezerwacja_tarcze, WS_cie_poc, &UFO.U_cie_pociski, Strzelcy_maks, WS_lek_poc, &UFO.U_lek_pociski, 12 * Strzelcy_maks, W_rak_poc, &UFO.U_rakiety, 6 * Mysliwce_maks + 2 * Strzelcy_maks);
                    }
                }

                for (int i = 0; i < Mysliwce_maks; i++) {//aktualizacja - mysliwce
                    if (mysliwce[i].WM_aktywnosc != 'z') {
                        mysliwce[i].WM_aktualizuj(&w_wynik, mysliwce_ster, UFO.U_x, UFO.U_y, UFO.U_predkosc_tla, mysliwce_spr);
                        if (mysliwce_spr[3 * i].S_rodzaj != 't' && mysliwce_spr[3 * i].S_rodzaj != 'r') mysliwce_spr[3 * i].S_aktualizuj(mysliwce_ster, UFO.U_x, UFO.U_y, &UFO.U_korpus, 10000.0, spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, Strzelcy_maks, tarcze, rezerwacja_tarcze, M_cie_poc, &UFO.U_cie_pociski, (3 * Mysliwce_maks), M_lek_poc, &UFO.U_lek_pociski, (12 * 3 * Mysliwce_maks), rak_poc, &UFO.U_rakiety, rezerwacja_rak_poc);
                        else {
                            if (mysliwce_spr[3 * i].S_rodzaj != 'r') mysliwce_spr[3 * i].S_aktualizuj(mysliwce_ster, UFO.U_x, UFO.U_y, &UFO.U_korpus, 10000.0, spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, Strzelcy_maks, M_tarcze, 5 * Mysliwce_maks, M_cie_poc, &UFO.U_cie_pociski, (3 * Mysliwce_maks), M_lek_poc, &UFO.U_lek_pociski, (12 * 3 * Mysliwce_maks), rak_poc, &UFO.U_rakiety, rezerwacja_rak_poc);
                            else mysliwce_spr[3 * i].S_aktualizuj(mysliwce_ster, UFO.U_x, UFO.U_y, &UFO.U_korpus, 10000.0, spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, Strzelcy_maks, tarcze, rezerwacja_tarcze, M_cie_poc, &UFO.U_cie_pociski, (3 * Mysliwce_maks), M_lek_poc, &UFO.U_lek_pociski, (12 * 3 * Mysliwce_maks), W_rak_poc, &UFO.U_rakiety, 6 * Mysliwce_maks + 2 * Strzelcy_maks);
                        }
                        if (mysliwce_spr[3 * i + 1].S_rodzaj != 't' && mysliwce_spr[3 * i + 1].S_rodzaj != 'r') mysliwce_spr[3 * i + 1].S_aktualizuj(mysliwce_ster, UFO.U_x, UFO.U_y, &UFO.U_korpus, 10000.0, spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, Strzelcy_maks, tarcze, rezerwacja_tarcze, M_cie_poc, &UFO.U_cie_pociski, (3 * Mysliwce_maks), M_lek_poc, &UFO.U_lek_pociski, (12 * 3 * Mysliwce_maks), rak_poc, &UFO.U_rakiety, rezerwacja_rak_poc);
                        else {
                            if (mysliwce_spr[3 * i + 1].S_rodzaj != 'r') mysliwce_spr[3 * i + 1].S_aktualizuj(mysliwce_ster, UFO.U_x, UFO.U_y, &UFO.U_korpus, 10000.0, spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, Strzelcy_maks, M_tarcze, 5 * Mysliwce_maks, M_cie_poc, &UFO.U_cie_pociski, (3 * Mysliwce_maks), M_lek_poc, &UFO.U_lek_pociski, (12 * 3 * Mysliwce_maks), rak_poc, &UFO.U_rakiety, rezerwacja_rak_poc);
                            else mysliwce_spr[3 * i + 1].S_aktualizuj(mysliwce_ster, UFO.U_x, UFO.U_y, &UFO.U_korpus, 10000.0, spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, Strzelcy_maks, tarcze, rezerwacja_tarcze, M_cie_poc, &UFO.U_cie_pociski, (3 * Mysliwce_maks), M_lek_poc, &UFO.U_lek_pociski, (12 * 3 * Mysliwce_maks), W_rak_poc, &UFO.U_rakiety, 6 * Mysliwce_maks + 2 * Strzelcy_maks);
                        }
                        if (mysliwce_spr[3 * i + 2].S_rodzaj != 't' && mysliwce_spr[3 * i + 2].S_rodzaj != 'r') mysliwce_spr[3 * i + 2].S_aktualizuj(mysliwce_ster, UFO.U_x, UFO.U_y, &UFO.U_korpus, 10000.0, spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, Strzelcy_maks, tarcze, rezerwacja_tarcze, M_cie_poc, &UFO.U_cie_pociski, (3 * Mysliwce_maks), M_lek_poc, &UFO.U_lek_pociski, (12 * 3 * Mysliwce_maks), rak_poc, &UFO.U_rakiety, rezerwacja_rak_poc);
                        else {
                            if (mysliwce_spr[3 * i + 2].S_rodzaj != 'r') mysliwce_spr[3 * i + 2].S_aktualizuj(mysliwce_ster, UFO.U_x, UFO.U_y, &UFO.U_korpus, 10000.0, spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, Strzelcy_maks, M_tarcze, 5 * Mysliwce_maks, M_cie_poc, &UFO.U_cie_pociski, (3 * Mysliwce_maks), M_lek_poc, &UFO.U_lek_pociski, (12 * 3 * Mysliwce_maks), rak_poc, &UFO.U_rakiety, rezerwacja_rak_poc);
                            else mysliwce_spr[3 * i + 2].S_aktualizuj(mysliwce_ster, UFO.U_x, UFO.U_y, &UFO.U_korpus, 10000.0, spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, Strzelcy_maks, tarcze, rezerwacja_tarcze, M_cie_poc, &UFO.U_cie_pociski, (3 * Mysliwce_maks), M_lek_poc, &UFO.U_lek_pociski, (12 * 3 * Mysliwce_maks), W_rak_poc, &UFO.U_rakiety, 6 * Mysliwce_maks + 2 * Strzelcy_maks);
                        }
                        /* mysliwce_spr[3 * i + 1].S_aktualizuj(mysliwce_ster, UFO.U_x, UFO.U_y, &UFO.U_korpus, 10000.0, spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, Mysliwce_maks, KOKS, 1, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, Strzelcy_maks, tarcze, rezerwacja_tarcze, M_cie_poc, &UFO.U_cie_pociski, (3 * Mysliwce_maks), M_lek_poc, &UFO.U_lek_pociski, (12 * 3 * Mysliwce_maks), W_rak_poc, &UFO.U_rakiety, 6 * Mysliwce_maks + 2 * Strzelcy_maks);
                         mysliwce_spr[3 * i + 2].S_aktualizuj(mysliwce_ster, UFO.U_x, UFO.U_y, &UFO.U_korpus, 10000.0, spr, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, mysliwce_u, Mysliwce_maks, KOKS, 1, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, ogniki_u, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, strzelcy_u, Strzelcy_maks, tarcze, rezerwacja_tarcze, M_cie_poc, &UFO.U_cie_pociski, (3 * Mysliwce_maks), M_lek_poc, &UFO.U_lek_pociski, (12 * 3 * Mysliwce_maks), W_rak_poc, &UFO.U_rakiety, 6 * Mysliwce_maks + 2 * Strzelcy_maks);*/

                    }
                }

                for (int i = 0; i < Ogniki_maks; i++) {//aktualizacja - ogniki
                    if (ogniki[i].W_aktywnosc != 'z') {
                        ogniki[i].W_aktualizuj(&w_wynik, UFO.U_x, UFO.U_y, &UFO.U_korpus, UFO.U_predkosc_tla, ogniki, Ogniki_maks, 'n', spr, tarcze, rezerwacja_tarcze);
                    }
                }

                for (int i = 0; i < 12 * Strzelcy_maks; i++) {//LEKKIE POCISKI - strzelcy
                    if (WS_lek_poc[i].LP_aktywny) WS_lek_poc[i].LP_aktualizuj(UFO.U_x, UFO.U_y, &UFO.U_korpus, rak_poc, rezerwacja_rak_poc, tarcze, rezerwacja_tarcze, u_spr_x, u_spr_y, u_spr_w, u_spr_t, u_spr_r, u_spr_a, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, Strzelcy_maks);
                }

                for (int i = 0; i < 12 * 3 * Mysliwce_maks; i++) {//LEKKIE POCISKI - mysliwce
                    if (M_lek_poc[i].LP_aktywny) M_lek_poc[i].LP_aktualizuj(UFO.U_x, UFO.U_y, &UFO.U_korpus, rak_poc, rezerwacja_rak_poc, tarcze, rezerwacja_tarcze, u_spr_x, u_spr_y, u_spr_w, u_spr_t, u_spr_r, u_spr_a, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, Strzelcy_maks);
                }

                for (int i = 0; i < Strzelcy_maks; i++) {//CIEZKIE POCISKI - strzelcy
                    if (WS_cie_poc[i].CP_aktywny) WS_cie_poc[i].CP_aktualizuj(UFO.U_x, UFO.U_y, &UFO.U_korpus, rak_poc, rezerwacja_rak_poc, tarcze, rezerwacja_tarcze, u_spr_x, u_spr_y, u_spr_w, u_spr_t, u_spr_r, u_spr_a, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, Strzelcy_maks);
                }

                for (int i = 0; i < 3 * Mysliwce_maks; i++) {//CIEZKIE POCISKI - mysliwce
                    if (M_cie_poc[i].CP_aktywny) M_cie_poc[i].CP_aktualizuj(UFO.U_x, UFO.U_y, &UFO.U_korpus, rak_poc, rezerwacja_rak_poc, tarcze, rezerwacja_tarcze, u_spr_x, u_spr_y, u_spr_w, u_spr_t, u_spr_r, u_spr_a, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, Strzelcy_maks);
                }

                for (int i = 0; i < 6 * Mysliwce_maks + 2 * Strzelcy_maks; i++) {//RAKIETY - wrog
                    if (W_rak_poc[i].RP_aktywna != 'z') W_rak_poc[i].RP_aktualizuj(&w_wynik, UFO.U_predkosc_tla, UFO.U_x, UFO.U_y, &UFO.U_korpus, rak_poc, rezerwacja_rak_poc, tarcze, rezerwacja_tarcze, u_spr_x, u_spr_y, u_spr_w, u_spr_t, u_spr_r, u_spr_a, W_rak_poc, 6 * Mysliwce_maks + 2 * Strzelcy_maks, M_tarcze, mysliwce_tarcze, m_spr_x, m_spr_y, m_spr_w, m_spr_t, m_spr_r, m_spr_a, mysliwce_a, mysliwce_x, mysliwce_y, mysliwce_r, mysliwce_w, mysliwce_p, Mysliwce_maks, ogniki_a, ogniki_charakter, ogniki_kolor, ogniki_sp, ogniki_x, ogniki_y, ogniki_r, ogniki_w, ogniki_p, Ogniki_maks, strzelcy_a, strzelcy_x, strzelcy_y, strzelcy_r, strzelcy_w, strzelcy_p, Strzelcy_maks);
                }
            }


            BeginDrawing();//rysowanie

            ClearBackground(RAYWHITE);
            DrawTexture(tlo, 0, 0, WHITE);//tlo


            UFO.U_DeRec = { (float)UFO.U_x, (float)UFO.U_y , 100 * 1.0f, 100 * 1.0f };//Aktualizuje wycinek ekranu do rysowania

            DrawTexturePro(ufo, UFO.U_SoRec, UFO.U_DeRec, UFO.U_srodek, (float)UFO.U_kat, WHITE);//UFO
            for (int i = 0; i < 8; i++) {//
                spr[i].D_DeRec = { (float)spr[i].S_x, (float)spr[i].S_y , 20, 20 };//to samo dla sprzetu (stacjonarny; co z UFO w UFO.U_DeRec)
                spr[i].O_DeRec = { (float)spr[i].T_x, (float)spr[i].T_y , 20, 20 };//to samo dla sprzetu (obrotowy)
                spr[i].P_DeRec = { (float)(spr[i].S_x), (float)(spr[i].S_y) , 35, 34 };//to samo dla sprzetu (plyty)
                if (spr[i].S_typ == 'd') {//rysuje stacjonarne STACJONARNY SPRZET
                    if (spr[i].S_akcja != 'z') {//jesli nie zniszczony
                        switch (spr[i].S_rodzaj) {//wybiera rodzaj sprzetu
                        case 'k'://KARABIN
                            DrawTexturePro(sta_karabin, spr[i].D_SoRec, spr[i].D_DeRec, spr[i].D_srodek, (float)spr[i].S_k, WHITE);//rysuje sprzet
                            break;
                        case 'd'://DZIALO
                            DrawTexturePro(sta_dzialo, spr[i].D_SoRec, spr[i].D_DeRec, spr[i].D_srodek, (float)spr[i].S_k, WHITE);//rysuje sprzet
                            break;
                        case 'l'://LASER
                            DrawTexturePro(sta_laser, spr[i].D_SoRec, spr[i].D_DeRec, spr[i].D_srodek, (float)spr[i].S_k, WHITE);//rysuje sprzet
                            break;
                        case 'r'://W.RAKIET
                            if (spr[i].S_akcja == 'a' && spr[i].przeladowanie > 270) {
                                DrawTexturePro(sta_wrakiet_on, spr[i].D_SoRec, spr[i].D_DeRec, spr[i].D_srodek, (float)(spr[i].S_k), WHITE);//wlaczony
                            }
                            else DrawTexturePro(sta_wrakiet_off, spr[i].D_SoRec, spr[i].D_DeRec, spr[i].D_srodek, (float)(spr[i].S_k), WHITE);//wylaczony
                            break;
                        case '#'://REFLEKTOR
                            if (spr[i].S_akcja == 'a') {
                                DrawTexturePro(sta_reflektor_on, spr[i].D_SoRec, spr[i].D_DeRec, spr[i].D_srodek, (float)(spr[i].S_k), WHITE);//wlaczony
                            }
                            else DrawTexturePro(sta_reflektor_off, spr[i].D_SoRec, spr[i].D_DeRec, spr[i].D_srodek, (float)(spr[i].S_k), WHITE);//wylaczony
                            break;
                        case '>'://DOPALACZ
                            if (spr[i].S_akcja == 'a') {
                                DrawTexturePro(sta_odrzut_on, spr[i].D_SoRec, spr[i].D_DeRec, spr[i].D_srodek, (float)(spr[i].S_k), WHITE);//wlaczony
                            }
                            else DrawTexturePro(sta_odrzut_off, spr[i].D_SoRec, spr[i].D_DeRec, spr[i].D_srodek, (float)(spr[i].S_k), WHITE);//wylaczony
                            break;
                        case 't'://TARCZA
                            if (spr[i].S_akcja == 'a') {
                                DrawTexturePro(sta_tarcza_on, spr[i].D_SoRec, spr[i].D_DeRec, spr[i].D_srodek, (float)(spr[i].S_k), WHITE);//wlaczony
                            }
                            else DrawTexturePro(sta_tarcza_off, spr[i].D_SoRec, spr[i].D_DeRec, spr[i].D_srodek, (float)(spr[i].S_k), WHITE);//wylaczony
                            break;
                        default:
                            break;
                        }
                    }
                    else DrawTexturePro(pusty, spr[i].D_SoRec, spr[i].D_DeRec, spr[i].D_srodek, (float)spr[i].S_k, WHITE);//rysuje zniszczony (pusty)
                }
                else {
                    if (spr[i].S_typ == 'o') {//OBROTOWE WIEZYCZKI
                        DrawTexturePro(pusty, spr[i].D_SoRec, spr[i].D_DeRec, spr[i].D_srodek, (float)spr[i].S_k, WHITE);//rysuje wciecie na wiezyczke
                        if (spr[i].S_akcja != 'z') {//jesli nie zniszczony
                            switch (spr[i].S_rodzaj) {
                            case 'k'://KARABIN
                                DrawTexturePro(obr_karabin, spr[i].D_SoRec, spr[i].O_DeRec, spr[i].O_srodek, (float)(spr[i].S_k + spr[i].T_k), WHITE);//rysuje wieze
                                break;
                            case 'd'://DZIALO
                                DrawTexturePro(obr_dzialo, spr[i].D_SoRec, spr[i].O_DeRec, spr[i].O_srodek, (float)(spr[i].S_k + spr[i].T_k), WHITE);//rysuje wieze
                                break;
                            case 'l'://LASER
                                DrawTexturePro(obr_laser, spr[i].D_SoRec, spr[i].O_DeRec, spr[i].O_srodek, (float)(spr[i].S_k + spr[i].T_k), WHITE);//rysuje wieze
                                break;
                            case 'r'://W.RAKIET
                                if (spr[i].S_akcja == 'a' && spr[i].przeladowanie > 270) {
                                    DrawTexturePro(obr_wrakiet_on, spr[i].D_SoRec, spr[i].O_DeRec, spr[i].O_srodek, (float)(spr[i].S_k + spr[i].T_k), WHITE);//wlaczony
                                }
                                else DrawTexturePro(obr_wrakiet_off, spr[i].D_SoRec, spr[i].O_DeRec, spr[i].O_srodek, (float)(spr[i].S_k + spr[i].T_k), WHITE);//wylaczony
                                break;
                            case '#'://REFLEKTOR
                                if (spr[i].S_akcja == 'a') {
                                    DrawTexturePro(obr_reflektor_on, spr[i].D_SoRec, spr[i].O_DeRec, spr[i].O_srodek, (float)(spr[i].S_k + spr[i].T_k), WHITE);//wlaczony
                                }
                                else DrawTexturePro(obr_reflektor_off, spr[i].D_SoRec, spr[i].O_DeRec, spr[i].O_srodek, (float)(spr[i].S_k + spr[i].T_k), WHITE);//wylaczony
                                break;
                            case '>'://DOPALACZ
                                if (spr[i].S_akcja == 'a') {
                                    DrawTexturePro(obr_odrzut_on, spr[i].D_SoRec, spr[i].O_DeRec, spr[i].O_srodek, (float)(spr[i].S_k + spr[i].T_k), WHITE);//wlaczony
                                }
                                else DrawTexturePro(obr_odrzut_off, spr[i].D_SoRec, spr[i].O_DeRec, spr[i].O_srodek, (float)(spr[i].S_k + spr[i].T_k), WHITE);//wylaczony
                                break;
                            default:
                                break;
                            }
                        }
                    }
                    else {//PLYTY
                        if (spr[i].S_typ == 'p' && spr[i].S_akcja != 'z') {
                            if (spr[i].S_rodzaj == 'e') DrawTexturePro(ply_energetyczna, spr[i].P_SoRec, spr[i].P_DeRec, spr[i].P_srodek, (float)(spr[i].S_k + 22.5), WHITE);//rysuje plyty
                            else if (spr[i].S_rodzaj == 'p') DrawTexturePro(ply_pancerna, spr[i].P_SoRec, spr[i].P_DeRec, spr[i].P_srodek, (float)(spr[i].S_k + 22.5), WHITE);//rysuje plyty
                        }
                    }
                }
            }

            for (int i = 0; i < Mysliwce_maks; i++) {//MYSLIWCE - RYSOWANIE
                if (mysliwce[i].WM_aktywnosc == 'a') {

                    if (mysliwce_spr[3 * i + 2].S_akcja != 'z') {//3. dzialko/oslona na dziobie
                        mysliwce_spr[3 * i + 2].O_DeRec = { (float)mysliwce_spr[3 * i + 2].T_x, (float)mysliwce_spr[3 * i + 2].T_y , 20, 20 };//to samo dla sprzetu (obrotowy)
                        switch (mysliwce_spr[3 * i + 2].S_rodzaj) {//wybiera rodzaj sprzetu
                        case 'k'://KARABIN
                            DrawTexturePro(obr_karabin, mysliwce_spr[3 * i + 2].D_SoRec, mysliwce_spr[3 * i + 2].O_DeRec, mysliwce_spr[3 * i + 2].O_srodek, (float)(mysliwce_spr[3 * i + 2].T_k + mysliwce_spr[3 * i + 2].S_k), GRAY);//rysuje sprzet
                            break;
                        case 'd'://DZIALO
                            DrawTexturePro(obr_dzialo, mysliwce_spr[3 * i + 2].D_SoRec, mysliwce_spr[3 * i + 2].O_DeRec, mysliwce_spr[3 * i + 2].O_srodek, (float)(mysliwce_spr[3 * i + 2].T_k + mysliwce_spr[3 * i + 2].S_k), GRAY);//rysuje sprzet
                            break;
                        case 'l'://LASER
                            DrawTexturePro(obr_laser, mysliwce_spr[3 * i + 2].D_SoRec, mysliwce_spr[3 * i + 2].O_DeRec, mysliwce_spr[3 * i + 2].O_srodek, (float)(mysliwce_spr[3 * i + 2].T_k + mysliwce_spr[3 * i + 2].S_k), GRAY);//rysuje sprzet
                            break;
                        case 'r'://W.RAKIET
                            if (mysliwce_spr[3 * i + 2].S_akcja == 'a' && mysliwce_spr[3 * i + 2].przeladowanie > 270) {
                                DrawTexturePro(obr_wrakiet_on, mysliwce_spr[3 * i + 2].D_SoRec, mysliwce_spr[3 * i + 2].O_DeRec, mysliwce_spr[3 * i + 2].O_srodek, (float)(mysliwce_spr[3 * i + 2].T_k + mysliwce_spr[3 * i + 2].S_k), GRAY);//rysuje sprzet
                            }
                            else DrawTexturePro(obr_wrakiet_off, mysliwce_spr[3 * i + 2].D_SoRec, mysliwce_spr[3 * i + 2].O_DeRec, mysliwce_spr[3 * i + 2].O_srodek, (float)(mysliwce_spr[3 * i + 2].T_k + mysliwce_spr[3 * i + 2].S_k), GRAY);//rysuje sprzet
                            break;
                        default:
                            break;
                        }
                    }

                    DrawTexturePro(M_ruch, { (float)0, (float)0, (float)100.0, (float)100.0 }, mysliwce[i].WM_DeRec, mysliwce[i].WM_srodek, mysliwce[i].WM_k, WHITE);

                    if (mysliwce_spr[3 * i].S_akcja != 'z') {
                        mysliwce_spr[3 * i].O_DeRec = { (float)mysliwce_spr[3 * i].T_x, (float)mysliwce_spr[3 * i].T_y , 20, 20 };//to samo dla sprzetu (obrotowy)
                        switch (mysliwce_spr[3 * i].S_rodzaj) {//wybiera rodzaj sprzetu
                        case 'k'://KARABIN
                            DrawTexturePro(obr_karabin, mysliwce_spr[3 * i].D_SoRec, mysliwce_spr[3 * i].O_DeRec, mysliwce_spr[3 * i].O_srodek, (float)(mysliwce_spr[3 * i].T_k + mysliwce_spr[3 * i].S_k), GRAY);//rysuje sprzet
                            break;
                        case 'd'://DZIALO
                            DrawTexturePro(obr_dzialo, mysliwce_spr[3 * i].D_SoRec, mysliwce_spr[3 * i].O_DeRec, mysliwce_spr[3 * i].O_srodek, (float)(mysliwce_spr[3 * i].T_k + mysliwce_spr[3 * i].S_k), GRAY);//rysuje sprzet
                            break;
                        case 'l'://LASER
                            DrawTexturePro(obr_laser, mysliwce_spr[3 * i].D_SoRec, mysliwce_spr[3 * i].O_DeRec, mysliwce_spr[3 * i].O_srodek, (float)(mysliwce_spr[3 * i].T_k + mysliwce_spr[3 * i].S_k), GRAY);//rysuje sprzet
                            break;
                        case 'r'://W.RAKIET
                            if (mysliwce_spr[3 * i].S_akcja == 'a' && mysliwce_spr[3 * i].przeladowanie > 270) {
                                DrawTexturePro(obr_wrakiet_on, mysliwce_spr[3 * i].D_SoRec, mysliwce_spr[3 * i].O_DeRec, mysliwce_spr[3 * i].O_srodek, (float)(mysliwce_spr[3 * i].T_k + mysliwce_spr[3 * i].S_k), GRAY);//rysuje sprzet
                            }
                            else DrawTexturePro(obr_wrakiet_off, mysliwce_spr[3 * i].D_SoRec, mysliwce_spr[3 * i].O_DeRec, mysliwce_spr[3 * i].O_srodek, (float)(mysliwce_spr[3 * i].T_k + mysliwce_spr[3 * i].S_k), GRAY);//rysuje sprzetet
                            break;
                        default:
                            break;
                        }
                    }

                    if (mysliwce_spr[3 * i + 1].S_akcja != 'z') {//2. dzialko
                        mysliwce_spr[3 * i + 1].O_DeRec = { (float)mysliwce_spr[3 * i + 1].T_x, (float)mysliwce_spr[3 * i + 1].T_y , 20, 20 };//to samo dla sprzetu (obrotowy)
                        switch (mysliwce_spr[3 * i + 1].S_rodzaj) {//wybiera rodzaj sprzetu
                        case 'k'://KARABIN
                            DrawTexturePro(obr_karabin, mysliwce_spr[3 * i + 1].D_SoRec, mysliwce_spr[3 * i + 1].O_DeRec, mysliwce_spr[3 * i + 1].O_srodek, (float)(mysliwce_spr[3 * i + 1].T_k + mysliwce_spr[3 * i + 1].S_k), GRAY);//rysuje sprzet
                            break;
                        case 'd'://DZIALO
                            DrawTexturePro(obr_dzialo, mysliwce_spr[3 * i + 1].D_SoRec, mysliwce_spr[3 * i + 1].O_DeRec, mysliwce_spr[3 * i + 1].O_srodek, (float)(mysliwce_spr[3 * i + 1].T_k + mysliwce_spr[3 * i + 1].S_k), GRAY);//rysuje sprzet
                            break;
                        case 'l'://LASER
                            DrawTexturePro(obr_laser, mysliwce_spr[3 * i + 1].D_SoRec, mysliwce_spr[3 * i + 1].O_DeRec, mysliwce_spr[3 * i + 1].O_srodek, (float)(mysliwce_spr[3 * i + 1].T_k + mysliwce_spr[3 * i + 1].S_k), GRAY);//rysuje sprzet
                            break;
                        case 'r'://W.RAKIET
                            if (mysliwce_spr[3 * i + 1].S_akcja == 'a' && mysliwce_spr[3 * i + 1].przeladowanie > 270) {
                                DrawTexturePro(obr_wrakiet_on, mysliwce_spr[3 * i + 1].D_SoRec, mysliwce_spr[3 * i + 1].O_DeRec, mysliwce_spr[3 * i + 1].O_srodek, (float)(mysliwce_spr[3 * i + 1].T_k + mysliwce_spr[3 * i + 1].S_k), GRAY);//rysuje sprzet
                            }
                            else DrawTexturePro(obr_wrakiet_off, mysliwce_spr[3 * i + 1].D_SoRec, mysliwce_spr[3 * i + 1].O_DeRec, mysliwce_spr[3 * i + 1].O_srodek, (float)(mysliwce_spr[3 * i + 1].T_k + mysliwce_spr[3 * i + 1].S_k), GRAY);//rysuje sprzet
                            break;
                        default:
                            break;
                        }
                    }

                }
                else if (mysliwce[i].WM_aktywnosc == 'w') {

                    switch (mysliwce[i].WM_animacja_zniszczenia / 3) {
                    case 0:
                        DrawTexturePro(M_w1, { (float)0, (float)0, (float)100.0, (float)100.0 }, mysliwce[i].WM_DeRec, mysliwce[i].WM_srodek, mysliwce[i].WM_k, WHITE);
                        break;
                    case 1:
                        DrawTexturePro(M_w2, { (float)0, (float)0, (float)100.0, (float)100.0 }, mysliwce[i].WM_DeRec, mysliwce[i].WM_srodek, mysliwce[i].WM_k, WHITE);
                        break;
                    case 2:
                        DrawTexturePro(M_w3, { (float)0, (float)0, (float)100.0, (float)100.0 }, mysliwce[i].WM_DeRec, mysliwce[i].WM_srodek, mysliwce[i].WM_k, WHITE);
                        break;
                    case 3:
                        DrawTexturePro(M_w4, { (float)0, (float)0, (float)100.0, (float)100.0 }, mysliwce[i].WM_DeRec, mysliwce[i].WM_srodek, mysliwce[i].WM_k, WHITE);
                        break;
                    case 4:
                        DrawTexturePro(M_w5, { (float)0, (float)0, (float)100.0, (float)100.0 }, mysliwce[i].WM_DeRec, mysliwce[i].WM_srodek, mysliwce[i].WM_k, WHITE);
                        break;
                    case 5:
                        DrawTexturePro(M_w6, { (float)0, (float)0, (float)100.0, (float)100.0 }, mysliwce[i].WM_DeRec, mysliwce[i].WM_srodek, mysliwce[i].WM_k, WHITE);
                        break;
                    case 6:
                        DrawTexturePro(M_w7, { (float)0, (float)0, (float)100.0, (float)100.0 }, mysliwce[i].WM_DeRec, mysliwce[i].WM_srodek, mysliwce[i].WM_k, WHITE);
                        break;
                    case 7:
                        DrawTexturePro(M_w8, { (float)0, (float)0, (float)100.0, (float)100.0 }, mysliwce[i].WM_DeRec, mysliwce[i].WM_srodek, mysliwce[i].WM_k, WHITE);
                        break;
                    case 8:
                        DrawTexturePro(M_w9, { (float)0, (float)0, (float)100.0, (float)100.0 }, mysliwce[i].WM_DeRec, mysliwce[i].WM_srodek, mysliwce[i].WM_k, WHITE);
                        break;
                    case 9:
                        DrawTexturePro(M_w9, { (float)0, (float)0, (float)100.0, (float)100.0 }, mysliwce[i].WM_DeRec, mysliwce[i].WM_srodek, mysliwce[i].WM_k, ColorBrightness(WHITE, (float)0.9));
                        break;
                    case 10:
                        DrawTexturePro(M_w10, { (float)0, (float)0, (float)100.0, (float)100.0 }, mysliwce[i].WM_DeRec, mysliwce[i].WM_srodek, mysliwce[i].WM_k, ColorBrightness(WHITE, (float)0.8));
                        break;
                    case 11:
                        DrawTexturePro(M_w10, { (float)0, (float)0, (float)100.0, (float)100.0 }, mysliwce[i].WM_DeRec, mysliwce[i].WM_srodek, mysliwce[i].WM_k, ColorBrightness(WHITE, (float)0.6));
                        break;
                    default:
                        DrawTexturePro(M_w10, { (float)0, (float)0, (float)100.0, (float)100.0 }, mysliwce[i].WM_DeRec, mysliwce[i].WM_srodek, mysliwce[i].WM_k, ColorBrightness(WHITE, (float)0.4));
                        break;
                    }

                }
            }
            //MYSLIWIEC KONIEC

            for (int i = 0; i < Strzelcy_maks; i++) {//STRZELCY - RYSOWANIE
                if (strzelcy[i].WS_aktywnosc == 'a') {
                    strzelcy_spr[i].O_DeRec = { (float)strzelcy_spr[i].T_x, (float)strzelcy_spr[i].T_y , 20, 20 };//to samo dla sprzetu (obrotowy)
                    switch (strzelcy_spr[i].S_rodzaj) {//wybiera rodzaj sprzetu
                    case 'k'://KARABIN
                        DrawTexturePro(obr_karabin, strzelcy_spr[i].D_SoRec, strzelcy_spr[i].O_DeRec, strzelcy_spr[i].O_srodek, (float)strzelcy_spr[i].T_k, WHITE);//rysuje sprzet
                        break;
                    case 'd'://DZIALO
                        DrawTexturePro(obr_dzialo, strzelcy_spr[i].D_SoRec, strzelcy_spr[i].O_DeRec, strzelcy_spr[i].O_srodek, (float)strzelcy_spr[i].T_k, WHITE);//rysuje sprzet
                        break;
                    case 'l'://LASER
                        DrawTexturePro(obr_laser, strzelcy_spr[i].D_SoRec, strzelcy_spr[i].O_DeRec, strzelcy_spr[i].O_srodek, (float)strzelcy_spr[i].T_k, WHITE);//rysuje sprzet
                        break;
                    case 'r'://RAKIETY
                        if (strzelcy_spr[i].S_akcja == 'a' && strzelcy_spr[i].przeladowanie > 270) {
                            DrawTexturePro(obr_wrakiet_on, strzelcy_spr[i].D_SoRec, strzelcy_spr[i].O_DeRec, strzelcy_spr[i].O_srodek, (float)strzelcy_spr[i].T_k, WHITE);//rysuje sprzet
                        }
                        else {
                            DrawTexturePro(obr_wrakiet_off, strzelcy_spr[i].D_SoRec, strzelcy_spr[i].O_DeRec, strzelcy_spr[i].O_srodek, (float)strzelcy_spr[i].T_k, WHITE);//rysuje sprzet
                        }
                        break;
                    default:
                        break;
                    }
                    DrawTexturePro(ognik_zielony, { (float)0, (float)0, (float)10.0, (float)10.0 }, { (float)strzelcy[i].WS_x, (float)strzelcy[i].WS_y, (float)10.0, (float)10.0 }, { (float)5.0, (float)5.0 }, strzelcy[i].WS_k, WHITE);//rusuje ognika i pojazd
                    DrawTexturePro(pojazd_wiezyczka, { (float)0, (float)0, (float)15.0, (float)15.0 }, strzelcy[i].WS_DeRec, strzelcy[i].WS_srodek, strzelcy[i].WS_k, WHITE);
                }
            }

            for (int i = 0; i < Ogniki_maks; i++) {//OGNIKI - RYSOWANIE
                if (ogniki[i].W_aktywnosc == 'a') {//PANCERNY
                    if (ogniki[i].W_charakter == 'p' || ogniki[i].W_charakter == 'x') {
                        switch (ogniki[i].W_kolor) {
                        case 'c'://CIEMNY
                            if (ogniki[i].W_ukryty == 'n') DrawTexturePro(ognik_ciemny, { (float)0, (float)0, (float)10.0, (float)10.0 }, { (float)ogniki[i].W_x, (float)ogniki[i].W_y, (float)10.0, (float)10.0 }, { (float)5.0, (float)5.0 }, ogniki[i].W_k, WHITE);
                            else DrawTexturePro(ognik_jasny, { (float)0, (float)0, (float)10.0, (float)10.0 }, { (float)ogniki[i].W_x, (float)ogniki[i].W_y, (float)10.0, (float)10.0 }, { (float)5.0, (float)5.0 }, ogniki[i].W_k, WHITE);
                            break;
                        case 'z'://ZIELONY
                            DrawTexturePro(ognik_zielony, { (float)0, (float)0, (float)10.0, (float)10.0 }, { (float)ogniki[i].W_x, (float)ogniki[i].W_y, (float)10.0, (float)10.0 }, { (float)5.0, (float)5.0 }, ogniki[i].W_k, WHITE);
                            break;
                        case 'y'://ZOLTY
                            DrawTexturePro(ognik_zolty, { (float)0, (float)0, (float)10.0, (float)10.0 }, { (float)ogniki[i].W_x, (float)ogniki[i].W_y, (float)10.0, (float)10.0 }, { (float)5.0, (float)5.0 }, ogniki[i].W_k, WHITE);
                            break;
                        case 'n'://NIEBIESKI
                            DrawTexturePro(ognik_niebieski, { (float)0, (float)0, (float)10.0, (float)10.0 }, { (float)ogniki[i].W_x, (float)ogniki[i].W_y, (float)10.0, (float)10.0 }, { (float)5.0, (float)5.0 }, ogniki[i].W_k, WHITE);
                            break;
                        case 'r'://CZERWONY
                            DrawTexturePro(ognik_czerwony, { (float)0, (float)0, (float)10.0, (float)10.0 }, { (float)ogniki[i].W_x, (float)ogniki[i].W_y, (float)10.0, (float)10.0 }, { (float)5.0, (float)5.0 }, ogniki[i].W_k, WHITE);
                            break;
                        }
                        DrawTexturePro(pojazd_pila, { (float)0, (float)0, (float)30.0, (float)30.0 }, ogniki[i].W_DeRec, ogniki[i].W_srodek, ogniki[i].W_k, WHITE);

                    }
                    else {//NIE PANCERNY

                        switch (ogniki[i].W_kolor) {
                        case 'c'://CIEMNY
                            if (ogniki[i].W_ukryty == 'n') DrawTexturePro(ognik_ciemny, { (float)0, (float)0, (float)10.0, (float)10.0 }, ogniki[i].W_DeRec, ogniki[i].W_srodek, ogniki[i].W_k, WHITE);
                            else DrawTexturePro(ognik_jasny, { (float)0, (float)0, (float)10.0, (float)10.0 }, ogniki[i].W_DeRec, ogniki[i].W_srodek, ogniki[i].W_k, WHITE);
                            break;
                        case 'z'://ZIELONY
                            DrawTexturePro(ognik_zielony, { (float)0, (float)0, (float)10.0, (float)10.0 }, ogniki[i].W_DeRec, ogniki[i].W_srodek, ogniki[i].W_k, WHITE);
                            break;
                        case 'y'://ZOLTY
                            DrawTexturePro(ognik_zolty, { (float)0, (float)0, (float)10.0, (float)10.0 }, ogniki[i].W_DeRec, ogniki[i].W_srodek, ogniki[i].W_k, WHITE);
                            break;
                        case 'n'://NIEBIESKI
                            DrawTexturePro(ognik_niebieski, { (float)0, (float)0, (float)10.0, (float)10.0 }, ogniki[i].W_DeRec, ogniki[i].W_srodek, ogniki[i].W_k, WHITE);
                            break;
                        case 'r'://CZERWONY
                            DrawTexturePro(ognik_czerwony, { (float)0, (float)0, (float)10.0, (float)10.0 }, ogniki[i].W_DeRec, ogniki[i].W_srodek, ogniki[i].W_k, WHITE);
                            break;
                        }
                    }
                    //DrawTexturePro(ognik_zielony, { (float)0, (float)0, (float)10.0, (float)10.0 }, { (float)strzelcy[i].WS_x, (float)strzelcy[i].WS_y, (float)10.0, (float)10.0 }, { (float)5.0, (float)5.0 }, strzelcy[i].WS_k, WHITE);//rusuje ognika i pojazd
                    //DrawTexturePro(pojazd_wiezyczka, { (float)0, (float)0, (float)15.0, (float)15.0 }, strzelcy[i].WS_DeRec, strzelcy[i].WS_srodek, strzelcy[i].WS_k, WHITE);
                }
            }

            //RYSOWANIE POCISKOW
            for (int i = 0; i < rezerwacja_tarcze; i++) {//TARCZE Rysowanie tarcz
                if (tarcze[i].T_aktywna) {
                    DrawTexturePro(tarcza, { (float)0.0, (float)0.0, (float)30.0, (float)20.0 }, tarcze[i].T_DeRec, tarcze[i].T_srodek, tarcze[i].T_k + 90, ColorAlpha(WHITE, tarcze[i].T_w / 14.8));//alfa to przezroczystosc w skali od f0.0 do f1.0. Im wieksze rozproszenie na skutek trafien i czasu, tym wieksza przezroczystosc.
                }
            }

            for (int i = 0; i < 8; i++) {//Rysowanie atakow (by byly warstwe wyzej od wszystkich sprzetow, nie laczone z rysowaniem sprzetu
                if (spr[i].S_akcja == 'a') {//jak nie aktywny, to nie ma czego rysowac
                    if (spr[i].S_typ == 'd') {//Statyczne
                        if (spr[i].S_akcja != 'z') {//jesli nie zniszczony
                            switch (spr[i].S_rodzaj) {
                            case 'l'://LASER
                                DrawTexturePro(laser_wiazka, { (float)0.0, (float)0.0, (float)3.0, (float)3.0 }, spr[i].AtakRec, spr[i].Atak_srodek, 180 + spr[i].S_k, WHITE);//rysowanie wiazki, ponizej jej konca
                                DrawTexturePro(laser_boom, { (float)0.0, (float)0.0, (float)5.0, (float)5.0 }, spr[i].AtakKRRec, { (float)5.0 / 2.0, (float)5.0 / 2.0 }, 180 + spr[i].S_k, WHITE);
                                if (!(IsSoundPlaying(spr[i].S_sound_atak))) PlaySound(spr[i].S_sound_atak);
                                break;
                            case '#'://REFLEKTOR
                                for (double l = -45; l <= 45 + TOL; l = l + 1.0) {
                                    DrawTexturePro(swiatlo, { (float)0.0, (float)0.0, (float)7.0, (float)140.0 }, spr[i].AtakRec, spr[i].Atak_srodek, l + 180 + spr[i].S_k, WHITE);//rysowanie luny swiatla, ponizej uzupelnienie
                                }
                                break;
                            default:
                                break;
                            }
                        }
                    }
                    else if (spr[i].S_typ == 'o') {//Obrotowe
                        if (spr[i].S_akcja != 'z') {//jesli nie zniszczony
                            switch (spr[i].S_rodzaj) {//wybiera rodzaj
                            case 'l'://LASER
                                DrawTexturePro(laser_wiazka, { (float)0.0, (float)0.0, (float)3.0, (float)3.0 }, spr[i].AtakRec, spr[i].Atak_srodek, 180 + spr[i].S_k + spr[i].T_k, WHITE);//rysowanie wiazki, ponizej jej konca
                                DrawTexturePro(laser_boom, { (float)0.0, (float)0.0, (float)5.0, (float)5.0 }, spr[i].AtakKRRec, { (float)5.0 / 2.0, (float)5.0 / 2.0 }, 180 + spr[i].S_k + spr[i].T_k, WHITE);
                                if (!(IsSoundPlaying(spr[i].S_sound_atak))) PlaySound(spr[i].S_sound_atak);
                                break;
                            case '#'://REFLEKTOR
                                for (double l = -45; l <= 45 + TOL; l = l + 1.0) {
                                    DrawTexturePro(swiatlo, { (float)0.0, (float)0.0, (float)7.0, (float)140.0 }, spr[i].AtakRec, spr[i].Atak_srodek, l + 180 + spr[i].S_k + spr[i].T_k, WHITE);//rysowanie luny swiatla, ponizej uzupelnienie
                                }
                                break;
                            default:
                                break;
                            }
                        }
                    }
                }
            }

            for (int i = 0; i < rezerwacja_rak_poc; i++) {//RAKIETY - gracz
                if (rak_poc[i].RP_aktywna == 'a') {
                    if (rak_poc[i].RP_droga >= 50.0) DrawTexturePro(rakieta_ruch, { (float)0.0, (float)0.0, (float)7.0, (float)19.0 }, rak_poc[i].RP_DeRec, rak_poc[i].RP_srodek, rak_poc[i].RP_k + 90, WHITE);
                    else DrawTexturePro(rakieta, { (float)0.0, (float)0.0, (float)7.0, (float)19.0 }, rak_poc[i].RP_DeRec, rak_poc[i].RP_srodek, rak_poc[i].RP_k + 90, WHITE);
                }
                else if (rak_poc[i].RP_aktywna == 'w') {

                    switch (rak_poc[i].RP_animacja / 3) {
                    case 0:
                        DrawTexturePro(R_w1, { (float)0, (float)0, (float)99.0, (float)99.0 }, rak_poc[i].RP_DeRec, rak_poc[i].RP_srodek, rak_poc[i].RP_k, WHITE);
                        break;
                    case 1:
                        DrawTexturePro(R_w2, { (float)0, (float)0, (float)99.0, (float)99.0 }, rak_poc[i].RP_DeRec, rak_poc[i].RP_srodek, rak_poc[i].RP_k, WHITE);
                        break;
                    case 2:
                        DrawTexturePro(R_w3, { (float)0, (float)0, (float)99.0, (float)99.0 }, rak_poc[i].RP_DeRec, rak_poc[i].RP_srodek, rak_poc[i].RP_k, WHITE);
                        break;
                    case 3:
                        DrawTexturePro(R_w4, { (float)0, (float)0, (float)99.0, (float)99.0 }, rak_poc[i].RP_DeRec, rak_poc[i].RP_srodek, rak_poc[i].RP_k, WHITE);
                        break;
                    case 4:
                        DrawTexturePro(R_w5, { (float)0, (float)0, (float)99.0, (float)99.0 }, rak_poc[i].RP_DeRec, rak_poc[i].RP_srodek, rak_poc[i].RP_k, WHITE);
                        break;
                    case 5:
                        DrawTexturePro(R_w6, { (float)0, (float)0, (float)133.0, (float)133.0 }, rak_poc[i].RP_DeRec, rak_poc[i].RP_srodek, rak_poc[i].RP_k, WHITE);
                        break;
                    case 6:
                        DrawTexturePro(R_w7, { (float)0, (float)0, (float)133.0, (float)133.0 }, rak_poc[i].RP_DeRec, rak_poc[i].RP_srodek, rak_poc[i].RP_k, WHITE);
                        break;
                    case 7:
                        DrawTexturePro(R_w8, { (float)0, (float)0, (float)133.0, (float)133.0 }, rak_poc[i].RP_DeRec, rak_poc[i].RP_srodek, rak_poc[i].RP_k, WHITE);
                        break;
                    case 8:
                        DrawTexturePro(R_w9, { (float)0, (float)0, (float)133.0, (float)133.0 }, rak_poc[i].RP_DeRec, rak_poc[i].RP_srodek, rak_poc[i].RP_k, WHITE);
                        break;
                    case 9:
                        DrawTexturePro(R_w9, { (float)0, (float)0, (float)133.0, (float)133.0 }, rak_poc[i].RP_DeRec, rak_poc[i].RP_srodek, rak_poc[i].RP_k, ColorBrightness(WHITE, (float)0.9));
                        break;
                    case 10:
                        DrawTexturePro(R_w10, { (float)0, (float)0, (float)133.0, (float)133.0 }, rak_poc[i].RP_DeRec, rak_poc[i].RP_srodek, rak_poc[i].RP_k, ColorBrightness(WHITE, (float)0.8));
                        break;
                    case 11:
                        DrawTexturePro(R_w10, { (float)0, (float)0, (float)133.0, (float)133.0 }, rak_poc[i].RP_DeRec, rak_poc[i].RP_srodek, rak_poc[i].RP_k, ColorBrightness(WHITE, (float)0.6));
                        break;
                    default:
                        DrawTexturePro(R_w10, { (float)0, (float)0, (float)133.0, (float)133.0 }, rak_poc[i].RP_DeRec, rak_poc[i].RP_srodek, rak_poc[i].RP_k, ColorBrightness(WHITE, (float)0.4));
                        break;
                    }

                }
            }

            for (int i = 0; i < 6 * Mysliwce_maks + 2 * Strzelcy_maks; i++) {//RAKIETY - wrog
                if (W_rak_poc[i].RP_aktywna == 'a') {
                    if (W_rak_poc[i].RP_droga >= 50.0) DrawTexturePro(rakieta_ruch, { (float)0.0, (float)0.0, (float)7.0, (float)19.0 }, W_rak_poc[i].RP_DeRec, W_rak_poc[i].RP_srodek, W_rak_poc[i].RP_k + 90, WHITE);
                    else DrawTexturePro(rakieta, { (float)0.0, (float)0.0, (float)7.0, (float)19.0 }, W_rak_poc[i].RP_DeRec, W_rak_poc[i].RP_srodek, W_rak_poc[i].RP_k + 90, WHITE);
                }
                else if (W_rak_poc[i].RP_aktywna == 'w') {

                    switch (W_rak_poc[i].RP_animacja / 3) {
                    case 0:
                        DrawTexturePro(R_w1, { (float)0, (float)0, (float)99.0, (float)99.0 }, W_rak_poc[i].RP_DeRec, W_rak_poc[i].RP_srodek, W_rak_poc[i].RP_k, WHITE);
                        break;
                    case 1:
                        DrawTexturePro(R_w2, { (float)0, (float)0, (float)99.0, (float)99.0 }, W_rak_poc[i].RP_DeRec, W_rak_poc[i].RP_srodek, W_rak_poc[i].RP_k, WHITE);
                        break;
                    case 2:
                        DrawTexturePro(R_w3, { (float)0, (float)0, (float)99.0, (float)99.0 }, W_rak_poc[i].RP_DeRec, W_rak_poc[i].RP_srodek, W_rak_poc[i].RP_k, WHITE);
                        break;
                    case 3:
                        DrawTexturePro(R_w4, { (float)0, (float)0, (float)99.0, (float)99.0 }, W_rak_poc[i].RP_DeRec, W_rak_poc[i].RP_srodek, W_rak_poc[i].RP_k, WHITE);
                        break;
                    case 4:
                        DrawTexturePro(R_w5, { (float)0, (float)0, (float)99.0, (float)99.0 }, W_rak_poc[i].RP_DeRec, W_rak_poc[i].RP_srodek, W_rak_poc[i].RP_k, WHITE);
                        break;
                    case 5:
                        DrawTexturePro(R_w6, { (float)0, (float)0, (float)133.0, (float)133.0 }, W_rak_poc[i].RP_DeRec, W_rak_poc[i].RP_srodek, W_rak_poc[i].RP_k, WHITE);
                        break;
                    case 6:
                        DrawTexturePro(R_w7, { (float)0, (float)0, (float)133.0, (float)133.0 }, W_rak_poc[i].RP_DeRec, W_rak_poc[i].RP_srodek, W_rak_poc[i].RP_k, WHITE);
                        break;
                    case 7:
                        DrawTexturePro(R_w8, { (float)0, (float)0, (float)133.0, (float)133.0 }, W_rak_poc[i].RP_DeRec, W_rak_poc[i].RP_srodek, W_rak_poc[i].RP_k, WHITE);
                        break;
                    case 8:
                        DrawTexturePro(R_w9, { (float)0, (float)0, (float)133.0, (float)133.0 }, W_rak_poc[i].RP_DeRec, W_rak_poc[i].RP_srodek, W_rak_poc[i].RP_k, WHITE);
                        break;
                    case 9:
                        DrawTexturePro(R_w9, { (float)0, (float)0, (float)133.0, (float)133.0 }, W_rak_poc[i].RP_DeRec, W_rak_poc[i].RP_srodek, W_rak_poc[i].RP_k, ColorBrightness(WHITE, (float)0.9));
                        break;
                    case 10:
                        DrawTexturePro(R_w10, { (float)0, (float)0, (float)133.0, (float)133.0 }, W_rak_poc[i].RP_DeRec, W_rak_poc[i].RP_srodek, W_rak_poc[i].RP_k, ColorBrightness(WHITE, (float)0.8));
                        break;
                    case 11:
                        DrawTexturePro(R_w10, { (float)0, (float)0, (float)133.0, (float)133.0 }, W_rak_poc[i].RP_DeRec, W_rak_poc[i].RP_srodek, W_rak_poc[i].RP_k, ColorBrightness(WHITE, (float)0.6));
                        break;
                    default:
                        DrawTexturePro(R_w10, { (float)0, (float)0, (float)133.0, (float)133.0 }, W_rak_poc[i].RP_DeRec, W_rak_poc[i].RP_srodek, W_rak_poc[i].RP_k, ColorBrightness(WHITE, (float)0.4));
                        break;
                    }

                }
            }




            for (int i = 0; i < rezerwacja_cie_poc; i++) {//CIEZKIE POCISKI - gracz
                if (cie_poc[i].CP_aktywny) {
                    DrawTexturePro(pociski_ciezkie, { (float)0.0, (float)0.0, (float)3.0, (float)4.0 }, cie_poc[i].CP_DeRec, cie_poc[i].CP_srodek, cie_poc[i].CP_k + 90, WHITE);
                }
            }

            for (int i = 0; i < Strzelcy_maks; i++) {//CIEZKIE POCISKI - strzelcy
                if (WS_cie_poc[i].CP_aktywny) {
                    DrawTexturePro(pociski_ciezkie, { (float)0.0, (float)0.0, (float)3.0, (float)4.0 }, WS_cie_poc[i].CP_DeRec, WS_cie_poc[i].CP_srodek, WS_cie_poc[i].CP_k + 90, WHITE);
                }
            }

            for (int i = 0; i < (3 * Mysliwce_maks); i++) {//CIEZKIE POCISKI - mysliwce
                if (M_cie_poc[i].CP_aktywny) {
                    DrawTexturePro(pociski_ciezkie, { (float)0.0, (float)0.0, (float)3.0, (float)4.0 }, M_cie_poc[i].CP_DeRec, M_cie_poc[i].CP_srodek, M_cie_poc[i].CP_k + 90, WHITE);
                }
            }


            for (int i = 0; i < rezerwacja_lek_poc; i++) {//LEKKIE POCISKI - gracz
                if (lek_poc[i].LP_aktywny) {
                    DrawTexturePro(pociski_lekkie, { (float)0.0, (float)0.0, (float)1.0, (float)3.0 }, lek_poc[i].LP_DeRec, lek_poc[i].LP_srodek, lek_poc[i].LP_k + 90, WHITE);
                }
            }

            for (int i = 0; i < 12 * Strzelcy_maks; i++) {//LEKKIE POCISKI - strzelcy
                if (WS_lek_poc[i].LP_aktywny) {
                    DrawTexturePro(pociski_lekkie, { (float)0.0, (float)0.0, (float)1.0, (float)3.0 }, WS_lek_poc[i].LP_DeRec, WS_lek_poc[i].LP_srodek, WS_lek_poc[i].LP_k + 90, WHITE);
                }
            }

            for (int i = 0; i < (12 * 3 * Mysliwce_maks); i++) {//LEKKIE POCISKI - mysliwce
                if (M_lek_poc[i].LP_aktywny) {
                    DrawTexturePro(pociski_lekkie, { (float)0.0, (float)0.0, (float)1.0, (float)3.0 }, M_lek_poc[i].LP_DeRec, M_lek_poc[i].LP_srodek, M_lek_poc[i].LP_k + 90, WHITE);
                }
            }


            for (int i = 0; i < Strzelcy_maks; i++) {//STRZELCY - ATAKI - Rysowanie
                if (strzelcy_spr[i].S_akcja == 'a') {
                    if (strzelcy[i].WS_aktywnosc == 'a') {
                        switch (strzelcy_spr[i].S_rodzaj) {//wybiera rodzaj sprzetu
                        case 'l'://LASER
                            DrawTexturePro(laser_wiazka, { (float)0.0, (float)0.0, (float)3.0, (float)3.0 }, strzelcy_spr[i].AtakRec, strzelcy_spr[i].Atak_srodek, 180 + strzelcy_spr[i].S_k + strzelcy_spr[i].T_k, WHITE);//rysowanie wiazki, ponizej jej konca
                            if (strzelcy_spr[i].trafienia != -1) DrawTexturePro(laser_boom, { (float)0.0, (float)0.0, (float)5.0, (float)5.0 }, strzelcy_spr[i].AtakKRRec, { (float)5.0 / 2.0, (float)5.0 / 2.0 }, 180 + strzelcy_spr[i].S_k + strzelcy_spr[i].T_k, WHITE);
                            else DrawTexturePro(tarcza_pkt, { (float)0.0, (float)0.0, (float)7.0, (float)7.0 }, strzelcy_spr[i].AtakKRRec, { (float)7.0 / 2.0, (float)7.0 / 2.0 }, 180 + strzelcy_spr[i].S_k + strzelcy_spr[i].T_k, WHITE);
                            if (!(IsSoundPlaying(strzelcy_spr[i].S_sound_atak))) PlaySound(strzelcy_spr[i].S_sound_atak);
                            break;
                        default:
                            break;
                        }
                    }
                }
            }

            for (int i = 0; i < Mysliwce_maks; i++) {//MYSLIWCE - ATAKI - Rysowanie
                if (mysliwce[i].WM_aktywnosc == 'a') {
                    if (mysliwce_spr[3 * i].S_akcja == 'a') {
                        switch (mysliwce_spr[3 * i].S_rodzaj) {//wybiera rodzaj sprzetu
                        case 'l'://LASER
                            DrawTexturePro(laser_wiazka, { (float)0.0, (float)0.0, (float)3.0, (float)3.0 }, mysliwce_spr[3 * i].AtakRec, mysliwce_spr[3 * i].Atak_srodek, 180 + mysliwce_spr[3 * i].S_k + mysliwce_spr[3 * i].T_k, WHITE);//rysowanie wiazki, ponizej jej konca
                            if (mysliwce_spr[3 * i].trafienia != -1) DrawTexturePro(laser_boom, { (float)0.0, (float)0.0, (float)5.0, (float)5.0 }, mysliwce_spr[3 * i].AtakKRRec, { (float)5.0 / 2.0, (float)5.0 / 2.0 }, 180 + mysliwce_spr[3 * i].S_k + mysliwce_spr[3 * i].T_k, WHITE);
                            else DrawTexturePro(tarcza_pkt, { (float)0.0, (float)0.0, (float)7.0, (float)7.0 }, mysliwce_spr[3 * i].AtakKRRec, { (float)7.0 / 2.0, (float)7.0 / 2.0 }, 180 + mysliwce_spr[3 * i].S_k + mysliwce_spr[3 * i].T_k, WHITE);
                            if (!(IsSoundPlaying(mysliwce_spr[3 * i].S_sound_atak))) PlaySound(mysliwce_spr[3 * i].S_sound_atak);
                            break;
                        default:
                            break;
                        }
                    }
                    if (mysliwce_spr[3 * i + 1].S_akcja == 'a') {
                        switch (mysliwce_spr[3 * i + 1].S_rodzaj) {//wybiera rodzaj sprzetu
                        case 'l'://LASER
                            DrawTexturePro(laser_wiazka, { (float)0.0, (float)0.0, (float)3.0, (float)3.0 }, mysliwce_spr[3 * i + 1].AtakRec, mysliwce_spr[3 * i + 1].Atak_srodek, 180 + mysliwce_spr[3 * i + 1].S_k + mysliwce_spr[3 * i + 1].T_k, WHITE);//rysowanie wiazki, ponizej jej konca
                            if (mysliwce_spr[3 * i + 1].trafienia != -1) DrawTexturePro(laser_boom, { (float)0.0, (float)0.0, (float)5.0, (float)5.0 }, mysliwce_spr[3 * i + 1].AtakKRRec, { (float)5.0 / 2.0, (float)5.0 / 2.0 }, 180 + mysliwce_spr[3 * i + 1].S_k + mysliwce_spr[3 * i + 1].T_k, WHITE);
                            else DrawTexturePro(tarcza_pkt, { (float)0.0, (float)0.0, (float)7.0, (float)7.0 }, mysliwce_spr[3 * i + 1].AtakKRRec, { (float)7.0 / 2.0, (float)7.0 / 2.0 }, 180 + mysliwce_spr[3 * i + 1].S_k + mysliwce_spr[3 * i + 1].T_k, WHITE);
                            if (!(IsSoundPlaying(mysliwce_spr[3 * i + 1].S_sound_atak))) PlaySound(mysliwce_spr[3 * i + 1].S_sound_atak);
                            break;
                        default:
                            break;
                        }
                    }
                    if (mysliwce_spr[3 * i + 2].S_akcja == 'a') {
                        switch (mysliwce_spr[3 * i + 2].S_rodzaj) {//wybiera rodzaj sprzetu
                        case 'l'://LASER
                            DrawTexturePro(laser_wiazka, { (float)0.0, (float)0.0, (float)3.0, (float)3.0 }, mysliwce_spr[3 * i + 2].AtakRec, mysliwce_spr[3 * i + 2].Atak_srodek, 180 + mysliwce_spr[3 * i + 2].S_k + mysliwce_spr[3 * i + 2].T_k, WHITE);//rysowanie wiazki, ponizej jej konca
                            if (mysliwce_spr[3 * i + 2].trafienia != -1) DrawTexturePro(laser_boom, { (float)0.0, (float)0.0, (float)5.0, (float)5.0 }, mysliwce_spr[3 * i + 2].AtakKRRec, { (float)5.0 / 2.0, (float)5.0 / 2.0 }, 180 + mysliwce_spr[3 * i + 2].S_k + mysliwce_spr[3 * i + 2].T_k, WHITE);
                            else DrawTexturePro(tarcza_pkt, { (float)0.0, (float)0.0, (float)7.0, (float)7.0 }, mysliwce_spr[3 * i + 2].AtakKRRec, { (float)7.0 / 2.0, (float)7.0 / 2.0 }, 180 + mysliwce_spr[3 * i + 2].S_k + mysliwce_spr[3 * i + 2].T_k, WHITE);
                            if (!(IsSoundPlaying(mysliwce_spr[3 * i + 2].S_sound_atak))) PlaySound(mysliwce_spr[3 * i + 2].S_sound_atak);
                            break;
                        default:
                            break;
                        }
                    }
                }
            }



            //DrawText(TextFormat("M1 HP: %lf", mysliwce[0].WM_w), OknoSzer - 300, OknoWys - 40, 20, WHITE);//testy
            ////DrawText(TextFormat("Tarcze aktywna: %d", tarcze[0].T_aktywna), OknoSzer - 300, OknoWys - 40, 20, WHITE);//testy
            //DrawText(TextFormat("M1 zbroja: %lf", mysliwce[0].WM_pancerz), OknoSzer - 300, OknoWys - 80, 20, WHITE);//testy
            //DrawText(TextFormat("AM_lekkie_pociski: %d", UFO.U_lek_pociski), OknoSzer - 300, OknoWys - 120, 20, WHITE);//testy
            ////DrawText(TextFormat("M1 aktywnosc: %c", mysliwce[0].WM_aktywnosc), OknoSzer - 300, OknoWys - 120, 20, WHITE);//testy
            //DrawText(TextFormat("Predkosc: %lf", UFO.U_war_predkosc), OknoSzer - 300, OknoWys - 160, 20, WHITE);//testy
            ////DrawText(TextFormat("AM_C: %d", UFO.U_cie_pociski), OknoSzer - 300, OknoWys - 160, 20, WHITE);//testy
            //DrawText(TextFormat("Energia: %lf", droga), OknoSzer - 300, OknoWys - 200, 20, WHITE);//testy
            ////DrawText(TextFormat("Kat wiezy2: %lf", spr[2].T_k), OknoSzer - 300, OknoWys - 240, 20, WHITE);//testy
            //
            //DrawText(TextFormat("Akcja pocisku 1: %d", lek_poc[0].LP_aktywny), OknoSzer - 300, OknoWys - 240, 20, WHITE);//testy


            DrawRectangle(0, 0, 50, 720, GRAY);//interfejs
            DrawRectangle(13, 98, 24, 144, DARKGRAY);//interfejs
            DrawRectangle(13, 288, 24, 144, DARKGRAY);//interfejs

            for (int i = 0; i < UFO.U_dzi_wytrzymalosc + 1; i++) {//HP pasek
                if (UFO.U_dzi_wytrzymalosc < 0.01) {
                    DrawText("Polegles...", 400, 400, 50, GREEN);
                    delay(2 * 1000); //freeze na 2 sekundy
                    rozgrywka = false;
                }
                if (i == 10) break;
                DrawRectangle(15, 100 + i * 14, 20, 12, GREEN);
            }
            for (int i = 0; i < UFO.U_dzi_energia + 1; i++) {//EN pasek
                if (UFO.U_dzi_energia < 0) {
                    DrawText("Brak energii...", 400, 400, 50, GREEN);
                    delay(2 * 1000);
                    rozgrywka = false;
                }
                if (i == 10) break;
                DrawRectangle(15, 290 + i * 14, 20, 12, BLUE);
            }
            droga = droga - UFO.U_predkosc_tla;
            if (droga - 0.0 < 0.001) {
                gracz.wyniki[POZIOM - 1] = w_wynik;
                //load_gracz_into_plik(&gracz, plik);
                //get_dane_txt(&gracz);

                rozgrywka = false;
            }

            DrawRectangle(0, 0, OknoSzer, 20.0, GRAY);
            DrawText(TextFormat("Droga: %lf", droga), 2.5 + 100.0, 2.5, 15, WHITE);//interf.
            DrawText(TextFormat("LP: %d", UFO.U_lek_pociski), 2.5 + 300.0, 2.5, 15, WHITE);//interf.
            DrawText(TextFormat("CP: %d", UFO.U_cie_pociski), 2.5 + 400.0, 2.5, 15, WHITE);//interf.
            DrawText(TextFormat("RP: %d", UFO.U_rakiety), 2.5 + 500.0, 2.5, 15, WHITE);//interf.
            DrawText(TextFormat("Predkosc: %lf", UFO.U_war_predkosc), 2.5 + 600.0, 2.5, 15, WHITE);//interf.

            //Rysowanie pausy
            if (pausa == 1)
            {
                DrawText("Pausa", screenWidth / 2.0 - 100.0, screenHeight / 2.0 - 50.0, 60, WHITE);
            }
        }
        EndDrawing();//koniec rysowania
    }
    //PRZEJSCIE WYJSCIA Z POZIOMU
unload:
    for (int i = 0; i < 3 * Mysliwce_maks; i++) {
        UnloadSound(mysliwce_spr[i].S_sound_atak);
    }
    for (int i = 0; i < Strzelcy_maks; i++) {
        UnloadSound(strzelcy_spr[i].S_sound_atak);
    }
    delete mysliwce_spr;
    delete strzelcy_spr;
    delete mysliwce;
    delete strzelcy;
    delete ogniki;
    delete M_cie_poc;
    delete M_lek_poc;
    delete M_tarcze;
    delete W_rak_poc;
    delete WS_lek_poc;
    delete WS_cie_poc;
    //PRZEJSCIE PKONIEC
    if (!rozgrywka) goto menugoing;
koniec:

    UnloadTexture(graj_button);
    UnloadTexture(tworcy_button);
    UnloadTexture(opcje_button);
    UnloadTexture(tablica_wyn_button);
    UnloadTexture(wyjdz_button);
    UnloadTexture(warsztat_button);
    UnloadTexture(poziomy_button);
    UnloadTexture(samouczek_button);
    UnloadTexture(menu);
    UnloadTexture(tworcy_tlo);
    UnloadTexture(powrot_button);
    UnloadTexture(pause_button);
    UnloadTexture(opcje_tlo);
    UnloadTexture(hard_button);
    UnloadTexture(medium_button);
    UnloadTexture(easy_button);
    UnloadTexture(s1_button);
    UnloadTexture(s2_button);
    UnloadTexture(warsztat_tlo);
    UnloadTexture(dodaj_button);
    UnloadTexture(dzi1);
    UnloadTexture(dzi_o);
    UnloadTexture(laser);
    UnloadTexture(laser_o);
    UnloadTexture(karab);
    UnloadTexture(karab_o);
    UnloadTexture(rakiet);
    UnloadTexture(rakiet_o);
    UnloadTexture(ref);
    UnloadTexture(ref_o);
    UnloadTexture(odrzut);
    UnloadTexture(odrzut_o);
    UnloadTexture(tarcz);
    UnloadTexture(plyt);
    UnloadTexture(plyt_e);

    for (int i = 0; i < 8; i++) {
        UnloadSound(spr[i].S_sound_atak);
    }
    /* for (int i = 0; i < 3*Mysliwce_maks; i++) {
         UnloadSound(mysliwce_spr[i].S_sound_atak);
     }
     for (int i = 0; i < Strzelcy_maks; i++) {
         UnloadSound(strzelcy_spr[i].S_sound_atak);
     }*/

    UnloadSound(s_laser1);
    UnloadSound(s_pusty);

    UnloadTexture(ufo);        // Texture unloading
    UnloadTexture(tlo);
    UnloadTexture(pusty);
    UnloadTexture(sta_dzialo);
    UnloadTexture(obr_dzialo);
    UnloadTexture(pociski_ciezkie);
    UnloadTexture(sta_karabin);
    UnloadTexture(obr_karabin);
    UnloadTexture(sta_wrakiet_off);
    UnloadTexture(obr_wrakiet_off);
    UnloadTexture(sta_wrakiet_on);
    UnloadTexture(obr_wrakiet_on);
    UnloadTexture(pociski_lekkie);
    UnloadTexture(ply_energetyczna);
    UnloadTexture(ply_pancerna);
    UnloadTexture(obr_laser);
    UnloadTexture(laser_wiazka);
    UnloadTexture(laser_boom);
    UnloadTexture(sta_laser);
    UnloadTexture(obr_reflektor_on);
    UnloadTexture(obr_reflektor_off);
    UnloadTexture(sta_reflektor_on);
    UnloadTexture(sta_reflektor_off);
    UnloadTexture(obr_odrzut_on);
    UnloadTexture(obr_odrzut_off);
    UnloadTexture(sta_odrzut_on);
    UnloadTexture(sta_odrzut_off);
    UnloadTexture(swiatlo);
    UnloadTexture(sta_tarcza_on);
    UnloadTexture(sta_tarcza_off);
    UnloadTexture(tarcza);
    UnloadTexture(tarcza_pkt);

    UnloadTexture(ognik_ciemny);
    UnloadTexture(ognik_jasny);
    UnloadTexture(ognik_zielony);
    UnloadTexture(ognik_zolty);
    UnloadTexture(ognik_niebieski);
    UnloadTexture(ognik_czerwony);
    UnloadTexture(pojazd_wiezyczka);
    UnloadTexture(pojazd_pila);

    UnloadTexture(M_ruch);
    UnloadTexture(M_w1);
    UnloadTexture(M_w2);
    UnloadTexture(M_w3);
    UnloadTexture(M_w4);
    UnloadTexture(M_w5);
    UnloadTexture(M_w6);
    UnloadTexture(M_w7);
    UnloadTexture(M_w8);
    UnloadTexture(M_w9);
    UnloadTexture(M_w10);

    UnloadTexture(rakieta);
    UnloadTexture(rakieta_ruch);
    UnloadTexture(R_w1);
    UnloadTexture(R_w2);
    UnloadTexture(R_w3);
    UnloadTexture(R_w4);
    UnloadTexture(R_w5);
    UnloadTexture(R_w6);
    UnloadTexture(R_w7);
    UnloadTexture(R_w8);
    UnloadTexture(R_w9);
    UnloadTexture(R_w10);

    CloseAudioDevice();

    CloseWindow();                // Close window and OpenGL context

    return 0;
}


void DODAJ_STRZELEC(char bron, char inteligencja, double X, double Y, char charakter, char trudnosc, SPR strzelcy_spr[], Strzelec strzelcy[], int RL_strzelcy) {
    //dodawanie przeciwnika. bron to sprzet, zapis w char jak przy ufo. Przyjmuje tylko r, l, k lub d. Inteligencja dostepna, nieobowiazkowa, tylko przy r.
    for (int i = 0; i < RL_strzelcy; i++) {
        if (strzelcy[i].WS_aktywnosc == 'z') {
            strzelcy[i].WS_generuj(bron, inteligencja, X, Y, charakter, i, trudnosc, strzelcy_spr);
            i = RL_strzelcy;
        }
    }
    /*Bronie:
    k - karabin
    l - laser
    d - dzialo
    r - rakiety

    inteligencja na true opcjonanie TYLKO przy rakietach

    Charaktery:
    z - zwykly - leci z tlem i strzela
    s - snajper - trzyma sie prawej czesci mapy i na dystans, strzela
    n - niszczyciel - probuje atakowac od tylu, trzyma sie mapy, strzela
    */

}


void DODAJ_MYSLIWIEC(char bron1, bool IQ1, char bron2, bool IQ2, char bron3, bool IQ3, double X, double Y, char charakter, char trudnosc, SPR mysliwce_spr[], Mysliwiec mysliwce[], int RL_mysliwce) {

    for (int i = 0; i < RL_mysliwce; i++) {
        if (mysliwce[i].WM_aktywnosc == 'z') {
            mysliwce[i].WM_generuj(bron1, IQ1, bron2, IQ2, bron3, IQ3, X, Y, charakter, 3 * i, trudnosc, mysliwce_spr);
            i = RL_mysliwce;
        }
    }

    /*Bronie:
    k - karabin
    l - laser
    d - dzialo
    r - rakiety
    0 - brak (tylko 3. bron)

    inteligencja na true opcjonanie TYLKO przy rakietach

    Charaktery:
    z - zwykly - leci z tlem i wlasna szybkoscia i strzela
    s - szturmowy - trzyma sie mapy, raczej prawej strony, atakuje frontalnie, strzela
    n - niszczyciel - krazy wokol gracza, rowniez poza widocznym obszarem, trzyma sie mapy, bardzo niebezpieczny, ustawiony bokiem do gracza, strzela
    o - ochroniarz - stacjonuje w prawej czesci mapy, strzela, gdy gracz sie zblizy.
    */
}

void DODAJ_OGNIK(double X, double Y, char charakter, char kolor, char trudnosc, Ognik ogniki[], int RL_ogniki) {

    for (int i = 0; i < RL_ogniki; i++) {
        if (ogniki[i].W_aktywnosc == 'z') {
            ogniki[i].W_generuj(X, Y, charakter, kolor, trudnosc);
            i = RL_ogniki;
        }
    }

    /*Kolory:
    c - ciemny (ukryty)
    z - zielony (szybki, duzy zasieg)
    y - zolty (anty karabin/dzialo
    r - czerwony (anty rakiety)
    n - niebieski (anty laser)

    Charaktery:
    z - zwykly - leci z tlem i zbliza sie z malej odleglosci
    o - obojetny - leci z tlem bez wlasnej inicjatywy
    a - agresywny - wiekszy zasieg, grozniejszy
    p - pila/pancerny, jak zwykly
    x - pila/pancerny, jak agresywny
    */

}
