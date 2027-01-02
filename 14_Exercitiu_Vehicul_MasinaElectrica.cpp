#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <fstream>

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
class ProducatorAuto {
private:
	string nume;
	string tara;

public:
	// constructor implicit si cu parametri
	ProducatorAuto(string nume = "N/A", string tara = "RO") : nume(nume), tara(tara) {}

	// getter nume
	string getNume() const {
		return this->nume;
	}

	// getter tara
	string getTara() const {
		return this->tara;
	}

	// setter nume
	void setNume(string nume) {
		this->nume = nume;
	}

	// setter tara
	void setTara(string tara) {
		this->tara = tara;
	}
};

// clasa de baza abstracta
class Vehicul {
protected:
	int id;
	string model;
	float pret;

public:
	static const float PRET_MINIM;

	// constructor fara parametri
	Vehicul() : id(0), model("Necunoscut"), pret(1000) {}

	// constructor cu parametri
	Vehicul(int idV, string modelV, float pretV) : id(idV), model(modelV), pret(pretV) {
		if (pret < PRET_MINIM) {
			throw ExceptieCustom("Pretul vehiculului este prea mic!");
		}
	}

	// metoda virtuala de afisare
	virtual void afisare() {
		cout << endl << "Id: " << this->id;
		cout << endl << "Model: " << this->model;
		cout << endl << "Pret: " << this->pret << " EUR";
	}

	// destructor virtual
	virtual ~Vehicul() {}

	// metoda virtuala pura (face clasa abstracta)
	virtual float getAutonomie() = 0;
};

const float Vehicul::PRET_MINIM = 500;

// clasa derivata (is-a)
class MasinaElectrica : public Vehicul {
private:
	float autonomieKm;
	ProducatorAuto producator;

public:
	// constructor fara parametri
	MasinaElectrica() : Vehicul(), autonomieKm(100), producator() {}

	// constructor cu parametri
	MasinaElectrica(int id, string model, float pret, float autonomieKm, string numeProd, string taraProd)
		: Vehicul(id, model, pret), autonomieKm(autonomieKm), producator(numeProd, taraProd) {
		if (autonomieKm <= 0) {
			throw ExceptieCustom("Autonomia trebuie sa fie pozitiva!");
		}
	}

	// suprascriere metoda afisare
	void afisare() override {
		this->Vehicul::afisare();
		cout << endl << "Autonomie: " << this->autonomieKm << " km";
		cout << endl << "Producator: " << this->producator.getNume();
		cout << endl << "Tara: " << this->producator.getTara();
	}

	// implementare metoda virtuala pura
	float getAutonomie() override {
		return this->autonomieKm;
	}

	// operator = de atribuire
	MasinaElectrica& operator=(const MasinaElectrica& altul) {
		if (this != &altul) {
			this->id = altul.id;
			this->model = altul.model;
			this->pret = altul.pret;
			this->autonomieKm = altul.autonomieKm;
			this->producator.setNume(altul.producator.getNume());
			this->producator.setTara(altul.producator.getTara());
		}
		return *this;
	}
};

int main() {
	try {
		MasinaElectrica m1(1, "Model3", 38000, 510, "Tesla", "SUA");
		MasinaElectrica m2(2, "Spring", 19000, 230, "Dacia", "Romania");
		MasinaElectrica m3;

		m3 = m1;

		cout << "--- Masina 1 ---";
		m1.afisare();
		cout << endl;

		cout << "\n--- Masina 2 ---";
		m2.afisare();
		cout << endl;

		cout << "\n--- Masina 3 (copie m1) ---";
		m3.afisare();
		cout << endl;
	}
	catch (const ExceptieCustom& ex) {
		cout << endl << "Eroare: " << ex.what() << endl;
	}

	return 0;
}