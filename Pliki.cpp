#include "PLIKI.h"
#include <fstream>
#include <iostream>
#include <string>
#include <cctype>
void wczytaj_fabula(fabula* fab)
{
	fab->poziom_f[0] = "Na pierwszej planecie, Viridia, gracz odkrywa, ¿e zasoby potrzebne do tej staro¿ytnej broni to rzadkie kryszta³y, jedynie w dalekiej orbicie cia³a niebieskiego.Spotyka(nie) przyjazne istoty, które(nie) pomagaj¹ mu zebraæ pierwsze kryszta³y, ucz¹c jednoczeœnie podstawowych umiejêtnoœci latania i strzelania.";
	fab->poziom_f[1] = "Ignis to planeta o niebezpiecznej troposferze, a gracz musi unikaæ potê¿nych meteorytów  i walki z istotami przystosowanymi do skrajnych warunków. Znajduje nowe uzbrojenie, pozwalaj¹ce na przetrwanie w ekstremalnych temperaturach.";
	fab->poziom_f[2] = "Na Nimbusie gracz eksploruje chmurzaste obszary niskiej orbity planety, staraj¹c siê zdobyæ gazowy sk³adnik niezbêdny do zasilenia tarczy ochronnej dla statku UFO. Walka z nowymi przeciwnikami wymaga zwinnoœci i umiejêtnoœci unikania.";
	fab->poziom_f[3] = "Ta planeta zawiera pozosta³oœci po rasie ludzkiej, szczególnie zaœmiecon¹ ich starsz¹ technologi¹. Gracz musi odnaleŸæ stary transmitter aby, ponownie uzyskaæ po³¹czenie z central¹, gdy¿ podczas skoku nadœwietlnego sztorm solarny zniszczy³ systemy komunikacyjne. Tu g³ównie problemem s¹ du¿e sterty lataj¹cych œmieci kosmicznych.";
	fab->poziom_f[4] = "W orbicie planety Aqualis gracz odkrywa, ¿e planetê nawiedzaj¹ potê¿ne burze magnetyczne, które zak³ócaj¹ uk³ad komunikacyjny i energetyczny statku. Gracz musi zebraæ magnetyczne minera³y z kilku zniszczonych satelitów w orbicie, aby uchroniæ siê przed sztormem magnetycznym, znajduj¹c przy tym kolejn¹  czêœæ staro¿ytnej broni.";
	fab->poziom_f[5] = "Na planecie Mechanika, stacja orbitalna jest zainfekowana przez wirusa, który zagra¿a planecie i jej ksiê¿ycu. Gracz musi zlokalizowaæ i zniszczyæ zaka¿one czêœci stacji kosmicznej, aby zapobiec  katastrofie biologicznej.";
	fab->poziom_f[6] = "Gracz dociera do orbity planety Cybersilva, na której istnieje zaawansowana sztuczna inteligencja, która jest gotowa do zniszczenia planety. Gracz musi z³amaæ kody bezpieczeñstwa i skonfigurowaæ systemy obronne, aby zapobiec atakowi SI na planetê.";
	fab->poziom_f[7] = "Na orbicie planety Obscura gracz musi u¿ywaæ reflektorów zainstalowanych na statku, aby prze³amaæ ciemnoœæ i odkryæ ukryte z³o¿a energii. Jednak podczas tego zadania napotyka na obce sondy, które próbuj¹ przeszkodziæ w zdobywaniu informacji.";
	fab->poziom_f[8] = "Orbita Luminary jest pe³na zaskakuj¹cych zjawisk kosmicznych. Gracz musi unikaæ sztormów solarnych w postaci na³adowanych ogników oraz kolejnych asteroid, zdobywaj¹c jednoczeœnie energiê z gwiazd, aby zasiliæ systemy obronne i przetrwaæ z³e warunki lotu w jej orbicie.";
	fab->poziom_f[9] = "Ostatni poziom skupia siê na planecie Xylon, gdzie gracz musi zintegrowaæ wszystkie zdobyte technologie i zasoby, aby pokonaæ  bossa i zatrzymaæ nadchodz¹c¹ katastrofê. Jednak na drodze staj¹ mu równie¿ niebezpieczne asteroidy i inne przeszkody.";
}
void initialize(gracz* gracz)
{
	gracz->id = 0;
	for (int i = 0; i < 10; i++) gracz->lv[i] = 0;
	for (int i = 0; i < 4; i++)gracz->systemy[i] = 0;
	gracz->pieniadze = 0;
	gracz->S_rodzaj_gr = 0;
	gracz->S_inteligencja_gr = 0;
	gracz->S_typ_gr = 0;
	gracz->klawisz_gr = 0;
	gracz->U_lek_pociski_gr = 0;
	gracz->U_cie_pociski_gr = 0;
	gracz->U_rakiety_gr = 0;
	gracz->U_akumulatory_gr = 0;
	for (int i = 0; i < 10; i++) gracz->wyniki[i] = 0;
	//wedle starego dobrego standardu C/C++ reszta siê na null zainicjuje...
}
// Funkcja szyfruj¹ca ROT13
std::string SzyfrujROT13(const std::string& wejscie) {
	std::string wynik = wejscie;

	for (char& c : wynik) {
		if (std::isalpha(c)) {
			char podstawa = std::islower(c) ? 'a' : 'A';
			c = (c - podstawa + 13) % 26 + podstawa;
		}
	}

	return wynik;
}

