#include <iostream>
#include <string>
#include <fstream>
#include <sqlite3.h>

using namespace std;

sqlite3* db = nullptr;

// Legge una riga di testo ed elimina gli spazi iniziali e finali.
string leggi(const string& messaggio) {
    cout << messaggio;
    string testo;
    getline(cin, testo);
    size_t inizio = testo.find_first_not_of(" \t\r");
    if (inizio == string::npos) return "";
    return testo.substr(inizio, testo.find_last_not_of(" \t\r") - inizio + 1);
}

int scelta() {
    string s = leggi("Inserisci la tua scelta: ");
    if (s.size() == 1 && s[0] >= '0' && s[0] <= '9')
        return s[0] - '0';
    return 0;
}

// Trasforma l'importo in centesimi; accetta anche la virgola.
long long leggiImporto(const string& messaggio) {
    string s = leggi(messaggio);
    long long centesimi = 0;
    int interi = 0, decimali = 0;
    bool separatore = false;

    for (char c : s) {
        if ((c == ',' || c == '.') && !separatore && interi > 0) {
            separatore = true;
        } else if (c >= '0' && c <= '9') {
            if (separatore) decimali++;
            else interi++;
            if (interi > 9 || decimali > 2) return 0;
            centesimi = centesimi * 10 + (c - '0');
        } else {
            return 0;
        }
    }

    if (interi == 0 || (separatore && decimali == 0)) return 0;
    if (decimali == 0) centesimi *= 100;
    else if (decimali == 1) centesimi *= 10;
    return centesimi;
}

string euro(long long centesimi) {
    int resto = centesimi % 100;
    return to_string(centesimi / 100) + "." +
           (resto < 10 ? "0" : "") + to_string(resto);
}

bool meseValido(const string& mese) {
    if (mese.size() != 7 || mese[4] != '-') return false;
    for (int i = 0; i < 7; i++) {
        if (i != 4 && (mese[i] < '0' || mese[i] > '9')) return false;
    }
    int anno = stoi(mese.substr(0, 4));
    int numeroMese = stoi(mese.substr(5, 2));
    return anno > 0 && numeroMese >= 1 && numeroMese <= 12;
}

bool dataValida(const string& data) {
    if (data.size() != 10 || data[7] != '-' ||
        !meseValido(data.substr(0, 7))) return false;
    if (data[8] < '0' || data[8] > '9' ||
        data[9] < '0' || data[9] > '9') return false;

    int anno = stoi(data.substr(0, 4));
    int mese = stoi(data.substr(5, 2));
    int giorno = stoi(data.substr(8, 2));
    int giorni[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (anno % 400 == 0 || (anno % 4 == 0 && anno % 100 != 0))
        giorni[1] = 29;
    return giorno >= 1 && giorno <= giorni[mese - 1];
}

// Funzioni di supporto per eseguire le istruzioni SQL.
sqlite3_stmt* prepara(const char* sql) {
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        cerr << "Errore SQL: " << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        return nullptr;
    }
    return stmt;
}

void testo(sqlite3_stmt* stmt, int posizione, const string& valore) {
    sqlite3_bind_text(stmt, posizione, valore.c_str(), -1, SQLITE_TRANSIENT);
}

void salva(sqlite3_stmt* stmt, const string& messaggio) {
    if (sqlite3_step(stmt) == SQLITE_DONE)
        cout << messaggio << endl;
    else
        cerr << "Errore SQL: " << sqlite3_errmsg(db) << endl;
    sqlite3_finalize(stmt);
}

string colonnaTesto(sqlite3_stmt* stmt, int indice) {
    const unsigned char* valore = sqlite3_column_text(stmt, indice);
    return valore ? reinterpret_cast<const char*>(valore) : "";
}

// Restituisce l'identificativo della categoria, oppure 0 se non esiste.
long long cercaCategoria(const string& nome) {
    sqlite3_stmt* stmt = prepara(
        "SELECT id_categoria FROM categorie WHERE nome = ?1;");
    if (!stmt) return -1;
    testo(stmt, 1, nome);
    long long id = 0;
    int risultato = sqlite3_step(stmt);
    if (risultato == SQLITE_ROW)
        id = sqlite3_column_int64(stmt, 0);
    else if (risultato != SQLITE_DONE) {
        cerr << "Errore SQL: " << sqlite3_errmsg(db) << endl;
        id = -1;
    }
    sqlite3_finalize(stmt);
    return id;
}

