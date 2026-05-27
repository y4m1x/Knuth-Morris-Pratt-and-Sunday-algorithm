#include <string>
#include <sstream>
#include <fstream>
#include <iostream>

using namespace std;

ofstream out;

string inputText(const string &pot) {
	ifstream input(pot);
	stringstream sstream;

	if(!input.is_open()) {
		return string();
	}
	
	sstream << input.rdbuf();
	return sstream.str();
}

void izpis_KMPnext(const int* polje, int len) {
	for(int i = 0; i < len; ++i) {
		out << polje[i] << ' ';
	}

	out << endl;
}

// Algoritem KMP

int* calculateKMPNext(const string& vzorec) {
    int dolzina = vzorec.length();
    int* KMPnext = new int[dolzina];

    KMPnext[0] = -1;
    KMPnext[1] = 0;

    for(int i = 2; i < dolzina; i++) {
        KMPnext[i] = 0;

        for(int del = i - 1; del >= 1; del--) {
            bool enakost = true;

            for(int j = 0; j < del; j++) {
                // Prefix != Sufix
                if(vzorec[j] != vzorec[i - del + j]) {
                    enakost = false;
                    break;
                }
            }

            if(enakost) {
                KMPnext[i] = del;
                break;
            }
        }
    }

    return KMPnext;
}

void KMP(const string& text, const string& vzorec) {
    int dolzinaVzorca = vzorec.length();
    int dolzinaBesedila = text.length();

    if(dolzinaVzorca == 0 || dolzinaBesedila == 0 || dolzinaVzorca > dolzinaBesedila) {
        return;
    }

    int* polje = calculateKMPNext(vzorec);

    izpis_KMPnext(polje, dolzinaVzorca);

    int i = 0, j = 0;

    while(j <= dolzinaBesedila - dolzinaVzorca) {
        while(i < dolzinaVzorca && vzorec[i] == text[j + i]) {
            i++;
        }

        if(i == dolzinaVzorca) {
            out << j << ' ';
            j = j + dolzinaVzorca;
            i = 0;
        }
        else {
            j = j + i - polje[i];
            if(polje[i] > -1) {
                i = polje[i];
            }
            else {
                i = 0;
            }
        }
    }

    delete[] polje;
}

// Algoritem Sunday 

int* generateBCH(const string& iskaniNiz) {
    int dolzinaVzorca = iskaniNiz.length();
    int* BCHpolje = new int[256];

    for(int i = 0; i < 256; i++) {
        BCHpolje[i] = dolzinaVzorca + 1;
    }

    for(int i = 0; i < dolzinaVzorca; i++) {
        BCHpolje[(unsigned char)iskaniNiz[i]] = dolzinaVzorca - i;
    }

    // Vrnemo NASLOV oz. kazalec
    return BCHpolje;
}

void Sunday(const string& besedilo, const string& iskaniNiz) {
    int dolzinaBesedila = besedilo.length();
    int dolzinaVzorca = iskaniNiz.length();

    if(dolzinaVzorca == 0 || dolzinaBesedila == 0 || dolzinaVzorca > dolzinaBesedila) {
        return;
    }

    // Ustvarimo BCH tabelo premikov
    int* BCHpolje = generateBCH(iskaniNiz);

    int zacetek = 0;

    while(zacetek <= dolzinaBesedila - dolzinaVzorca) {
        int i = 0;

        while(i < dolzinaVzorca && iskaniNiz[i] == besedilo[zacetek + i]) {
            i = i + 1;
        }

        if(i == dolzinaVzorca) {
            out << zacetek << ' ';
            zacetek = zacetek + dolzinaVzorca;
        }
        else {
            if(zacetek + dolzinaVzorca >= dolzinaBesedila) {
                break;
            }
            zacetek = zacetek + BCHpolje[(unsigned char)besedilo[zacetek + dolzinaVzorca]];
        }
    }

    // new[] -> delete[]
    delete[] BCHpolje;
}

int main(int argc, const char *const argv[]) {
	if(argc != 4) {
		return -1;
	}

	string text = inputText(argv[3]);
	string vzorec = argv[2];
	out.open("out.txt");

	if(!out) {
		return -2;
	}

	if(argv[1][0] == '0') {
		KMP(text, vzorec);
	}
	else if(argv[1][0] == '1') {
        Sunday(text, vzorec);
    }
    else {
        return -3;
    }
	
	return 0;
}