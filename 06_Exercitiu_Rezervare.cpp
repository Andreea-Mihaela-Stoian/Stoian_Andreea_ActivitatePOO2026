#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>

using namespace std;

enum TipCamera { SINGLE = 1, DOUBLE = 2 };

class Rezervare {
private:
	const int codRezervare;
	string numeTurist;
	TipCamera camera;
	int nrNopti;
	float* tarifePeNoapte;
public:
	static int nrRezervari;

	// Constructor fara parametri (implicit)
	Rezervare() :codRezervare(++nrRezervari) {
		this->numeTurist = "Nespecificat";
		this->camera = SINGLE;
		this->nrNopti = 0;
		this->tarifePeNoapte = nullptr;
	}

	// Constructor cu parametri
	Rezervare(int codRezervare, string numeTurist, TipCamera camera, int nrNopti, float* tarifePeNoapte) :codRezervare(codRezervare) {
		nrRezervari++;
		this->numeTurist = numeTurist;
		this->camera = camera;
		this->nrNopti = nrNopti;
		this->tarifePeNoapte = new float[nrNopti];
		for (int i = 0; i < this->nrNopti; i++)
		{
			this->tarifePeNoapte[i] = tarifePeNoapte[i];
		}
		delete[] tarifePeNoapte;
	}

	// Constructor de copiere (realizeaza deep copy pentru vectorul dinamic)
	Rezervare(const Rezervare& copie) :codRezervare(++nrRezervari) {
		this->numeTurist = copie.numeTurist;
		this->camera = copie.camera;
		this->nrNopti = copie.nrNopti;

		if (copie.tarifePeNoapte != nullptr) {
			this->tarifePeNoapte = new float[this->nrNopti];
			for (int i = 0; i < this->nrNopti; i++)
			{
				this->tarifePeNoapte[i] = copie.tarifePeNoapte[i];
			}
		}
		else {
			this->tarifePeNoapte = nullptr;
		}
	}

	// Operatorul = de atribuire
	void operator=(const Rezervare& copie) {
		if (this != &copie) {
			this->numeTurist = copie.numeTurist;
			this->camera = copie.camera;
			this->nrNopti = copie.nrNopti;

			if (this->tarifePeNoapte != nullptr) {
				delete[] this->tarifePeNoapte;
				this->tarifePeNoapte = nullptr;
			}

			if (copie.tarifePeNoapte != nullptr) {
				this->tarifePeNoapte = new float[this->nrNopti];
				for (int i = 0; i < this->nrNopti; i++)
				{
					this->tarifePeNoapte[i] = copie.tarifePeNoapte[i];
				}
			}
			else {
				this->tarifePeNoapte = nullptr;
			}
		}
	}

	// Destructor (elibereaza memoria alocata dinamic pe heap)
	~Rezervare() {
		cout << endl << "S-a apelat destructorul!";
		if (this->tarifePeNoapte != nullptr) {
			delete[] this->tarifePeNoapte;
			this->tarifePeNoapte = nullptr;
		}
	}

	// Getteri si setteri pentru atribute
	int getnrNopti() {
		return this->nrNopti;
	}

	void setnrNopti(int nrNoptiNou) {
		if (nrNoptiNou >= 0) {
			this->nrNopti = nrNoptiNou;
		}
		else {
			throw exception();
		}
	}

	string getNumeTurist() {
		return this->numeTurist;
	}

	void setNumeTurist(string numeNou) {
		if (numeNou.length() > 0) {
			this->numeTurist = numeNou;
		}
		else {
			throw exception();
		}
	}

	// Setter sincronizat pentru vectorul dinamic tarifePeNoapte si nrNopti
	void setTarifePeNoapte(float* tarifeNoi, int nrNoptiNou) {
		setnrNopti(nrNoptiNou);
		if (this->tarifePeNoapte != nullptr) {
			delete[] this->tarifePeNoapte;
			this->tarifePeNoapte = nullptr;
		}
		if (tarifeNoi != nullptr && nrNoptiNou > 0) {
			this->tarifePeNoapte = new float[this->nrNopti];
			for (int i = 0; i < this->nrNopti; i++) {
				this->tarifePeNoapte[i] = tarifeNoi[i];
			}
			delete[] tarifeNoi;
		}
		else {
			this->tarifePeNoapte = nullptr;
		}
	}

	// Metoda simpla de afisare
	void afisare() {
		cout << endl << "Cod Rezervare: " << this->codRezervare;
		cout << endl << "Nume Turist: " << this->numeTurist;
		cout << endl << "Tip Camera: ";
		if (this->camera == SINGLE) cout << "SINGLE";
		if (this->camera == DOUBLE) cout << "DOUBLE";
		cout << endl << "Nr Nopti: " << this->nrNopti;
		if (this->nrNopti > 0 && this->tarifePeNoapte != nullptr) {
			cout << endl << "Tarif Pe Noapte: ";
			for (int i = 0; i < this->nrNopti - 1; i++) {
				cout << this->tarifePeNoapte[i] << ", ";
			}
			cout << this->tarifePeNoapte[this->nrNopti - 1] << ".";
		}
	}