void gestioneCategorie() {
    string nome = leggi("Nome della categoria: ");
    if (!cin) return;
    if (nome.empty()) {
        cout << "Errore: il nome non puo' essere vuoto.\n";
        return;
    }
    long long id = cercaCategoria(nome);
    if (id < 0) return;
    if (id > 0) {
        cout << "La categoria esiste gia'.\n";
        return;
    }

    sqlite3_stmt* stmt = prepara(
        "INSERT INTO categorie (nome) VALUES (?1);");
    if (!stmt) return;
    testo(stmt, 1, nome);
    salva(stmt, "Categoria inserita correttamente.");
}

void inserisciSpesa() {
    string data = leggi("Data (YYYY-MM-DD): ");
    long long importo = leggiImporto("Importo (EUR): ");
    string nome = leggi("Nome della categoria: ");
    string descrizione = leggi("Descrizione (facoltativa): ");
    if (!cin) return;

    if (!dataValida(data)) {
        cout << "Errore: data non valida.\n";
        return;
    }
    if (importo <= 0) {
        cout << "Errore: l'importo deve essere positivo e avere al massimo due decimali.\n";
        return;
    }
    long long id = cercaCategoria(nome);
    if (id < 0) return;
    if (id == 0) {
        cout << "Errore: la categoria non esiste.\n";
        return;
    }

    sqlite3_stmt* stmt = prepara(
        "INSERT INTO spese (data, importo_centesimi, id_categoria, descrizione) "
        "VALUES (?1, ?2, ?3, ?4);");
    if (!stmt) return;
    testo(stmt, 1, data);
    sqlite3_bind_int64(stmt, 2, importo);
    sqlite3_bind_int64(stmt, 3, id);
    testo(stmt, 4, descrizione);
    salva(stmt, "Spesa inserita correttamente.");
}

void definisciBudget() {
    string mese = leggi("Mese (YYYY-MM): ");
    string nome = leggi("Nome della categoria: ");
    long long limite = leggiImporto("Importo del budget (EUR): ");
    if (!cin) return;

    if (!meseValido(mese)) {
        cout << "Errore: mese non valido.\n";
        return;
    }
    if (limite <= 0) {
        cout << "Errore: il budget deve essere positivo e avere al massimo due decimali.\n";
        return;
    }
    long long id = cercaCategoria(nome);
    if (id < 0) return;
    if (id == 0) {
        cout << "Errore: la categoria non esiste.\n";
        return;
    }

    sqlite3_stmt* stmt = prepara(
        "INSERT INTO budget (mese, id_categoria, limite_centesimi) "
        "VALUES (?1, ?2, ?3) "
        "ON CONFLICT(mese, id_categoria) DO UPDATE SET "
        "limite_centesimi = excluded.limite_centesimi;");
    if (!stmt) return;
    testo(stmt, 1, mese);
    sqlite3_bind_int64(stmt, 2, id);
    sqlite3_bind_int64(stmt, 3, limite);
    salva(stmt, "Budget mensile salvato correttamente.");
}

// Stampa le righe dei report 1 e 3; la colonna dell'importo e' in centesimi.
void stampaReport(sqlite3_stmt* stmt, int colonne, int colonnaImporto) {
    if (!stmt) return;
    int risultato;
    bool trovato = false;
    while ((risultato = sqlite3_step(stmt)) == SQLITE_ROW) {
        trovato = true;
        for (int i = 0; i < colonne; i++) {
            if (i > 0) cout << " | ";
            if (i == colonnaImporto)
                cout << euro(sqlite3_column_int64(stmt, i));
            else
                cout << colonnaTesto(stmt, i);
        }
        cout << endl;
    }
    if (risultato != SQLITE_DONE)
        cerr << "Errore SQL: " << sqlite3_errmsg(db) << endl;
    else if (!trovato) cout << "Nessun dato da visualizzare.\n";
    sqlite3_finalize(stmt);
}

void reportCategorie() {
    cout << "\nCategoria | Totale speso (EUR)\n";
    sqlite3_stmt* stmt = prepara(R"SQL(
SELECT c.nome, COALESCE(SUM(s.importo_centesimi), 0)
FROM categorie AS c
LEFT JOIN spese AS s ON s.id_categoria = c.id_categoria
GROUP BY c.id_categoria, c.nome
ORDER BY c.nome;
)SQL");
    stampaReport(stmt, 2, 1);
}

