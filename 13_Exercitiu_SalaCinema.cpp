#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>

using namespace std;

class SalaCinema {
private:
	static int nrSali;
	const int idSala;
	string numeFilm;
	int nrLocuri;
	bool* locuriOcupate; // vector dinamic de bool (true = ocupat, false = liber)

public:
	// constructor fara parametri
	SalaCinema() : idSala(++nrSali) {
		this->numeFilm = "Nespecificat";
		this->nrLocuri = 0;
		this->locuriOcupate = nullptr;
	}

	// constructor cu parametri
	SalaCinema(string numeFilm, int nrLocuri, bool* locuriOcupate) : idSala(++nrSali) {
		if (numeFilm.length() > 0) {
			this->numeFilm = numeFilm;
		}
		else {
			throw exception();
		}

		if (nrLocuri > 0 && locuriOcupate != nullptr) {
			this->nrLocuri = nrLocuri;
			this->locuriOcupate = new bool[this->nrLocuri];
			for (int i = 0; i < this->nrLocuri; i++) {
				this->locuriOcupate[i] = locuriOcupate[i];
			}
		}
		else {
			this->nrLocuri = 0;
			this->locuriOcupate = nullptr;
		}
	}

	// destructor
	~SalaCinema() {
		if (this->locuriOcupate != nullptr) {
			delete[] this->locuriOcupate;
			this->locuriOcupate = nullptr;
		}
	}

	// constructor de copiere
	SalaCinema(const SalaCinema& copie) : idSala(++nrSali) {
		this->numeFilm = copie.numeFilm;
		this->nrLocuri = copie.nrLocuri;
		if (copie.locuriOcupate != nullptr && copie.nrLocuri > 0) {
			this->locuriOcupate = new bool[this->nrLocuri];
			for (int i = 0; i < this->nrLocuri; i++) {
				this->locuriOcupate[i] = copie.locuriOcupate[i];
			}
		}
		else {
			this->locuriOcupate = nullptr;
		}
	}

	// operator = de atribuire
	SalaCinema& operator=(const SalaCinema& copie) {
		if (this != &copie) {
			this->numeFilm = copie.numeFilm;
			this->nrLocuri = copie.nrLocuri;
			if (this->locuriOcupate != nullptr) {
				delete[] this->locuriOcupate;
				this->locuriOcupate = nullptr;
			}
			if (copie.locuriOcupate != nullptr && copie.nrLocuri > 0) {
				this->locuriOcupate = new bool[this->nrLocuri];
				for (int i = 0; i < this->nrLocuri; i++) {
					this->locuriOcupate[i] = copie.locuriOcupate[i];
				}
			}
		}
		return *this;
	}

	// operator de afisare <<
	friend ostream& operator<<(ostream& out, const SalaCinema& s) {
		out << endl << "ID Sala: " << s.idSala;
		out << endl << "Film: " << s.numeFilm;
		out << endl << "Nr Locuri: " << s.nrLocuri;
		if (s.locuriOcupate != nullptr && s.nrLocuri > 0) {
			out << endl << "Stare locuri: ";
			for (int i = 0; i < s.nrLocuri; i++) {
				out << (s.locuriOcupate[i] ? "[X]" : "[O]") << " ";
			}
		}
		out << endl;
		return out;
	}

	// operator ! (verifica daca sala este complet goala - niciun loc ocupat)
	bool operator!() const {
		for (int i = 0; i < this->nrLocuri; i++) {
			if (this->locuriOcupate[i] == true) {
				return false;
			}
		}
		return true;
	}

	// operator cast explicit la int (numara cate locuri libere mai sunt)
	explicit operator int() const {
		int libere = 0;
		for (int i = 0; i < this->nrLocuri; i++) {
			if (!this->locuriOcupate[i]) {
				libere++;
			}
		}
		return libere;
	}

	// operator [] (rezerva sau elibereaza un loc dupa index)
	bool& operator[](int index) {
		if (index >= 0 && index < this->nrLocuri) {
			return this->locuriOcupate[index];
		}
		else {
			throw exception();
		}
	}
};

int SalaCinema::nrSali = 0;

int main() {
	SalaCinema s1;
	bool locuri[5] = { true, false, true, true, false };
	SalaCinema s2("Dune: Part Two", 5, locuri);
	SalaCinema s3 = s2;
	s1 = s2;

	cout << "--- Sala 1 ---" << s1;
	cout << "\n--- Sala 2 ---" << s2;
	cout << "\n--- Sala 3 ---" << s3;

	cout << "\nLocuri libere in Sala 2: " << int(s2) << endl;

	s2[1] = true; // rezervam locul de pe indexul 1
	cout << "--- Sala 2 dupa rezervarea locului 1 ---" << s2;

	if (!s2) {
		cout << "\nSala 2 este complet goala." << endl;
	}
	else {
		cout << "\nSala 2 are spectatori." << endl;
	}

	return 0;
}