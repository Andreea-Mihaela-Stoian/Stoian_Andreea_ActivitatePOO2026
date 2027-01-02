#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <fstream>
#include <set>

using namespace std;

// exceptie personalizata
class ExceptieCustom : public exception {
private:
	string mesaj;
public:
	// constructor cu parametru
	ExceptieCustom(const char* mesaj) : mesaj(mesaj) {}

	// suprascriere metoda what()
	const char* what() const noexcept override {
		return this->mesaj.c_str();
	}
};

// clasa pentru compunere (has-a)
class Departament {
private:
	string denumire;
	string oras;

public:
	// constructor implicit si cu parametri
	Departament(string denumire = "N/A", string oras = "Bucuresti")
		: denumire(denumire), oras(oras) {
	}

	// getter denumire
	string getDenumire() const {
		return this->denumire;
	}

	// getter oras
	string getOras() const {
		return this->oras;
	}

	// setter denumire
	void setDenumire(string denumire) {
		this->denumire = denumire;
	}

	// setter oras
	void setOras(string oras) {
		this->oras = oras;
	}
};

// clasa de baza abstracta
class Angajat {
protected:
	int marca;
	string nume;
	float salariu;

public:
	static const float SALARIU_MINIM;

	// constructor fara parametri
	Angajat() : marca(0), nume("Anonim"), salariu(3000) {}

	// constructor cu parametri
	Angajat(int marcaA, string numeA, float salariuA)
		: marca(marcaA), nume(numeA), salariu(salariuA) {
		if (salariu < SALARIU_MINIM) {
			throw ExceptieCustom("Salariul este sub minim!");
		}
	}

	// metoda virtuala de afisare
	virtual void afisare() {
		cout << endl << "Marca: " << this->marca;
		cout << endl << "Nume: " << this->nume;
		cout << endl << "Salariu: " << this->salariu << " RON";
	}

	// destructor virtual
	virtual ~Angajat() {}

	// metoda virtuala pura
	virtual float calculeazaBonus() = 0;
};

const float Angajat::SALARIU_MINIM = 2000;

// clasa derivata (is-a)
class Manager : public Angajat {
private:
	float bonusConducere;
	Departament departament;

public:
	// constructor fara parametri
	Manager() : Angajat(), bonusConducere(500), departament() {}

	// constructor cu parametri
	Manager(int marca, string nume, float salariu, float bonusConducere, string dep, string oras)
		: Angajat(marca, nume, salariu), bonusConducere(bonusConducere), departament(dep, oras) {
		if (bonusConducere < 0) {
			throw ExceptieCustom("Bonusul nu poate fi negativ!");
		}
	}

	// suprascriere metoda afisare
	void afisare() override {
		this->Angajat::afisare();
		cout << endl << "Bonus conducere: " << this->bonusConducere << " RON";
		cout << endl << "Departament: " << this->departament.getDenumire();
		cout << endl << "Oras: " << this->departament.getOras();
	}

	// implementare metoda virtuala pura
	float calculeazaBonus() override {
		return this->bonusConducere;
	}

	// operator = de atribuire
	Manager& operator=(const Manager& altul) {
		if (this != &altul) {
			this->marca = altul.marca;
			this->nume = altul.nume;
			this->salariu = altul.salariu;
			this->bonusConducere = altul.bonusConducere;
			this->departament.setDenumire(altul.departament.getDenumire());
			this->departament.setOras(altul.departament.getOras());
		}
		return *this;
	}

	// operator < (necesar pentru sortarea in std::set)
	bool operator<(const Manager& m) const {
		return this->salariu < m.salariu;
	}
};

int main() {
	try {
		Manager m1(101, "Popescu", 9500, 2000, "IT", "Bucuresti");
		Manager m2(102, "Ionescu", 8200, 1500, "HR", "Cluj");
		Manager m3(103, "Georgescu", 11000, 2500, "Financiar", "Iasi");

		cout << "--- Manager 1 ---";
		m1.afisare();
		cout << endl;

		cout << "\n--- Manager 2 ---";
		m2.afisare();
		cout << endl;

		cout << "\n--- Manager 3 ---";
		m3.afisare();
		cout << endl;
	}
	catch (const ExceptieCustom& ex) {
		cout << endl << "Eroare: " << ex.what() << endl;
	}

	return 0;
}