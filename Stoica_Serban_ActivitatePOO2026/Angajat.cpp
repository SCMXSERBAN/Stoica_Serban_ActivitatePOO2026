#include<iostream>
#include<fstream>
using namespace std;

class Angajat {
private:
	char* nume;
	float salariu;
	int nrBonusuri;
	float* bonusuri;
	const int id;
	static int contor;

public:
	Angajat() : id(contor++) {
		this->nume = new char[strlen("Anonim") + 1];
		strcpy_s(this->nume, strlen("Anonim") + 1, "Anonim");
		this->salariu = 3000;
		this->nrBonusuri = 2;
		this->bonusuri = new float[this->nrBonusuri];
		this->bonusuri[0] = 100;
		this->bonusuri[1] = 250;
	}

	Angajat(const char* nume, float salariu, int nrBonusuri, const float* bonusuri) : id(contor++) {
		this->nume = new char[strlen(nume) + 1];
		strcpy_s(this->nume, strlen(nume) + 1, nume);
		this->salariu = salariu;
		this->nrBonusuri = nrBonusuri;
		this->bonusuri = new float[this->nrBonusuri];
		for (int i = 0; i < this->nrBonusuri; i++) {
			this->bonusuri[i] = bonusuri[i];
		}
	}

	Angajat(const Angajat& a) : id(contor++) {
		this->nume = new char[strlen(a.nume) + 1];
		strcpy_s(this->nume, strlen(a.nume) + 1, a.nume);
		this->salariu = a.salariu;
		this->nrBonusuri = a.nrBonusuri;
		this->bonusuri = new float[a.nrBonusuri];
		for (int i = 0; i < a.nrBonusuri; i++) {
			this->bonusuri[i] = a.bonusuri[i];
		}
	}
	~Angajat() {
		delete[] this->nume;
		delete[] this->bonusuri;
	}

	Angajat& operator=(const Angajat& a) {
		if (this != &a) {
			delete[] this->nume;
			delete[] this->bonusuri;

			this->nume = new char[strlen(a.nume) + 1];
			strcpy_s(this->nume, strlen(a.nume) + 1, a.nume);
			this->salariu = a.salariu;
			this->nrBonusuri = a.nrBonusuri;
			this->bonusuri = new float[a.nrBonusuri];
			for (int i = 0; i < a.nrBonusuri; i++) {
				this->bonusuri[i] = a.bonusuri[i];
			}
		}
		return *this;
	}
	int getId() const {
		return this->id; 
	}
	float getSalariu() const { 
		return this->salariu; 
	}
	int getNrBonusuri() const { 
		return this->nrBonusuri; 
	}
	char* getNume() const { 
		return this->nume; 
	}

	void setSalariu(float salariu) {
		if (salariu >= 0) {
			this->salariu = salariu;
		}
	}

	void setNume(const char* nume) {
		delete[] this->nume;                                         
		this->nume = new char[strlen(nume) + 1];                    
		strcpy_s(this->nume, strlen(nume) + 1, nume);               
	}

	void setBonusuri(int nrBonusuri, const float* bonusuri) {
		delete[] this->bonusuri;
		this->nrBonusuri = nrBonusuri;
		this->bonusuri = new float[this->nrBonusuri];
		for (int i = 0; i < this->nrBonusuri; i++) {
			this->bonusuri[i] = bonusuri[i];
		}
	}

