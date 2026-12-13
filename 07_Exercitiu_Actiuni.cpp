#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>

using namespace std;

class Actiune {
private:
	static int numarActiuni;
	const int idActiune;
	char* simbolBursier;
	double pretCurent;

public:
	// constructor fara parametri
	Actiune() : idActiune(++numarActiuni) {
		this->simbolBursier = new char[strlen("NECUNOSCUT") + 1];
		strcpy(this->simbolBursier, "NECUNOSCUT");
		this->pretCurent = 0.0;
	}

	// constructor cu parametri
	Actiune(const char* simbolBursier, double pretCurent) : idActiune(++numarActiuni) {
		if (simbolBursier != nullptr && strlen(simbolBursier) > 0) {
			this->simbolBursier = new char[strlen(simbolBursier) + 1];
			strcpy(this->simbolBursier, simbolBursier);
		}
		else {
			throw exception();
		}

		if (pretCurent > 0) {
			this->pretCurent = pretCurent;
		}
		else {
			delete[] this->simbolBursier;
			this->simbolBursier = nullptr;
			throw exception();
		}
	}

	// destructor
	~Actiune() {
		if (this->simbolBursier != nullptr) {
			delete[] this->simbolBursier;
			this->simbolBursier = nullptr;
		}
	}

	// constructor de copiere
	Actiune(const Actiune& copie) : idActiune(++numarActiuni) {
		if (copie.simbolBursier != nullptr) {
			this->simbolBursier = new char[strlen(copie.simbolBursier) + 1];
			strcpy(this->simbolBursier, copie.simbolBursier);
		}
		else {
			this->simbolBursier = nullptr;
		}
		this->pretCurent = copie.pretCurent;
	}

	// operator = de atribuire
	Actiune& operator=(const Actiune& copie) {
		if (this != &copie) {
			if (this->simbolBursier != nullptr) {
				delete[] this->simbolBursier;
				this->simbolBursier = nullptr;
			}
			if (copie.simbolBursier != nullptr) {
				this->simbolBursier = new char[strlen(copie.simbolBursier) + 1];
				strcpy(this->simbolBursier, copie.simbolBursier);
			}
			else {
				this->simbolBursier = nullptr;
			}
			this->pretCurent = copie.pretCurent;
		}
		return *this;
	}

	// operator de afisare <<
	friend ostream& operator<<(ostream& out, const Actiune& a) {
		out << endl << "ID Actiune: " << a.idActiune;
		out << endl << "Simbol Bursier: " << (a.simbolBursier != nullptr ? a.simbolBursier : "N/A");
		out << endl << "Pret Curent: " << a.pretCurent << " RON" << endl;
		return out;
	}

	// operator preincrementare ++Actiune (majoreaza pretul curent cu 1%)
	Actiune& operator++() {
		this->pretCurent = this->pretCurent * 1.01;
		return *this;
	}

	// operator postincrementare Actiune++ (majoreaza pretul curent cu 1%)
	Actiune operator++(int) {
		Actiune copie = *this;
		this->pretCurent = this->pretCurent * 1.01;
		return copie;
	}

	// operator > (compara doua actiuni in functie de pretul curent)
	bool operator>(const Actiune& a) const {
		return this->pretCurent > a.pretCurent;
	}
};

// initializare atribut static
int Actiune::numarActiuni = 0;

int main() {
	// 1. Testare constructor fara parametri
	Actiune a1;
	cout << "--- Actiune 1 (implicita) ---";
	cout << a1;

	// 2. Testare constructor cu parametri
	Actiune a2("TLV", 28.50);
	Actiune a3("SNP", 0.72);
	cout << "\n--- Actiune 2 ---";
	cout << a2;
	cout << "\n--- Actiune 3 ---";
	cout << a3;

	// 3. Testare constructor de copiere
	Actiune a4 = a2;
	cout << "\n--- Actiune 4 (copie dupa Actiune 2) ---";
	cout << a4;

	// 4. Testare operator = (inclusiv auto-atribuire)
	a1 = a3;
	a1 = a1;
	cout << "\n--- Actiune 1 dupa atribuire (a1 = a3) ---";
	cout << a1;

	// 5. Testare operatori de incrementare prefixata si postfixata (+1%)
	cout << "\n--- Testare ++a2 (prefixat) ---";
	cout << ++a2;

	cout << "\n--- Testare a2++ (postfixat - afiseaza valoarea dinainte) ---";
	cout << a2++;
	cout << "\n--- Actiune 2 dupa postincrementare ---";
	cout << a2;

	// 6. Testare operator >
	if (a2 > a3) {
		cout << "\nActiunea 2 are un pret curent mai mare decat Actiunea 3." << endl;
	}
	else {
		cout << "\nActiunea 2 NU are un pret curent mai mare decat Actiunea 3." << endl;
	}

	return 0;
}