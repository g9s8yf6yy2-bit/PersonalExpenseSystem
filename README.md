# Sistema di gestione delle spese personali e del budget

Il programma permette di organizzare le spese per categoria, impostare un budget mensile e consultare tre report. È scritto in C++17 e utilizza il database SQLite. Tutte le operazioni avvengono tramite un menu testuale.

## Requisiti

- Compilatore C++17 (Clang o GCC).
- Libreria SQLite 3.24 o successiva, con il file di intestazione `sqlite3.h`.
- Libreria standard C++: `iostream`, `string`, `fstream`.

## Compilazione e avvio su macOS

Aprire il Terminale. Se il compilatore non è installato, eseguire:

```sh
xcode-select --install
```

Entrare nella cartella del progetto (quella che contiene `src` e `sql`). Per farlo, scrivere `cd ` nel Terminale, trascinare la cartella e premere Invio.

Compilare il programma con il comando:

```sh
clang++ -std=c++17 src/main.cpp -lsqlite3 -o gestione_spese
```

Avviare il programma dalla stessa cartella:

```sh
./gestione_spese
```

Su Linux, con GCC e il pacchetto di sviluppo SQLite installati, il comando di compilazione è:

```sh
g++ -std=c++17 src/main.cpp -lsqlite3 -o gestione_spese
./gestione_spese
```

## Utilizzo

1. Gestione Categorie: inserire il nome di una nuova categoria.
2. Inserisci Spesa: inserire data, importo, categoria e, se si vuole, una descrizione.
3. Definisci Budget Mensile: inserire il mese, la categoria e il limite di spesa.
4. Visualizza Report: scegliere il totale per categoria, il confronto con il budget o l'elenco completo delle spese.
5. Esci: chiudere il programma.

Le date vanno scritte come YYYY-MM-DD e i mesi come YYYY-MM. Gli importi sono in euro, positivi e con al massimo due decimali; si può usare la virgola o il punto. Nel database sono salvati come centesimi interi.

Il file `spese.db` viene creato automaticamente al primo avvio. Le spese e i budget restano disponibili anche dopo la chiusura del programma. Per effettuare prove senza modificare dati già salvati, usare una copia separata della cartella del progetto.

## Dati di esempio

Per provare i dati contenuti in `sql/dati_esempio.sql`, usare una copia del progetto in cui non esiste ancora `spese.db`. Con il programma SQLite da Terminale disponibile, eseguire dalla cartella del progetto:

```sh
sqlite3 spese.db < sql/database.sql
sqlite3 spese.db < sql/dati_esempio.sql
./gestione_spese
```

Lo script dei dati di esempio va eseguito una sola volta su un database vuoto. Nel report mensile selezionare il mese `2025-01`. Per Alimentari il totale è 320,50 EUR e il budget è 300,00 EUR. Per Trasporti il totale è 120,00 EUR su 150,00 EUR. Per Shopping non ci sono spese, ma è presente un budget di 100,00 EUR.

## File del progetto

- `src/main.cpp`: codice sorgente.
- `sql/database.sql`: creazione delle tabelle e vincoli.
- `sql/dati_esempio.sql`: dati dimostrativi.
- `sql/query.sql`: istruzioni SQL utilizzate nel programma.
- `demo/`: cartella destinata alla registrazione effettiva del programma (video .mov o .mp4).

Il file `query.sql` contiene query con parametri (ad esempio `?1`), collegati dal programma ai valori inseriti dall'utente. Non deve essere eseguito in blocco.

Il video dimostrativo deve mostrare l'avvio, l'uso dei menu, un inserimento e la generazione di almeno un report. Non caricare su GitHub il file locale `spese.db` o il programma compilato.
