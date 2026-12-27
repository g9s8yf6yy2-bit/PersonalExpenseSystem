PRAGMA foreign_keys = ON;

CREATE TABLE IF NOT EXISTS categorie (
    id_categoria INTEGER PRIMARY KEY,
    nome TEXT NOT NULL COLLATE NOCASE UNIQUE
        CHECK (length(trim(nome)) > 0)
);

CREATE TABLE IF NOT EXISTS spese (
    id_spesa INTEGER PRIMARY KEY,
    data TEXT NOT NULL CHECK (
        data GLOB '[0-9][0-9][0-9][0-9]-[0-9][0-9]-[0-9][0-9]'
        AND substr(data, 1, 4) <> '0000'
        AND date(data, '+0 days') IS NOT NULL
        AND date(data, '+0 days') = data
    ),
    importo_centesimi INTEGER NOT NULL
        CHECK (typeof(importo_centesimi) = 'integer'
               AND importo_centesimi > 0),
    id_categoria INTEGER NOT NULL,
    descrizione TEXT,
    FOREIGN KEY (id_categoria)
        REFERENCES categorie(id_categoria)
        ON DELETE RESTRICT
);

CREATE TABLE IF NOT EXISTS budget (
    id_budget INTEGER PRIMARY KEY,
    mese TEXT NOT NULL CHECK (
        mese GLOB '[0-9][0-9][0-9][0-9]-[0-9][0-9]'
        AND substr(mese, 1, 4) <> '0000'
        AND substr(mese, 6, 2) BETWEEN '01' AND '12'
    ),
    id_categoria INTEGER NOT NULL,
    limite_centesimi INTEGER NOT NULL
        CHECK (typeof(limite_centesimi) = 'integer'
               AND limite_centesimi > 0),
    UNIQUE (mese, id_categoria),
    FOREIGN KEY (id_categoria)
        REFERENCES categorie(id_categoria)
        ON DELETE RESTRICT
);

