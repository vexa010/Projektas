#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm> // Reikalinga rikiavimo ir paieðkos funkcijoms

using namespace std;

// Struktûra, apibrëþianti vienà knygà
struct Knyga {
    int id;
    string pavadinimas;
    string autorius;
    int metai;
};

// Funkcija, nuskaitanti duomenis ið tekstinio failo
void nuskaitytiIsFailo(vector<Knyga>& biblioteka) {
    ifstream failas("duomenys.txt");
    if (!failas.is_open()) {
        cout << "Klaida: Nepavyko atidaryti failo." << endl;
        return;
    }

    Knyga temp;
    // Skaitome duomenis ciklu, kol failas turi áraðø
    while (failas >> temp.id >> ws && getline(failas, temp.pavadinimas, ';') && getline(failas, temp.autorius, ';') && failas >> temp.metai) {
        biblioteka.push_back(temp);
    }
    failas.close();
}

// Funkcija, áraðanti visà vektoriø á tekstiná failà
void issaugotiIFaila(const vector<Knyga>& biblioteka) {
    ofstream failas("duomenys.txt");
    for (const auto& k : biblioteka) {
        failas << k.id << " " << k.pavadinimas << ";" << k.autorius << ";" << k.metai << endl;
    }
    failas.close();
}

// Read: Iðvedame visas knygas á ekranà
void rodytiVisas(const vector<Knyga>& biblioteka) {
    cout << "\n--- Bibliotekos katalogas ---\n";
    for (const auto& k : biblioteka) {
        cout << "[" << k.id << "] " << k.pavadinimas << " | Autorius: " << k.autorius << " | Metai: " << k.metai << endl;
    }
}

// Create: Pridedame naujà áraðà
void sukurtiKnyga(vector<Knyga>& biblioteka) {
    Knyga k;
    // Automatiðkai priskiriame ID pagal paskutiná áraðà
    k.id = biblioteka.empty() ? 1 : biblioteka.back().id + 1;
    cout << "Iveskite pavadinima: "; cin.ignore(); getline(cin, k.pavadinimas);
    cout << "Iveskite autoriu: "; getline(cin, k.autorius);
    cout << "Iveskite metus: "; cin >> k.metai;
    biblioteka.push_back(k);
    issaugotiIFaila(biblioteka); // Iðkart iðsaugome á failà
    cout << "Knyga sekmingai prideta!\n";
}

// Delete: Paðaliname áraðà pagal ID
void pasalintiKnyga(vector<Knyga>& biblioteka) {
    int id;
    cout << "Iveskite ID knygos, kuria norite pasalinti: ";
    cin >> id;
    // remove_if su lambda funkcija randa áraðà ir já paðalina
    auto pradineBusena = biblioteka.size();
    biblioteka.erase(remove_if(biblioteka.begin(), biblioteka.end(), [id](const Knyga& k) { return k.id == id; }), biblioteka.end());

    if (biblioteka.size() < pradineBusena) {
        issaugotiIFaila(biblioteka);
        cout << "Knyga pasalinta.\n";
    } else {
        cout << "Knyga su tokiu ID nerasta.\n";
    }
}

// Papildoma funkcija: Rikiavimas pagal metus (nuo seniausios)
void rikiuotiPagalMetus(vector<Knyga>& biblioteka) {
    sort(biblioteka.begin(), biblioteka.end(), [](const Knyga& a, const Knyga& b) {
        return a.metai < b.metai;
    });
    cout << "Sarasas surikiuotas pagal metus.\n";
}

int main() {
    vector<Knyga> biblioteka;
    nuskaitytiIsFailo(biblioteka);
    int pasirinkimas;

    // Pagrindinis meniu ciklas
    do {
        cout << "\n--- Bibliotekos Valdymo Sistema ---\n";
        cout << "1. Perziureti visas knygas\n2. Prideti knyga\n3. Pasalinti knyga\n4. Rikiuoti pagal metus\n5. Iseiti\nPasirinkimas: ";
        cin >> pasirinkimas;

        switch(pasirinkimas) {
            case 1: rodytiVisas(biblioteka); break;
            case 2: sukurtiKnyga(biblioteka); break;
            case 3: pasalintiKnyga(biblioteka); break;
            case 4: rikiuotiPagalMetus(biblioteka); break;
            case 5: cout << "Iseinama...\n"; break;
            default: cout << "Neteisingas pasirinkimas.\n";
        }
    } while (pasirinkimas != 5);

    return 0;
}
