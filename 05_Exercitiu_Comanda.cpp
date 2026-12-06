#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>

using namespace std;

enum StatusComanda {IN_ASTEPTARE=1, LIVRATA=2, ANULATA=3};

class Comanda {
private:
	const int idComanda;
	string numeClient;
	StatusComanda status;
	int nrProduse;
	float* preturiProduse;
public:
	static int nrComenzi;

	Comanda() :idComanda(++nrComenzi){
		this->numeClient = "Nespecificat";
		this->status = IN_ASTEPTARE;
		this->nrProduse = 0;
		this->preturiProduse = nullptr;
	}

	Comanda(int idComanda, string numeClient, StatusComanda status, int nrProduse, float* preturiProduse) :idComanda(idComanda) {
		nrComenzi++;
		this->numeClient = numeClient;
		this->status = status;
		this->nrProduse = nrProduse;
		this->preturiProduse = new float[nrProduse];
		for (int i = 0; i < this->nrProduse; i++) {
			this->preturiProduse[i] = preturiProduse[i];
		}
		delete[] preturiProduse;
	}
	~Comanda() {
		cout << endl << "S-a apelat destructorul!";
		if (this->preturiProduse != nullptr) {
			delete[] this->preturiProduse;
		}
	}
	void afisare() {
		cout << endl << "ID Comanda: " << this->idComanda;
		cout << endl << "Nume Client: " << this->numeClient;
		cout << endl << "Status Comanda ";
		if (this->status == IN_ASTEPTARE) cout << "IN_ASTEPTARE";
		if (this->status == LIVRATA) cout << "LIVRATA";
		if (this->status == ANULATA) cout << "ANULATA";
		cout << endl << "Numar Produse: " << this->nrProduse;
		if (this->nrProduse > 0) {
			cout << "cu urmatoarele preturi: ";
			for (int i = 0; i < this->nrProduse - 1; i++) {
				cout << this->preturiProduse[i] << " lei, ";
			}
			cout << this->preturiProduse[this->nrProduse - 1] << " lei";
		}
	}
	friend void operator<<(ostream& out, Comanda c) {
		out << endl << "ID Comanda: " << c.idComanda;
		out << endl << "Nume Client: " << c.numeClient;
		out << endl << "Status Comanda: ";
		if (c.status == IN_ASTEPTARE) out << "IN_ASTEPTARE";
		if (c.status == LIVRATA) out << "LIVRATA";
		if (c.status == ANULATA) out << "ANULATA";
		out << endl << "Numar Produse: " << c.nrProduse;
		if (c.preturiProduse != nullptr) {
			out << endl << " cu urmatorele preturi: ";
			for (int i = 0; i < c.nrProduse - 1; i++) {
				out << c.preturiProduse[i] << " lei, ";
			}
			out << c.preturiProduse[c.nrProduse - 1] << " lei";
		}
	}
	// operator  copiere
	Comanda(const Comanda& copie) :idComanda(++nrComenzi) {
		this->numeClient = copie.numeClient;
		this->status = copie.status;
		this->nrProduse =copie.nrProduse;

		if (copie.preturiProduse != nullptr) {
			this->preturiProduse = new float[nrProduse];
			for (int i = 0; i < this->nrProduse; i++)
			{
				this->preturiProduse[i] = copie.preturiProduse[i];
			}
		}
		else{ 
			this->preturiProduse = nullptr;
		}
	}
	// operator =
	void operator=(const Comanda& copie) {
		this->numeClient = copie.numeClient;
		this->status = copie.status;
		this->nrProduse = copie.nrProduse;

		if (this->preturiProduse != nullptr) {
			delete[] this->preturiProduse;
			this->preturiProduse = nullptr;
		}

		if (copie.preturiProduse != nullptr) {
			this->preturiProduse = new float[nrProduse];
			for (int i = 0; i < this->nrProduse; i++)
			{
				this->preturiProduse[i] = copie.preturiProduse[i];
			}
		}
		else {
			this->preturiProduse = nullptr;
		}

	}
	// get si set
	int getnrProduse() {
		return this->nrProduse;
	}
	void setnrProduse(int valoareNoua) {
		if (valoareNoua > 0) {
			this->nrProduse = valoareNoua;
		}
		else {
			throw exception();
		}
	}

	// operator cast explicit la float (calculeaza valoarea totala a comenzii)
	explicit operator float() {
		float total = 0;
		for (int i = 0; i < this->nrProduse; i++) {
			total += this->preturiProduse[i];
		}
		return total;
	}

	// operator -= (elimina ultimul produs din comanda - micsoreaza vectorul dinamic)
	void operator-=(int nrProduseDeEliminat) {
		if (nrProduseDeEliminat > 0 && nrProduseDeEliminat <= this->nrProduse) {
			int dimNoua = this->nrProduse - nrProduseDeEliminat;
			if (dimNoua == 0) {
				delete[] this->preturiProduse;
				this->preturiProduse = nullptr;
				this->nrProduse = 0;
			}
			else {
				float* copie = new float[dimNoua];
				for (int i = 0; i < dimNoua; i++) {
					copie[i] = this->preturiProduse[i];
				}
				delete[] this->preturiProduse;
				this->preturiProduse = copie;
				this->nrProduse = dimNoua;
			}
		}
		else {
			throw exception();
		}
	}

	// operator preincrementare ++Comanda (avanseaza statusul comenzii)
	Comanda operator++() {
		if (this->status == IN_ASTEPTARE) {
			this->status = LIVRATA;
		}
		return *this;
	}
};
int Comanda::nrComenzi = 0;

void main() {

	Comanda comanda1;
	comanda1.setnrProduse(3);
	cout << endl << "Nr Produse Comanda 1 modificat: " << comanda1.getnrProduse();

	Comanda comanda2(1, "Bob", LIVRATA, 2, new float[2] {1000, 40});

	cout << "\n--- Comanda 1---";
	cout << comanda1;
	cout << endl;

	cout << "\n--- Comanda 2---";
	comanda2.afisare();
	cout << endl;

	Comanda comanda3 = comanda2;
	cout << "\n--- Comanda 3---";
	cout << comanda3;
	cout << endl; 

	comanda1 = comanda2;
	cout << "\n--- Comanda 1 modificata---";
	cout << comanda1;
	cout << endl;

	cout << endl << "Valoare totala Comanda 2: " << float(comanda2) << " lei";

	comanda2 -= 1; // eliminam ultimul produs din comanda
	cout << "\n--- Comanda 2 dupa eliminarea unui produs (-= 1) ---";
	cout << comanda2;

	++comanda3; // avansam statusul comenzii
	cout << "\n--- Comanda 3 dupa ++ ---";
	cout << comanda3;
}

