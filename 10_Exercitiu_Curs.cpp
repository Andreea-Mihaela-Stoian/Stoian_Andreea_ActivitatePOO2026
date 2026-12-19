#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <string>

using namespace std;

class Curs {
private:
	static int numarCursuri;
	const int idCurs;
	char* denumire;
	int nrParticipanti;
	string* participanti; // vector dinamic de string-uri

public:
	// constructor fara parametri
	Curs() : idCurs(++numarCursuri) {
		this->denumire = new char[strlen("NECUNOSCUT") + 1];
		strcpy(this->denumire, "NECUNOSCUT");
		this->nrParticipanti = 0;
		this->participanti = nullptr;
	}

	// constructor cu parametri
	Curs(const char* denumire, int nrParticipanti, string* participanti) : idCurs(++numarCursuri) {
		if (denumire != nullptr && strlen(denumire) > 0) {
			this->denumire = new char[strlen(denumire) + 1];
			strcpy(this->denumire, denumire);
		}
		else {
			throw exception();
		}

		if (nrParticipanti > 0 && participanti != nullptr) {
			this->nrParticipanti = nrParticipanti;
			this->participanti = new string[this->nrParticipanti];
			for (int i = 0; i < this->nrParticipanti; i++) {
				this->participanti[i] = participanti[i];
			}
		}
		else {
			this->nrParticipanti = 0;
			this->participanti = nullptr;
		}
	}

	// destructor
	~Curs() {
		if (this->denumire != nullptr) {
			delete[] this->denumire;
			this->denumire = nullptr;
		}
		if (this->participanti != nullptr) {
			delete[] this->participanti;
			this->participanti = nullptr;
		}
	}

	// constructor de copiere
	Curs(const Curs& copie) : idCurs(++numarCursuri) {
		if (copie.denumire != nullptr) {
			this->denumire = new char[strlen(copie.denumire) + 1];
			strcpy(this->denumire, copie.denumire);
		}
		else {
			this->denumire = nullptr;
		}

		this->nrParticipanti = copie.nrParticipanti;
		if (copie.participanti != nullptr && copie.nrParticipanti > 0) {
			this->participanti = new string[this->nrParticipanti];
			for (int i = 0; i < this->nrParticipanti; i++) {
				this->participanti[i] = copie.participanti[i];
			}
		}
		else {
			this->participanti = nullptr;
		}
	}

	// operator = de atribuire
	Curs& operator=(const Curs& copie) {
		if (this != &copie) {
			// eliberare memorie veche
			if (this->denumire != nullptr) {
				delete[] this->denumire;
				this->denumire = nullptr;
			}
			if (this->participanti != nullptr) {
				delete[] this->participanti;
				this->participanti = nullptr;
			}

			// copiere adanca (deep copy)
			if (copie.denumire != nullptr) {
				this->denumire = new char[strlen(copie.denumire) + 1];
				strcpy(this->denumire, copie.denumire);
			}
			this->nrParticipanti = copie.nrParticipanti;
			if (copie.participanti != nullptr && copie.nrParticipanti > 0) {
				this->participanti = new string[this->nrParticipanti];
				for (int i = 0; i < this->nrParticipanti; i++) {
					this->participanti[i] = copie.participanti[i];
				}
			}
		}
		return *this;
	}

	// operator de afisare <<
	friend ostream& operator<<(ostream& out, const Curs& c) {
		out << endl << "ID Curs: " << c.idCurs;
		out << endl << "Denumire: " << (c.denumire != nullptr ? c.denumire : "N/A");
		out << endl << "Nr Participanti: " << c.nrParticipanti;
		if (c.participanti != nullptr && c.nrParticipanti > 0) {
			out << endl << "Participanti: ";
			for (int i = 0; i < c.nrParticipanti - 1; i++) {
				out << c.participanti[i] << ", ";
			}
			out << c.participanti[c.nrParticipanti - 1];
		}
		out << endl;
		return out;
	}
};

// initializare atribut static
int Curs::numarCursuri = 0;

int main() {
	// 1. Testare constructor fara parametri
	Curs c1;
	cout << "--- Curs 1 (implicit) ---";
	cout << c1;

	// 2. Testare constructor cu parametri
	string lista1[3] = { "Ana", "Mihai", "Ioana" };
	string lista2[2] = { "Vlad", "Elena" };
	Curs c2("Programare C++", 3, lista1);
	Curs c3("Baze de Date", 2, lista2);

	cout << "\n--- Curs 2 ---";
	cout << c2;
	cout << "\n--- Curs 3 ---";
	cout << c3;

	// 3. Testare constructor de copiere
	Curs c4 = c2;
	cout << "\n--- Curs 4 (copie dupa Curs 2) ---";
	cout << c4;

	// 4. Testare operator = (inclusiv auto-atribuire)
	c1 = c3;
	c1 = c1;
	cout << "\n--- Curs 1 dupa atribuire (c1 = c3) ---";
	cout << c1;

	return 0;
}