// Funkcja odszyfrowuj¹ca ROT13
std::string OdszyfrujROT13(const std::string& wejscie) {
	// Odszyfrowanie ROT13 to to samo co zaszyfrowanie ROT13
	return SzyfrujROT13(wejscie);
}

// Funkcja szyfruj¹ca i odszyfrowuj¹ca plik tekstowy za pomoc¹ ROT13
void SzyfrujOdszyfrujPlikROT13(const std::string& nazwaPlikuWejWy, bool szyfruj) {
	std::ifstream plikWejWy(nazwaPlikuWejWy);
	std::ofstream plikTemp("temp.txt");

	if (!plikWejWy.is_open()) {
		std::cerr << "Nie uda³o siê otworzyæ pliku wejœciowego." << std::endl;
		return;
	}

	if (!plikTemp.is_open()) {
		std::cerr << "Nie uda³o siê otworzyæ pliku tymczasowego." << std::endl;
		plikWejWy.close();
		return;
	}

	std::string linia;
	while (std::getline(plikWejWy, linia)) {
		if (szyfruj) {
			plikTemp << SzyfrujROT13(linia) << std::endl;
		}
		else {
			plikTemp << OdszyfrujROT13(linia) << std::endl;
		}
	}

	std::cout << (szyfruj ? "Szyfrowanie" : "Odszyfrowywanie") << " ROT13 zakoñczone." << std::endl;

	plikWejWy.close();
	plikTemp.close();

	// Zamiana pliku wejœciowego na plik tymczasowy
	std::remove(nazwaPlikuWejWy.c_str());
	std::rename("temp.txt", nazwaPlikuWejWy.c_str());
}
bool czy_pusty_plik(std::fstream& plik) {
	return(plik.peek() == std::ifstream::traits_type::eof());
}
void update_info_plik(gracz* gracz, std::fstream& plik)
{
	plik.open("gracz_test.txt", std::ios::out | std::ios::app);
	//if (!plik.good()) exit(-1);
	while (plik.is_open()) {
		//if (!czy_pusty_plik(plik)) break;
		plik << "id: \n";
		plik << gracz->id;
		plik << "\n";
		plik << "Levele: \n";

		for (int i = 0, j = 0; i < 10; i++) {
			plik << i + 1;
			plik << "\t";
			plik << gracz->lv[i];
			plik << "\n";
			j++;
		}

		plik << "\n";
		plik << "Systemy: ";
		for (int i = 0; i < (int)(sizeof(gracz->systemy) / sizeof(bool)) - 1; i++) {
			plik << gracz->systemy[i];
			plik << " ";
			plik << gracz->systemy[i + 1];
		}

		plik << "\nPieniadze: ";
		plik << gracz->pieniadze;
		plik << "\nS_rodzaj: ";
		plik << gracz->S_rodzaj_gr;
		plik << "\nS_inteligencja: ";
		plik << gracz->S_inteligencja_gr;
		plik << "\nS_typ; ";
		plik << gracz->S_typ_gr;
		plik << "\nklawisz: ";
		plik << gracz->klawisz_gr;
		plik << "\nU_lek_pociski: ";
		plik << gracz->U_lek_pociski_gr;
		plik << "\nU_cie_pociski: ";
		plik << gracz->U_cie_pociski_gr;
		plik << "\nU_rakiety: ";
		plik << gracz->U_rakiety_gr;
		plik << "\nU_Akumulatory";
		plik << gracz->U_akumulatory_gr;
		plik << "\n";
		plik << 'X';

		plik.close();
	}
	SzyfrujOdszyfrujPlikROT13("gracz_test.txt", true);
}
void clear_plik(std::fstream& plik)
{
	plik.open("gracz_test.txt", std::ios::out | std::ios::trunc);
	plik.close();
}
void info_gracz(gracz* gracz)
{
	{
		std::cout << "id: " << gracz->id;
		std::cout << "\n";
		for (int i = 0; i < 10; i++) {
			std::cout << "lv[" << i + 1 << "]: " << gracz->lv[i] << std::endl;
		}
		std::cout << "\n";
		for (int i = 0; i < 4; i++) {
			std::cout << "systemy[" << i + 1 << "]: " << gracz->systemy[i] << std::endl;
		}
		std::cout << "\n";
		std::cout << "pieniadze: " << gracz->pieniadze << std::endl;
		std::cout << "\n";
		std::cout << "S_rodzaj_gr: " << gracz->S_rodzaj_gr << std::endl;
		std::cout << "S_inteligencja_gr: " << gracz->S_inteligencja_gr << std::endl;
		std::cout << "S_typ_gr: " << gracz->S_typ_gr << std::endl;
		std::cout << "klawisz_gr: " << gracz->klawisz_gr << std::endl;
		std::cout << "U_lek_pociski_gr: " << gracz->U_lek_pociski_gr << std::endl;
		std::cout << "U_cie_pociski_gr: " << gracz->U_cie_pociski_gr << std::endl;
		std::cout << "U_rakiety_gr: " << gracz->U_rakiety_gr << std::endl;
		std::cout << "U_akumulatory_gr : " << gracz->U_akumulatory_gr << std::endl;
		std::cout << "\n";
		for (int i = 0; i < 10; i++) {
			std::cout << "wyniki[ " << i + 1 << "]: " << gracz->wyniki[i] << std::endl;
		}
	}
}
void info_plik(std::fstream& plik) { //przyjmujemy ze plik jest szyfrowany
	SzyfrujOdszyfrujPlikROT13("gracz_test.txt", false);
	std::string tekst;
	std::string base;
	int counter = 0;
	plik.open("gracz_test.txt", std::ios::in);

	if (!plik.is_open()) {
		std::cerr << "Blad otwierania pliku!" << std::endl;
		return;
	}

	std::cout << "info gracza test:" << std::endl;

	while (std::getline(plik, tekst, 'X')) {
		base = tekst;
		std::cout << tekst << std::endl;
	}
	//std::cout << "\nIlosc wywolan getline: " << counter << std::endl;
	//for (int i = 0; i < base.length(); i++) std::cout << base[i] << ""; // dzia³a
	//std::cout << std::endl;
	plik.close();
	SzyfrujOdszyfrujPlikROT13("gracz_test.txt", true);
}
void load_gracz_into_plik(gracz* gracz, std::fstream& plik) { //przyjmujemy ze plik jest szyfrowany i wk³adamy dane w ten plik

	if (!czy_pusty_plik(plik)) clear_plik(plik);
	update_info_plik(gracz, plik);

}
void get_dane_txt(gracz* gracz) {
	std::fstream plik;
	plik.open("dane.txt", std::ios::in | std::ios::app);
	while (plik.is_open()) {
		plik << gracz->id;
		plik << "\\";
		for (int i = 0; i < 10; i++) {
			plik << gracz->lv[i];
			plik << "\\";
		}
		for (int j = 0; j < 4; j++) {
			plik << gracz->systemy[j];
			plik << "\\";
		}
		plik << gracz->pieniadze;
		plik << "\\";
		plik << gracz->S_rodzaj_gr;
		plik << "\\";
		plik << gracz->S_inteligencja_gr;
		plik << "\\";
		plik << gracz->S_typ_gr;
		plik << "\\";
		plik << gracz->klawisz_gr;
		plik << "\\";
		plik << gracz->U_lek_pociski_gr;
		plik << "\\";
		plik << gracz->U_cie_pociski_gr;
		plik << "\\";
		plik << gracz->U_rakiety_gr;
		plik << "\\";
		plik << gracz->U_akumulatory_gr;
		plik << "\\";
		for (int i = 0; i < 10; i++) {
			plik << gracz->wyniki[i];
			plik << "\\";
		}
	}
	plik.close();

}