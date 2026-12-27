-- Query operative usate dal programma.
-- I simboli ?1, ?2, ... sono parametri SQLite.

-- Controllo esistenza categoria
SELECT id_categoria FROM categorie WHERE nome = ?1;

-- Inserimento categoria
INSERT INTO categorie (nome) VALUES (?1);

-- Inserimento spesa
INSERT INTO spese
    (data, importo_centesimi, id_categoria, descrizione)
VALUES (?1, ?2, ?3, ?4);

-- Inserimento o aggiornamento budget
INSERT INTO budget (mese, id_categoria, limite_centesimi)
VALUES (?1, ?2, ?3)
ON CONFLICT(mese, id_categoria) DO UPDATE SET
    limite_centesimi = excluded.limite_centesimi;

-- Report 1: tutte le categorie, anche senza spese
SELECT c.nome, COALESCE(SUM(s.importo_centesimi), 0)
FROM categorie AS c
LEFT JOIN spese AS s ON s.id_categoria = c.id_categoria
GROUP BY c.id_categoria, c.nome
ORDER BY c.nome;

-- Report 2: budget definiti per il mese richiesto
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

-- Report 3: elenco cronologico di tutte le spese
SELECT s.data, c.nome, s.importo_centesimi,
       COALESCE(s.descrizione, '')
FROM spese AS s
JOIN categorie AS c ON c.id_categoria = s.id_categoria
ORDER BY s.data, s.id_spesa;

