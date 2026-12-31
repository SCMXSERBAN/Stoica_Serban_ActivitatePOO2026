#include<iostream>
#include<fstream>
using namespace std;

class Laptop {
private:
	int ramGB;
	float pret;
	string producator;

public:
	Laptop() {
		this->ramGB = 8;
		this->pret = 3000;
		this->producator = "Necunoscut";
	}
	Laptop(int ramGB, float pret, string producator) {
		if (ramGB > 0) {
			this->ramGB = ramGB;
		}
		else {
			this->ramGB = 8;
		}
		if (pret > 0) {
			this->pret = pret;
		}
		else {
			this->pret = 3000;
		}
		if (producator.length() > 0) {
			this->producator = producator;
		}
		else {
			this->producator = "Necunoscut";
		}
	}
	int getRamGB() const {
		return this->ramGB;
	}

	void setRamGB(int ramGB) {
		if (ramGB > 0) {
			this->ramGB = ramGB;
		}
	}
	friend ostream& operator<<(ostream& out, const Laptop& l) {
		out << l.ramGB << "," << l.pret << "," << l.producator << endl;
		return out;
	}
	friend ofstream& operator<<(ofstream& out, const Laptop& l) {
		out << l.ramGB << "-" << l.pret << "-" << l.producator;
		return out;
	}
};
class LaptopGaming : public Laptop {
private:
	int vramGB;

public:
	LaptopGaming() : Laptop() {
		this->vramGB = 4;
	}
	LaptopGaming(int ramGB, float pret, string producator, int vramGB)
		: Laptop(ramGB, pret, producator) {
		if (vramGB > 0) {
			this->vramGB = vramGB;
		}
		else {
			this->vramGB = 4;
		}
	}
	friend ofstream& operator<<(ofstream& out, const LaptopGaming& l) {
		out << (const Laptop&)l;
		out << "-" << l.vramGB << endl;
		return out;
	}
	int calculPerformanta() const {
		return this->getRamGB() * this->vramGB;
	}
	operator int() const {
		return this->vramGB;
	}
};
int main() {
	Laptop l1;
	Laptop l2(16, 4500.5f, "Lenovo");
	Laptop l3(-1, -5, "");                   
	cout << "RAM l2: " << l2.getRamGB() << endl;
	l2.setRamGB(32);
	cout << "RAM l2 dupa setter: " << l2.getRamGB() << endl;
	cout << l1 << l2 << l3;
	ofstream fout("laptopuri.txt");
	fout << l1 << endl;
	fout << l2 << endl;
	LaptopGaming g1;
	LaptopGaming g2(32, 8000, "Asus", 12);
	fout << g1;
	fout << g2;
	fout.close();
	cout << "Performanta g2: " << g2.calculPerformanta() << endl;
	int vram = g2;
	cout << "VRAM g2: " << vram << endl;

	return 0;
}