void reportBudget() {
    string mese = leggi("Mese (YYYY-MM): ");
    if (!cin) return;
    if (!meseValido(mese)) {
        cout << "Errore: mese non valido.\n";
        return;
    }
    sqlite3_stmt* stmt = prepara(R"SQL(
SELECT c.nome, b.limite_centesimi,
       COALESCE(SUM(s.importo_centesimi), 0)
FROM budget AS b
JOIN categorie AS c ON c.id_categoria = b.id_categoria
LEFT JOIN spese AS s
    ON s.id_categoria = b.id_categoria
    AND substr(s.data, 1, 7) = b.mese
WHERE b.mese = ?1
GROUP BY b.id_budget, c.nome, b.limite_centesimi
ORDER BY c.nome;
)SQL");
    if (!stmt) return;
    testo(stmt, 1, mese);

    cout << "\nMese: " << mese << endl;
    int risultato;
    bool trovato = false;
    while ((risultato = sqlite3_step(stmt)) == SQLITE_ROW) {
        trovato = true;
        long long limite = sqlite3_column_int64(stmt, 1);
        long long speso = sqlite3_column_int64(stmt, 2);
        cout << "Categoria: " << colonnaTesto(stmt, 0) << endl;
        cout << "Budget: " << euro(limite) << " EUR\n";
        cout << "Speso: " << euro(speso) << " EUR\n";
        if (speso > limite) cout << "Stato: SUPERAMENTO BUDGET\n";
        else if (speso == limite) cout << "Stato: BUDGET RAGGIUNTO\n";
        else cout << "Stato: ENTRO IL BUDGET\n";
        cout << endl;
    }
    if (risultato != SQLITE_DONE)
        cerr << "Errore SQL: " << sqlite3_errmsg(db) << endl;
    else if (!trovato) cout << "Nessun budget definito per il mese.\n";
    sqlite3_finalize(stmt);
}

void reportSpese() {
    cout << "\nData | Categoria | Importo (EUR) | Descrizione\n";
    sqlite3_stmt* stmt = prepara(R"SQL(
SELECT s.data, c.nome, s.importo_centesimi,
       COALESCE(s.descrizione, '')
FROM spese AS s
JOIN categorie AS c ON c.id_categoria = s.id_categoria
ORDER BY s.data, s.id_spesa;
)SQL");
    stampaReport(stmt, 4, 2);
}

void menuReport() {
    int opzione;
    do {
        cout << "\n--- MENU REPORT ---\n";
        cout << "1. Totale spese per categoria\n";
        cout << "2. Spese mensili vs budget\n";
        cout << "3. Elenco completo delle spese ordinate per data\n";
        cout << "4. Ritorna al menu principale\n";
        opzione = scelta();
        if (!cin) return;

        switch (opzione) {
            case 1: reportCategorie(); break;
            case 2: reportBudget(); break;
            case 3: reportSpese(); break;
            case 4: break;
            default: cout << "Scelta non valida. Riprovare.\n";
        }
    } while (cin && opzione != 4);
}

int main() {
    // Apre il database o lo crea se non esiste.
    if (sqlite3_open("spese.db", &db) != SQLITE_OK) {
        cerr << "Impossibile aprire il database.\n";
        sqlite3_close(db);
        return 1;
    }

    // Legge ed esegue il file SQL di creazione delle tabelle.
    ifstream file("sql/database.sql");
    if (!file) {
        cerr << "File sql/database.sql non trovato.\n";
        sqlite3_close(db);
        return 1;
    }
    string sql, riga;
    while (getline(file, riga)) sql += riga + "\n";
    if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr) != SQLITE_OK) {
        cerr << "Errore SQL: " << sqlite3_errmsg(db) << endl;
        sqlite3_close(db);
        return 1;
    }

    cout << "Benvenuto nel sistema di gestione delle spese personali!\n";
    int opzione;
    do {
        cout << "\n-------------------------\n";
        cout << " SISTEMA SPESE PERSONALI\n";
        cout << "-------------------------\n";
        cout << "1. Gestione Categorie\n";
        cout << "2. Inserisci Spesa\n";
        cout << "3. Definisci Budget Mensile\n";
        cout << "4. Visualizza Report\n";
        cout << "5. Esci\n";
        cout << "-------------------------\n";
        opzione = scelta();
        if (!cin) break;

        switch (opzione) {
            case 1: gestioneCategorie(); break;
            case 2: inserisciSpesa(); break;
            case 3: definisciBudget(); break;
            case 4: menuReport(); break;
            case 5: break;
            default: cout << "Scelta non valida. Riprovare.\n";
        }
    } while (cin && opzione != 5);

    sqlite3_close(db);
    cout << "Arrivederci!\n";
    return 0;
}
