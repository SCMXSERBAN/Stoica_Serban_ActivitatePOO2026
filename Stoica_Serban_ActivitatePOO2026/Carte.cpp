#include <iostream>
using namespace std;

class Carte {
private:
	char* titlu;
	char* autor;
	int nrPagini;
	const int codCarte;
	static int contor;
	int nrNote;
	float* note;
public:
	Carte() : codCarte(contor++) {
		this->titlu = new char[strlen("Otilia Bilionera") + 1];
		strcpy_s(this->titlu, strlen("Otilia Bilionera") + 1, "Otilia Bilionera");
		this->autor = new char[strlen("Gigel Dolofanul") + 1];
		strcpy_s(this->autor, strlen("Gigel Dolofanul") + 1, "Gigel Dolofanul");
		this->nrPagini = 136;
		this->nrNote = 3;
		this->note = new float[this->nrNote];
		this->note[0] = 9;
		this->note[1] = 4.5;
		this->note[2] = 10;
	}

	Carte(const char* titlu, const char* autor, int nrPagini, int nrNote, float* note) : codCarte(contor++) {
		this->titlu = new char[strlen(titlu) + 1];
		strcpy_s(this->titlu, strlen(titlu) + 1, titlu);
		this->autor = new char[strlen(autor) + 1];
		strcpy_s(this->autor, strlen(autor) + 1, autor);
		this->nrPagini = nrPagini;
		this->nrNote = nrNote;
		this->note = new float[this->nrNote];
		for (int i = 0; i < this->nrNote; i++) {
			this->note[i] = note[i];
		}
	}

	Carte(const Carte& c) : codCarte(contor++) {
		this->titlu = new char[strlen(c.titlu) + 1];
		strcpy_s(this->titlu, strlen(c.titlu) + 1, c.titlu);
		this->autor = new char[strlen(c.autor) + 1];
		strcpy_s(this->autor, strlen(c.autor) + 1, c.autor);
		this->nrPagini = c.nrPagini;
		this->nrNote = c.nrNote;
		this->note = new float[c.nrNote];
		for (int i = 0; i < this->nrNote; i++) {
			this->note[i] = c.note[i];
		}
	}

	~Carte() {
		delete[] this->titlu;
		delete[] this->autor;
		delete[] this->note;
	}

	void afisare() {
		cout << "Cod: " << this->codCarte << endl;
		cout << "Titlu: " << this->titlu << endl;
		cout << "Autor: " << this->autor << endl;
		cout << "Numar Pagini: " << this->nrPagini << endl;
		cout << "Note: ";
		for (int i = 0; i < this->nrNote; i++) {
			cout << this->note[i] << "; ";
		}
		cout << endl;
	}

	int getNrPagini() {
		return this->nrPagini;
	}

	char* getTitlu() {
		return this->titlu;
	}

	void setTitlu(const char* titlu) {
		delete[] this->titlu;
		this->titlu = new char[strlen(titlu) + 1];
		strcpy_s(this->titlu, strlen(titlu) + 1, titlu);
	}

	float calculeazaMedia() {
		if (this->nrNote == 0) {
			return 0;
		}
		float suma = 0;
		for (int i = 0; i < this->nrNote; i++) {
			suma += this->note[i];
		}
		return suma / this->nrNote;
	}

	Carte& operator=(const Carte& c) {
		if (this != &c) {
			delete[] this->titlu;
			delete[] this->autor;
			delete[] this->note;

			this->titlu = new char[strlen(c.titlu) + 1];
			strcpy_s(this->titlu, strlen(c.titlu) + 1, c.titlu);
			this->autor = new char[strlen(c.autor) + 1];
			strcpy_s(this->autor, strlen(c.autor) + 1, c.autor);
			this->nrPagini = c.nrPagini;
			this->nrNote = c.nrNote;
			this->note = new float[c.nrNote];
			for (int i = 0; i < this->nrNote; i++) {
				this->note[i] = c.note[i];
			}
		}
		return *this;
	}
	friend ostream& operator<<(ostream& out, const Carte& c) {
		out << "Cod: " << c.codCarte << endl;
		out << "Titlu: " << c.titlu << endl;
		out << "Autor: " << c.autor << endl;
		out << "Numar Pagini: " << c.nrPagini << endl;
		out << "Note: ";
		for (int i = 0; i < c.nrNote; i++) {
			out << c.note[i] << "; ";
		}
		out << endl;
		return out;
	}
	float& operator[](int index) {
		if (index >= 0 && index < this->nrNote) {
			return this->note[index];
		}
		cout << "Index invalid!" << endl;
		return this->note[0];
	}
	bool operator<(const Carte& c) const {
		return this->nrPagini < c.nrPagini;
	}
	friend istream& operator>>(istream& in, Carte& c) {
		char buffer[100];
		cout << "Titlu: ";
		in >> buffer;
		delete[]c.titlu;
		c.titlu = new char[strlen(buffer) + 1];
		strcpy_s(c.titlu, strlen(buffer) + 1, buffer);
		cout << "Autor: ";
		in >> buffer;
		delete[]c.autor;
		c.autor = new char[strlen(buffer) + 1];
		strcpy_s(c.autor, strlen(buffer) + 1, buffer);
		cout << "Numar pagini: ";
		in >> c.nrPagini;
		delete[]c.note;
		cout << "Numar note: ";
		in >> c.nrNote;
		c.note = new float[c.nrNote];
		for (int i = 0; i < c.nrNote; i ++ ) {
			cout << "Note: " << i + 1 << "; ";
			in >> c.note[i];
		}
		return in;

	}
	Carte operator+(float notaNoua)const {
		Carte copie(*this);
		float* aux = new float[copie.nrNote + 1];
		for (int i = 0; i < copie.nrNote; i++) {
			aux[i] = copie.note[i];
		}
		aux[copie.nrNote] = notaNoua;
		delete[]copie.note;
		copie.note = aux;
		copie.nrNote++;
		return copie;
	}
	friend Carte operator+(float notaNoua, const Carte& c) {
		return c + notaNoua;
	}
};

int Carte::contor = 1;

void main() {
	float v[] = { 7, 9.5, 8 };

	Carte c1;
	Carte c2("Ion", "Liviu Rebreanu", 300, 3, v);
	cout << "Media: " << c2.calculeazaMedia() << endl;

	Carte c3 = c2;
	c1 = c2;
	c1.setTitlu("Revolta");
	cout << c2;                
	cout << c2[1] << endl;      
	c2[1] = 10;                 
	cout << c2[1] << endl;      

	if (c1 < c2)
		cout << "c1 are mai putine pagini decat c2" << endl;
	else
		cout << "c1 nu are mai putine pagini decat c2" << endl;

	c1.afisare();
	c2.afisare();
	c3.afisare();

}