	static int getContor() {                                        
		return contor;
	}
	float calculeazaTotalBonusuri() const {
		float suma = 0;
		for (int i = 0; i < this->nrBonusuri; i++) {
			suma += this->bonusuri[i];
		}
		return suma;                                                
	}
	float calculeazaVenitTotal() const {
		return this->salariu + this->calculeazaTotalBonusuri();
	}
	void adaugaBonus(float bonus) {
		float* aux = new float[this->nrBonusuri + 1];
		for (int i = 0; i < nrBonusuri; i++) {
			aux[i] = this->bonusuri[i];
		}
		aux[this->nrBonusuri] = bonus;
		delete[] this->bonusuri;
		this->bonusuri = aux;
		this->nrBonusuri++;
	}
	void afisare() const {
		cout << "Id: " << this->id << endl;
		cout << "Nume: " << this->nume << endl;
		cout << "Salariu: " << this->salariu << endl;
		cout << "Bonusuri: ";
		for (int i = 0; i < this->nrBonusuri; i++) {
			cout << this->bonusuri[i] << "; ";
		}
		cout << endl;
	}
	friend ostream& operator<<(ostream& out, const Angajat& a) {
		out << "Id: " << a.id << endl;
		out << "Nume: " << a.nume << endl;
		out << "Salariu: " << a.salariu << endl;
		out << "Bonusuri: ";
		for (int i = 0; i < a.nrBonusuri; i++) {
			out << a.bonusuri[i] << "; ";
		}
		out << endl;
		return out;
	}
	friend istream& operator>>(istream& in, Angajat& a) {
		char buffer[100];
		cout << "Nume: ";
		in >> buffer;
		delete[] a.nume;
		a.nume = new char[strlen(buffer) + 1];
		strcpy_s(a.nume, strlen(buffer) + 1, buffer);

		cout << "Salariu: ";
		in >> a.salariu;

		delete[] a.bonusuri;
		cout << "Nr bonusuri: ";
		in >> a.nrBonusuri;
		a.bonusuri = new float[a.nrBonusuri];
		for (int i = 0; i < a.nrBonusuri; i++) {
			cout << "Bonus " << i + 1 << ": ";
			in >> a.bonusuri[i];
		}
		return in;
	}
	Angajat operator+(float marire) const {
		Angajat rezultat(*this);
		rezultat.salariu += marire;
		return rezultat;
	}
	friend Angajat operator+(float marire, const Angajat& a) {
		return a + marire;
	}
	Angajat& operator++() {
		this->salariu++;
		return *this;
	}
	Angajat operator++(int) {
		Angajat copie(*this);
		this->salariu++;
		return copie;
	}
	bool operator==(const Angajat& a) const {
		return strcmp(this->nume, a.nume) == 0 && this->salariu == a.salariu;
	}
	bool operator<(const Angajat& a) const {
		return this->salariu < a.salariu;
	}
	explicit operator float() const {
		return this->calculeazaVenitTotal();
	}
	float& operator[](int index) {
		if (index >= 0 && index < this->nrBonusuri) {
			return this->bonusuri[index];
		}
		throw runtime_error("Index invalid");
	}
	float operator()() const {
		if (this->nrBonusuri == 0) {
			return 0;
		}
		return this->calculeazaTotalBonusuri() / this->nrBonusuri;
	}
	friend class Departament;
	friend ofstream& operator<<(ofstream& out, const Angajat& a) {
		out << a.nume << endl;
		out << a.salariu << endl;
		out << a.nrBonusuri << endl;
		for (int i = 0; i < a.nrBonusuri; i++) {
			out << a.bonusuri[i] << " ";
		}
		out << endl;
		return out;
	}
	friend ifstream& operator>>(ifstream& in, Angajat& a) {
		char buffer[100];
		in >> ws;
		in.getline(buffer, 100);
		delete[] a.nume;
		a.nume = new char[strlen(buffer) + 1];
		strcpy_s(a.nume, strlen(buffer) + 1, buffer);
		in >> a.salariu;
		in >> a.nrBonusuri;
		delete[] a.bonusuri;
		a.bonusuri = new float[a.nrBonusuri];
		for (int i = 0; i < a.nrBonusuri; i++) {
			in >> a.bonusuri[i];
		}
		in.ignore();
		return in;
	}
	void scriereFisierBinar(fstream& fis) const {
		int n = strlen(this->nume);
		fis.write((char*)&n, sizeof(n));
		fis.write(this->nume, n);
		fis.write((char*)&this->salariu, sizeof(this->salariu));
		fis.write((char*)&this->nrBonusuri, sizeof(nrBonusuri));
		fis.write((char*)this->bonusuri, this->nrBonusuri * sizeof(float));
	}
	void citireDinFisierBinar(fstream& fis) {
		int n = 0;
		fis.read((char*)&n, sizeof(n));
		delete[] this->nume;
		this->nume = new char[n + 1];
		fis.read(this->nume, n);
		this->nume[n] = '\0';
		fis.read((char*)&this->salariu, sizeof(this->salariu));
		fis.read((char*)&this->nrBonusuri, sizeof(this->nrBonusuri));
		delete[] this->bonusuri;
		this->bonusuri = new float[this->nrBonusuri];
		fis.read((char*)this->bonusuri, this->nrBonusuri * sizeof(float));
	}
};

int Angajat::contor = 1;    

class Departament {
private:
	string denumire;
	Angajat sef;
public:
	Departament() {
		this->denumire = "IT";
	}
	Departament(string denumire, const  Angajat& sef) : sef(sef) {
		this->denumire = denumire;
	}
	bool sefBinePlatit() const {
		return this->sef.salariu > 5000;
	}
	friend ostream& operator<<(ostream& out, const Departament& d) {
		out << "Departament: " << d.denumire << endl;
		out << d.sef;
		return out;
	}

};
class Manager : public Angajat {
private:
	int nrSubordonati;
public:
	Manager() : Angajat() {
		this->nrSubordonati = 0;
	}
	Manager(const char* nume, float salariu, int nrBonusuri, const float* bonusuri, int nrSubordonati) : Angajat(nume, salariu, nrBonusuri, bonusuri) {
		this->nrSubordonati = nrSubordonati;
	}
	Manager(const Manager& m) : Angajat(m) {
		this->nrSubordonati = m.nrSubordonati;
	}
	Manager& operator=(const Manager& m) {
		if (this != &m) {
			Angajat::operator=(m);
			this->nrSubordonati = m.nrSubordonati;
		}
		return *this;
	}
	friend ostream& operator<<(ostream& out, const Manager& m) {
		out << (const Angajat&)m;
		out << "Nr subordonati: " << m.nrSubordonati << endl;
		return out;
	}
	float calculeazaPrimaManager() const {
		return this->nrSubordonati * 50;
	}

};

int main() {
	float v[] = { 500 };
	Angajat a1;
	Angajat a2("Marius", 1500, 1, v);
	Angajat a3 = a2;
	fstream fb("angajat.bin", ios::out | ios::binary);
	a2.scriereFisierBinar(fb);
	fb.close();
	fstream fc("angajat.bin", ios::in| ios::binary);
	Angajat a8;
	a8.citireDinFisierBinar(fc);
	fc.close();
	cout << a8;
	a3.setNume("Maria");
	a2.adaugaBonus(500);
	a1.setNume("Joaca-Bine");
	ofstream fout("angajat.txt");
	fout << a2;
	fout.close();
	ifstream fin("angajat.txt");
	Angajat a7;
	fin >> a7;
	fin.close();
	cout << a7;
	a1.afisare();
	a2.afisare();
	a3.afisare();
	return 0;
}