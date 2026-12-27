#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>

using namespace std;

class StocDepozit {
private:
	static int nrDepozite;
	const int idDepozit;
	string locatie;
	int nrRafturi;
	int* cantitatiPeRaft; // vector dinamic de int

public:
	// constructor fara parametri
	StocDepozit() : idDepozit(++nrDepozite) {
		this->locatie = "Necunoscuta";
		this->nrRafturi = 0;
		this->cantitatiPeRaft = nullptr;
	}

	// constructor cu parametri
	StocDepozit(string locatie, int nrRafturi, int* cantitatiPeRaft) : idDepozit(++nrDepozite) {
		if (locatie.length() > 0) {
			this->locatie = locatie;
		}
		else {
			throw exception();
		}

		if (nrRafturi > 0 && cantitatiPeRaft != nullptr) {
			this->nrRafturi = nrRafturi;
			this->cantitatiPeRaft = new int[this->nrRafturi];
			for (int i = 0; i < this->nrRafturi; i++) {
				this->cantitatiPeRaft[i] = cantitatiPeRaft[i];
			}
		}
		else {
			this->nrRafturi = 0;
			this->cantitatiPeRaft = nullptr;
		}
	}

	// destructor
	~StocDepozit() {
		if (this->cantitatiPeRaft != nullptr) {
			delete[] this->cantitatiPeRaft;
			this->cantitatiPeRaft = nullptr;
		}
	}

	// constructor de copiere
	StocDepozit(const StocDepozit& copie) : idDepozit(++nrDepozite) {
		this->locatie = copie.locatie;
		this->nrRafturi = copie.nrRafturi;
		if (copie.cantitatiPeRaft != nullptr && copie.nrRafturi > 0) {
			this->cantitatiPeRaft = new int[this->nrRafturi];
			for (int i = 0; i < this->nrRafturi; i++) {
				this->cantitatiPeRaft[i] = copie.cantitatiPeRaft[i];
			}
		}
		else {
			this->cantitatiPeRaft = nullptr;
		}
	}

	// operator = de atribuire
	StocDepozit& operator=(const StocDepozit& copie) {
		if (this != &copie) {
			this->locatie = copie.locatie;
			this->nrRafturi = copie.nrRafturi;
			if (this->cantitatiPeRaft != nullptr) {
				delete[] this->cantitatiPeRaft;
				this->cantitatiPeRaft = nullptr;
			}
			if (copie.cantitatiPeRaft != nullptr && copie.nrRafturi > 0) {
				this->cantitatiPeRaft = new int[this->nrRafturi];
				for (int i = 0; i < this->nrRafturi; i++) {
					this->cantitatiPeRaft[i] = copie.cantitatiPeRaft[i];
				}
			}
		}
		return *this;
	}

	// operator de afisare <<
	friend ostream& operator<<(ostream& out, const StocDepozit& s) {
		out << endl << "ID Depozit: " << s.idDepozit;
		out << endl << "Locatie: " << s.locatie;
		out << endl << "Nr Rafturi: " << s.nrRafturi;
		if (s.cantitatiPeRaft != nullptr && s.nrRafturi > 0) {
			out << endl << "Cantitati pe raft: ";
			for (int i = 0; i < s.nrRafturi - 1; i++) {
				out << s.cantitatiPeRaft[i] << ", ";
			}
			out << s.cantitatiPeRaft[s.nrRafturi - 1];
		}
		out << endl;
		return out;
	}
};

int StocDepozit::nrDepozite = 0;

int main() {
	StocDepozit d1;
	int c1[3] = { 10, 25, 40 };
	StocDepozit d2("Bucuresti", 3, c1);
	StocDepozit d3 = d2;
	d1 = d2;
	d1 = d1;

	cout << "--- Depozit 1 ---" << d1;
	cout << "\n--- Depozit 2 ---" << d2;
	cout << "\n--- Depozit 3 ---" << d3;

	return 0;
}