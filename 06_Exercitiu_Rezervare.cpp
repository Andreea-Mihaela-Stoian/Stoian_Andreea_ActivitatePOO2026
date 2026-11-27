#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>

using namespace std;

enum TipCamera {SINGLE=1, DOUBLE=2};

class Rezervare {
private:
	const int codRezervare;
	string numeTurist;
	TipCamera camera;
	int nrNopti;
	float* tarifePeNoapte;
public:
	static int nrRezervari;

	Rezervare() :codRezervare(++nrRezervari){
		this->numeTurist = "Nespecificat";
		this->camera = SINGLE;
		this->nrNopti = 0;
		this->tarifePeNoapte = nullptr;
	}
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
	~Rezervare() {
		cout << endl << "S-a apelat destructorul!";
		if (this->tarifePeNoapte != nullptr) {
			delete[] this->tarifePeNoapte;
		}
	}
	void afisare() {
		cout << endl << "Cod Rezervare: " << this->codRezervare;
		cout << endl << "Nume Turist: " << this->numeTurist;
		cout << endl << "Tip Camera: ";
		if (this->camera == SINGLE) cout << "SINGLE";
		if (this->camera == DOUBLE) cout << "DOUBLE";
		cout << endl << "Nr Nopti: " << this->nrNopti;
		if (this->nrNopti > 0) {
			cout << endl << "Tarif Pe Noapte: ";
			for (int i = 0; i < this->nrNopti - 1; i++) {
				cout << this->tarifePeNoapte[i] << " ,";
			}
			cout << this->tarifePeNoapte[this->nrNopti - 1] << " .";
		}

	}
	friend void operator<<(ostream& out, Rezervare r) {
		out << endl << "Cod Rezervare: " << r.codRezervare;
		out << endl << "Nume Turist: " << r.numeTurist;
		out << endl << "Tip Camera: ";
		if (r.camera == SINGLE) out << "SINGLE";
		if (r.camera == DOUBLE) out << "DOUBLE";
		out << endl << "Nr Nopti: " << r.nrNopti;
		if (r.tarifePeNoapte!= nullptr) {
			out << endl << "Tarif Pe Noapte: ";
			for (int i = 0; i < r.nrNopti - 1; i++) {
				out << r.tarifePeNoapte[i] << " ,";
			}
			out << r.tarifePeNoapte[r.nrNopti - 1] << " .";
		}

	}
	Rezervare(const Rezervare& copie) :codRezervare(++nrRezervari) {
		this->numeTurist = copie.numeTurist;
		this->camera = copie.camera;
		this->nrNopti = copie.nrNopti;

		if (copie.tarifePeNoapte != nullptr) {
			this->tarifePeNoapte = new float[nrNopti];
			for (int i = 0; i < this->nrNopti; i++)
			{
				this->tarifePeNoapte[i] = copie.tarifePeNoapte[i];
			}
		}
		else {
			this->tarifePeNoapte = nullptr;
		}
	}
	void operator=(const Rezervare& copie) {
		this->numeTurist = copie.numeTurist;
		this->camera = copie.camera;
		this->nrNopti = copie.nrNopti;

		if (this->tarifePeNoapte != nullptr) {
			delete[] this->tarifePeNoapte;
			this->tarifePeNoapte = nullptr;
		}

		if (copie.tarifePeNoapte != nullptr) {
			this->tarifePeNoapte = new float[nrNopti];
			for (int i = 0; i < this->nrNopti; i++)
			{
				this->tarifePeNoapte[i] = copie.tarifePeNoapte[i];
			}
		}
		else {
			this->tarifePeNoapte = nullptr;
		}

	}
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
};
int Rezervare :: nrRezervari = 0;

void main() {
	Rezervare rezervare1;
	Rezervare rezervare3;

	Rezervare rezervare2(12, "Andreea", DOUBLE, 2, new float[2] {200, 200});

	Rezervare rezervare4 = rezervare2;

	rezervare3 = rezervare2;


	cout << "\n--- Rezervare 1 ---";
	rezervare1.afisare();
	cout << endl;

	cout << "\n--- Rezervare 2 ---";
	cout<<rezervare2;
	cout << endl;

	cout << "\n--- Rezervare 3 ---";
	cout << rezervare3;
	cout << endl;

	cout << "\n--- Rezervare 4 ---";
	cout << rezervare4;
	cout << endl;

	//rezervare1.setnrNopti(3);
	//cout << endl << "Nr Nopti Nou: " << rezervare1.getnrNopti();

	rezervare1.setNumeTurist("Elena");
	cout << endl << "Nume turist nou pentru rezervarea 1: " << rezervare1.getNumeTurist();
	cout << rezervare1; 

}
