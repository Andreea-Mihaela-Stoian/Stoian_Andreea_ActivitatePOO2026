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

	// operator << pentru scriere in fisier text
	friend ofstream& operator<<(ofstream& fout, const MasinaElectrica& m) {
		fout << m.id << " " << m.model << " " << m.pret
			<< " " << m.autonomieKm << " " << m.producator.getNume()
			<< " " << m.producator.getTara() << endl;
		return fout;
	}

	// operator >> pentru citire din fisier text
	friend ifstream& operator>>(ifstream& fin, MasinaElectrica& m) {
		int id;
		string model;
		float pret;
		float autonomieKm;
		string numeProd;
		string taraProd;

		if (fin >> id >> model >> pret >> autonomieKm >> numeProd >> taraProd) {
			MasinaElectrica copie(id, model, pret, autonomieKm, numeProd, taraProd);
			m = copie;
		}
		return fin;
	}
};

int main() {
	// bloc try pentru capturarea eventualelor exceptii aruncate in constructori
	try {
		
		MasinaElectrica m1(1, "Model3", 38000, 510, "Tesla", "SUA");
		MasinaElectrica m2(2, "Spring", 19000, 230, "Dacia", "Romania");
		
		MasinaElectrica m3;

		m3 = m1;

		// afisare obiecte folosind metoda virtuala suprascrisa
		cout << "--- Masina 1 ---";
		m1.afisare();
		cout << endl;

		cout << "\n--- Masina 2 ---";
		m2.afisare();
		cout << endl;

		cout << "\n--- Masina 3 (copie m1) ---";
		m3.afisare();
		cout << endl;


		// scriere in fisier text
		ofstream fout("masini.txt");
		if (!fout.is_open()) {
			throw ExceptieCustom("Nu s-a putut deschide fisierul pentru scriere.");
		}
		fout << m1 << m2; //eroare aici 
		fout.close();

		// citire din fisier text
		ifstream fin("masini.txt");
		if (!fin.is_open()) {
			throw ExceptieCustom("Nu s-a putut deschide fisierul pentru citire.");
		}

		MasinaElectrica masinaCitita;
		cout << "\n--- Masini citite din fisier text ---";
		while (fin >> masinaCitita) {
			masinaCitita.afisare();
			cout << endl;
		}
		fin.close();

	}
	// prindere si afisare exceptie custom
	catch (const ExceptieCustom& ex) {
		cout << endl << "Eroare: " << ex.what() << endl;
	}

	return 0;
}