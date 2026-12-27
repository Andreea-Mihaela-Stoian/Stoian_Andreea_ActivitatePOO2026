#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>

using namespace std;

class Portofoliu {
private:
	static int nrPortofolii;
	const int idPortofoliu;
	string titular;
	int nrTranzactii;
	double* valoriTranzactii; // vector dinamic de double

public:
	// constructor fara parametri
	Portofoliu() : idPortofoliu(++nrPortofolii) {
		this->titular = "Anonim";
		this->nrTranzactii = 0;
		this->valoriTranzactii = nullptr;
	}

	// constructor cu parametri
	Portofoliu(string titular, int nrTranzactii, double* valoriTranzactii) : idPortofoliu(++nrPortofolii) {
		if (titular.length() > 0) {
			this->titular = titular;
		}
		else {
			throw exception();
		}

		if (nrTranzactii > 0 && valoriTranzactii != nullptr) {
			this->nrTranzactii = nrTranzactii;
			this->valoriTranzactii = new double[this->nrTranzactii];
			for (int i = 0; i < this->nrTranzactii; i++) {
				this->valoriTranzactii[i] = valoriTranzactii[i];
			}
		}
		else {
			this->nrTranzactii = 0;
			this->valoriTranzactii = nullptr;
		}
	}

	// destructor
	~Portofoliu() {
		if (this->valoriTranzactii != nullptr) {
			delete[] this->valoriTranzactii;
			this->valoriTranzactii = nullptr;
		}
	}

	// constructor de copiere
	Portofoliu(const Portofoliu& copie) : idPortofoliu(++nrPortofolii) {
		this->titular = copie.titular;
		this->nrTranzactii = copie.nrTranzactii;
		if (copie.valoriTranzactii != nullptr && copie.nrTranzactii > 0) {
			this->valoriTranzactii = new double[this->nrTranzactii];
			for (int i = 0; i < this->nrTranzactii; i++) {
				this->valoriTranzactii[i] = copie.valoriTranzactii[i];
			}
		}
		else {
			this->valoriTranzactii = nullptr;
		}
	}

	// operator = de atribuire
	Portofoliu& operator=(const Portofoliu& copie) {
		if (this != &copie) {
			this->titular = copie.titular;
			this->nrTranzactii = copie.nrTranzactii;
			if (this->valoriTranzactii != nullptr) {
				delete[] this->valoriTranzactii;
				this->valoriTranzactii = nullptr;
			}
			if (copie.valoriTranzactii != nullptr && copie.nrTranzactii > 0) {
				this->valoriTranzactii = new double[this->nrTranzactii];
				for (int i = 0; i < this->nrTranzactii; i++) {
					this->valoriTranzactii[i] = copie.valoriTranzactii[i];
				}
			}
		}
		return *this;
	}

	// operator de afisare <<
	friend ostream& operator<<(ostream& out, const Portofoliu& p) {
		out << endl << "ID Portofoliu: " << p.idPortofoliu;
		out << endl << "Titular: " << p.titular;
		out << endl << "Nr Tranzactii: " << p.nrTranzactii;
		if (p.valoriTranzactii != nullptr && p.nrTranzactii > 0) {
			out << endl << "Valori: ";
			for (int i = 0; i < p.nrTranzactii - 1; i++) {
				out << p.valoriTranzactii[i] << " EUR, ";
			}
			out << p.valoriTranzactii[p.nrTranzactii - 1] << " EUR";
		}
		out << endl;
		return out;
	}

	// operator functie () (calculeaza media tranzactiilor daca se adauga o noua tranzactie)
	double operator()(double tranzactieNoua) const {
		double suma = tranzactieNoua;
		for (int i = 0; i < this->nrTranzactii; i++) {
			suma += this->valoriTranzactii[i];
		}
		return suma / (this->nrTranzactii + 1);
	}

	// operator cast explicit la double (valoarea totala a portofoliului)
	explicit operator double() const {
		double total = 0.0;
		for (int i = 0; i < this->nrTranzactii; i++) {
			total += this->valoriTranzactii[i];
		}
		return total;
	}

	// operator > (compara doua portofolii dupa valoarea totala)
	bool operator>(const Portofoliu& p) const {
		return double(*this) > double(p);
	}
};

int Portofoliu::nrPortofolii = 0;

int main() {
	Portofoliu p1;
	double t1[3] = { 1200.50, 450.25, 3000.00 };
	Portofoliu p2("Andreea Pop", 3, t1);
	Portofoliu p3 = p2;
	p1 = p2;

	cout << "--- Portofoliu 1 ---" << p1;
	cout << "\n--- Portofoliu 2 ---" << p2;
	cout << "\n--- Portofoliu 3 ---" << p3;

	cout << "\nValoare totala Portofoliu 2: " << double(p2) << " EUR" << endl;
	cout << "Media estimata daca mai adaugam 1000 EUR: " << p2(1000.0) << " EUR" << endl;

	double t2[2] = { 500.0, 600.0 };
	Portofoliu p4("Mihai Ion", 2, t2);
	cout << "\n--- Portofoliu 4 ---" << p4;
	if (p2 > p4) {
		cout << "\nPortofoliul 2 are o valoare totala mai mare decat Portofoliul 4." << endl;
	}

	return 0;
}