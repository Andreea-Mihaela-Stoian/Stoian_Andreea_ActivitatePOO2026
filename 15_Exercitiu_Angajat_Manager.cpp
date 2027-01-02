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

	// serializare binara (salvare in fisier .bin)
	void serializareBinara(ofstream& fout) const {
		fout.write(reinterpret_cast<const char*>(&this->marca), sizeof(this->marca));

		int lungimeNume = (int)this->nume.size();
		fout.write(reinterpret_cast<const char*>(&lungimeNume), sizeof(lungimeNume));
		fout.write(this->nume.c_str(), sizeof(char) * lungimeNume);

		fout.write(reinterpret_cast<const char*>(&this->salariu), sizeof(this->salariu));
		fout.write(reinterpret_cast<const char*>(&this->bonusConducere), sizeof(this->bonusConducere));

		int lungimeDep = (int)this->departament.getDenumire().size();
		fout.write(reinterpret_cast<const char*>(&lungimeDep), sizeof(lungimeDep));
		fout.write(this->departament.getDenumire().c_str(), sizeof(char) * lungimeDep);

		int lungimeOras = (int)this->departament.getOras().size();
		fout.write(reinterpret_cast<const char*>(&lungimeOras), sizeof(lungimeOras));
		fout.write(this->departament.getOras().c_str(), sizeof(char) * lungimeOras);
	}

	// deserializare binara (citire din fisier .bin)
	void deserializareBinara(ifstream& fin) {
		int marca;
		int lungimeNume;
		string nume;
		float salariu;
		float bonusConducere;
		int lungimeDep;
		string dep;
		int lungimeOras;
		string oras;

		fin.read(reinterpret_cast<char*>(&marca), sizeof(marca));

		fin.read(reinterpret_cast<char*>(&lungimeNume), sizeof(lungimeNume));
		nume.resize(lungimeNume);
		fin.read(reinterpret_cast<char*>(&nume[0]), sizeof(char) * lungimeNume);

		fin.read(reinterpret_cast<char*>(&salariu), sizeof(salariu));
		fin.read(reinterpret_cast<char*>(&bonusConducere), sizeof(bonusConducere));

		fin.read(reinterpret_cast<char*>(&lungimeDep), sizeof(lungimeDep));
		dep.resize(lungimeDep);
		fin.read(reinterpret_cast<char*>(&dep[0]), sizeof(char) * lungimeDep);

		fin.read(reinterpret_cast<char*>(&lungimeOras), sizeof(lungimeOras));
		oras.resize(lungimeOras);
		fin.read(reinterpret_cast<char*>(&oras[0]), sizeof(char) * lungimeOras);

		if (fin) {
			Manager copie(marca, nume, salariu, bonusConducere, dep, oras);
			*this = copie;
		}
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

		// scriere in fisier binar
		ofstream foutBinar("manageri.bin", ios::binary);
		if (!foutBinar.is_open()) {
			throw ExceptieCustom("Nu s-a putut deschide fisierul binar pentru scriere.");
		}
		m1.serializareBinara(foutBinar);
		m2.serializareBinara(foutBinar);
		m3.serializareBinara(foutBinar);
		foutBinar.close();

		// citire din fisier binar
		ifstream finBinar("manageri.bin", ios::binary);
		if (!finBinar.is_open()) {
			throw ExceptieCustom("Nu s-a putut deschide fisierul binar pentru citire.");
		}

		Manager managerCitit;
		cout << "\n--- Manageri cititi din fisier binar ---";
		while (finBinar.peek() != EOF) {
			managerCitit.deserializareBinara(finBinar);
			if (!finBinar) break;
			managerCitit.afisare();
			cout << endl;
		}
		finBinar.close();

		// sortare automata cu STL set (pe baza operatorului <)
		set<Manager> setManageri;
		setManageri.insert(m1);
		setManageri.insert(m2);
		setManageri.insert(m3);

		cout << "\n--- Manageri sortati dupa salariu (std::set) ---";
		for (Manager m : setManageri) {
			m.afisare();
			cout << endl;
		}
	}
	catch (const ExceptieCustom& ex) {
		cout << endl << "Eroare: " << ex.what() << endl;
	}

	return 0;
}