	// Operatorul << de afisare la consola
	friend void operator<<(ostream& out, Rezervare r) {
		out << endl << "Cod Rezervare: " << r.codRezervare;
		out << endl << "Nume Turist: " << r.numeTurist;
		out << endl << "Tip Camera: ";
		if (r.camera == SINGLE) out << "SINGLE";
		if (r.camera == DOUBLE) out << "DOUBLE";
		out << endl << "Nr Nopti: " << r.nrNopti;
		if (r.tarifePeNoapte != nullptr && r.nrNopti > 0) {
			out << endl << "Tarif Pe Noapte: ";
			for (int i = 0; i < r.nrNopti - 1; i++) {
				out << r.tarifePeNoapte[i] << ", ";
			}
			out << r.tarifePeNoapte[r.nrNopti - 1] << ".";
		}
	}

	// Operatorul += (prelungeste rezervarea cu inca o noapte la tariful dat)
	void operator+=(float tarifNoapteNoua) {
		if (tarifNoapteNoua > 0) {
			float* copie = new float[this->nrNopti + 1];
			for (int i = 0; i < this->nrNopti; i++) {
				copie[i] = this->tarifePeNoapte[i];
			}
			copie[this->nrNopti] = tarifNoapteNoua;

			if (this->tarifePeNoapte != nullptr) {
				delete[] this->tarifePeNoapte;
			}
			this->tarifePeNoapte = copie;
			this->nrNopti++;
		}
		else {
			throw exception();
		}
	}

	// Operatorul + (combina doua rezervari intr-una singura)
	Rezervare operator+(const Rezervare& r) {
		Rezervare rezultat = *this;
		int totalNopti = this->nrNopti + r.nrNopti;
		float* tarifeCombinate = nullptr;

		if (totalNopti > 0) {
			tarifeCombinate = new float[totalNopti];
			for (int i = 0; i < this->nrNopti; i++) {
				tarifeCombinate[i] = this->tarifePeNoapte[i];
			}
			for (int i = 0; i < r.nrNopti; i++) {
				tarifeCombinate[this->nrNopti + i] = r.tarifePeNoapte[i];
			}
		}

		if (rezultat.tarifePeNoapte != nullptr) {
			delete[] rezultat.tarifePeNoapte;
		}
		rezultat.nrNopti = totalNopti;
		rezultat.tarifePeNoapte = tarifeCombinate;

		return rezultat;
	}

	// Operatorul > (compara doua rezervari dupa costul total al noptilor)
	bool operator>(const Rezervare& r) {
		float total1 = 0, total2 = 0;
		for (int i = 0; i < this->nrNopti; i++) {
			total1 += this->tarifePeNoapte[i];
		}
		for (int i = 0; i < r.nrNopti; i++) {
			total2 += r.tarifePeNoapte[i];
		}
		return total1 > total2;
	}
};

// Initializare atribut static
int Rezervare::nrRezervari = 0;

void main() {
	// 1. Testare constructori (implicit, cu parametri, de copiere) si operator =
	Rezervare rezervare1;
	Rezervare rezervare3;
	Rezervare rezervare2(12, "Andreea", DOUBLE, 2, new float[2] {200, 200});
	Rezervare rezervare4 = rezervare2;
	rezervare3 = rezervare2;

	// 2. Testare metode de afisare (afisare() si operatorul <<)
	cout << "\n--- Rezervare 1 ---";
	rezervare1.afisare();
	cout << endl;

	cout << "\n--- Rezervare 2 ---";
	cout << rezervare2;
	cout << endl;

	cout << "\n--- Rezervare 3 ---";
	cout << rezervare3;
	cout << endl;

	cout << "\n--- Rezervare 4 ---";
	cout << rezervare4;
	cout << endl;

	// 3. Testare setteri si getteri (inclusiv actualizarea sincronizata a vectorului dinamic)
	rezervare1.setNumeTurist("Elena");
	rezervare1.setTarifePeNoapte(new float[3] {150, 150, 180}, 3);
	cout << "\n--- Rezervare 1 dupa modificari (Nume: " << rezervare1.getNumeTurist() << ", Nr nopti: " << rezervare1.getnrNopti() << ") ---";
	cout << rezervare1;
	cout << endl;

	// 4. Testare operatori suplimentari (+=, +, >)
	rezervare2 += 250; // adaugam o noapte suplimentara la rezervarea 2
	cout << "\n--- Rezervare 2 dupa prelungire (+= 250) ---";
	cout << rezervare2;
	cout << endl;

	Rezervare rezervareCombinata = rezervare1 + rezervare2; // combinam cele doua rezervari
	cout << "\n--- Rezervare combinata (rezervare1 + rezervare2) ---";
	cout << rezervareCombinata;
	cout << endl;

	if (rezervare2 > rezervare1) {
		cout << endl << "Rezervarea lui " << rezervare2.getNumeTurist() << " este mai scumpa decat a lui " << rezervare1.getNumeTurist() << "." << endl;
	}
}