#pragma once
#include <iostream>
#include <fstream>
#include "raylib.h"
#include <string.h>
typedef struct fabula {
    std::string poziom_f[10];
}fabula;

//#include "szyfrowanie_player.cpp"
typedef struct gracz {
    unsigned int id;
    int lv[10];
    bool systemy[4];
    int pieniadze;
    //dla spr
    char S_rodzaj_gr;
    bool S_inteligencja_gr;
    char S_typ_gr;
    char klawisz_gr;
    // dla ufo
    int U_lek_pociski_gr;//amunicja
    int U_cie_pociski_gr;//amunicja
    int U_rakiety_gr;//amunicja
    int U_akumulatory_gr;//dodatkowy magazyn energii;
    int wyniki[10]; //wyniki za poszczegolne poziomy 

} gracz;
void wczytaj_fabula(fabula* fab);
void initialize(gracz* gracz);
void update_info_plik(gracz* gracz, std::fstream& plik);
void clear_plik(std::fstream& plik);
void info_plik(std::fstream& plik);
void info_gracz(gracz* gracz);
bool czy_pusty_plik(std::fstream& plik);
void SzyfrujOdszyfrujPlikROT13(const std::string& nazwaPlikuWejWy, bool szyfruj);
std::string OdszyfrujROT13(const std::string& wejscie);
std::string SzyfrujROT13(const std::string& wejscie);
void load_gracz_into_plik(gracz* gracz, std::fstream& plik);
void get_dane_txt(gracz* gracz);