#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>

using namespace std;

class Contract {
private:
	static int numarContracte;
	const int idContract;
	char* numeClient;
	double valoare;

public:
	// constructor fara parametri
	Contract() : idContract(++numarContracte) {
		this->numeClient = new char[strlen("ANONIM") + 1];
		strcpy(this->numeClient, "ANONIM");
		this->valoare = 0.0;
	}

	// constructor cu parametri
	Contract(const char* numeClient, double valoare) : idContract(++numarContracte) {
		if (numeClient != nullptr && strlen(numeClient) > 0) {
			this->numeClient = new char[strlen(numeClient) + 1];
			strcpy(this->numeClient, numeClient);
		}
		else {
			throw exception();
		}

		if (valoare > 0) {
			this->valoare = valoare;
		}
		else {
			delete[] this->numeClient;
			this->numeClient = nullptr;
			throw exception();
		}
	}

	// destructor
	~Contract() {
		if (this->numeClient != nullptr) {
			delete[] this->numeClient;
			this->numeClient = nullptr;
		}
	}

	// constructor de copiere
	Contract(const Contract& copie) : idContract(++numarContracte) {
		if (copie.numeClient != nullptr) {
			this->numeClient = new char[strlen(copie.numeClient) + 1];
			strcpy(this->numeClient, copie.numeClient);
		}
		else {
			this->numeClient = nullptr;
		}
		this->valoare = copie.valoare;
	}

	// operator = de atribuire
	Contract& operator=(const Contract& copie) {
		if (this != &copie) {
			if (this->numeClient != nullptr) {
				delete[] this->numeClient;
				this->numeClient = nullptr;
			}
			if (copie.numeClient != nullptr) {
				this->numeClient = new char[strlen(copie.numeClient) + 1];
				strcpy(this->numeClient, copie.numeClient);
			}
			else {
				this->numeClient = nullptr;
			}
			this->valoare = copie.valoare;
		}
		return *this;
	}

	// operator de afisare <<
	friend ostream& operator<<(ostream& out, const Contract& c) {
		out << endl << "ID Contract: " << c.idContract;
		out << endl << "Client: " << (c.numeClient != nullptr ? c.numeClient : "N/A");
		out << endl << "Valoare: " << c.valoare << " RON" << endl;
		return out;
	}

	// operator += (majoreaza valoarea contractului cu o suma data)
	Contract& operator+=(double sumaAdaugata) {
		if (sumaAdaugata > 0) {
			this->valoare += sumaAdaugata;
		}
		else {
			throw exception();
		}
		return *this;
	}

	// operator == (verifica daca doua contracte au aceeasi valoare)
	bool operator==(const Contract& c) const {
		return this->valoare == c.valoare;
	}

	// operator cast explicit la double (returneaza valoarea contractului cu TVA 19%)
	explicit operator double() const {
		return this->valoare * 1.19;
	}
};

// initializare atribut static
int Contract::numarContracte = 0;

int main() {
	// 1. Testare constructor fara parametri
	Contract c1;
	cout << "--- Contract 1 (implicit) ---";
	cout << c1;

	// 2. Testare constructor cu parametri
	Contract c2("SC Alpha SRL", 12500.0);
	Contract c3("SC Beta SRL", 8400.5);
	cout << "\n--- Contract 2 ---";
	cout << c2;
	cout << "\n--- Contract 3 ---";
	cout << c3;

	// 3. Testare constructor de copiere
	Contract c4 = c2;
	cout << "\n--- Contract 4 (copie dupa Contract 2) ---";
	cout << c4;

	// 4. Testare operator = (inclusiv auto-atribuire)
	c1 = c3;
	c1 = c1;
	cout << "\n--- Contract 1 dupa atribuire (c1 = c3) ---";
	cout << c1;

	// 5. Testare operator +=
	c2 += 1500.0;
	cout << "\n--- Contract 2 dupa majorare (+= 1500) ---";
	cout << c2;

	// 6. Testare operator cast explicit la double (valoare cu TVA 19%)
	cout << "\nValoare Contract 2 cu TVA: " << double(c2) << " RON" << endl;

	// 7. Testare operator ==
	if (c1 == c3) {
		cout << "\nContractul 1 si Contractul 3 au aceeasi valoare." << endl;
	}
	else {
		cout << "\nContractul 1 si Contractul 3 au valori diferite." << endl;
	}
	return 0;
}