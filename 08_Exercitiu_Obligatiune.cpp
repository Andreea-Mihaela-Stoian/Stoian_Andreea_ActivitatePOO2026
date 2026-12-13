#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>

using namespace std;

class Obligatiune {
private:
	static int numarObligatiuni;
	const int idObligatiune;
	char* emitent;
	double valoareCupon;

public:
	// constructor fara parametri
	Obligatiune() : idObligatiune(++numarObligatiuni) {
		this->emitent = new char[strlen("NECUNOSCUT") + 1];
		strcpy(this->emitent, "NECUNOSCUT");
		this->valoareCupon = 0.0;
	}

	// constructor cu parametri
	Obligatiune(const char* emitent, double valoareCupon) : idObligatiune(++numarObligatiuni) {
		if (emitent != nullptr && strlen(emitent) > 0) {
			this->emitent = new char[strlen(emitent) + 1];
			strcpy(this->emitent, emitent);
		}
		else {
			throw exception();
		}

		if (valoareCupon > 0) {
			this->valoareCupon = valoareCupon;
		}
		else {
			delete[] this->emitent;
			this->emitent = nullptr;
			throw exception();
		}
	}

	// destructor
	~Obligatiune() {
		if (this->emitent != nullptr) {
			delete[] this->emitent;
			this->emitent = nullptr;
		}
	}

	// constructor de copiere
	Obligatiune(const Obligatiune& copie) : idObligatiune(++numarObligatiuni) {
		if (copie.emitent != nullptr) {
			this->emitent = new char[strlen(copie.emitent) + 1];
			strcpy(this->emitent, copie.emitent);
		}
		else {
			this->emitent = nullptr;
		}
		this->valoareCupon = copie.valoareCupon;
	}

	// operator = de atribuire
	Obligatiune& operator=(const Obligatiune& copie) {
		if (this != &copie) {
			if (this->emitent != nullptr) {
				delete[] this->emitent;
				this->emitent = nullptr;
			}
			if (copie.emitent != nullptr) {
				this->emitent = new char[strlen(copie.emitent) + 1];
				strcpy(this->emitent, copie.emitent);
			}
			else {
				this->emitent = nullptr;
			}
			this->valoareCupon = copie.valoareCupon;
		}
		return *this;
	}

	// operator de afisare <<
	friend ostream& operator<<(ostream& out, const Obligatiune& o) {
		out << endl << "ID Obligatiune: " << o.idObligatiune;
		out << endl << "Emitent: " << (o.emitent != nullptr ? o.emitent : "N/A");
		out << endl << "Valoare Cupon: " << o.valoareCupon << " RON" << endl;
		return out;
	}

	// operator predecrementare --Obligatiune (scade valoarea cuponului cu 1%)
	Obligatiune& operator--() {
		this->valoareCupon = this->valoareCupon * 0.99;
		return *this;
	}

	// operator postdecrementare Obligatiune-- (scade valoarea cuponului cu 1%)
	Obligatiune operator--(int) {
		Obligatiune copie = *this;
		this->valoareCupon = this->valoareCupon * 0.99;
		return copie;
	}

	// operator < (compara doua obligatiuni in functie de valoarea cuponului)
	bool operator<(const Obligatiune& o) const {
		return this->valoareCupon < o.valoareCupon;
	}
};

// initializare atribut static
int Obligatiune::numarObligatiuni = 0;

int main() {
	// 1. Testare constructor fara parametri
	Obligatiune o1;
	cout << "--- Obligatiune 1 (implicita) ---";
	cout << o1;

	// 2. Testare constructor cu parametri
	Obligatiune o2("Ministerul Finantelor", 7.25);
	Obligatiune o3("Primaria Bucuresti", 8.90);
	cout << "\n--- Obligatiune 2 ---";
	cout << o2;
	cout << "\n--- Obligatiune 3 ---";
	cout << o3;

	// 3. Testare constructor de copiere
	Obligatiune o4 = o2;
	cout << "\n--- Obligatiune 4 (copie dupa Obligatiune 2) ---";
	cout << o4;

	// 4. Testare operator = (inclusiv auto-atribuire)
	o1 = o3;
	o1 = o1;
	cout << "\n--- Obligatiune 1 dupa atribuire (o1 = o3) ---";
	cout << o1;

	// 5. Testare operatori de decrementare prefixata si postfixata (-1%)
	cout << "\n--- Testare --o2 (prefixat) ---";
	cout << --o2;

	cout << "\n--- Testare o2-- (postfixat - afiseaza valoarea dinainte) ---";
	cout << o2--;
	cout << "\n--- Obligatiune 2 dupa postdecrementare ---";
	cout << o2;

	// 6. Testare operator <
	if (o2 < o3) {
		cout << "\nObligatiunea 2 are o valoare a cuponului mai mica decat Obligatiunea 3." << endl;
	}
	else {
		cout << "\nObligatiunea 2 NU are o valoare a cuponului mai mica decat Obligatiunea 3." << endl;
	}

	return 0;
}