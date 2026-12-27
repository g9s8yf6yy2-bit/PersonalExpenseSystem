-- Da eseguire una sola volta su un database vuoto.
PRAGMA foreign_keys = ON;
BEGIN TRANSACTION;

INSERT INTO categorie (id_categoria, nome) VALUES
    (1, 'Alimentari'),
    (2, 'Trasporti'),
    (3, 'Shopping');

INSERT INTO spese
    (data, importo_centesimi, id_categoria, descrizione)
VALUES
    ('2025-01-05', 12500, 1, 'Supermercato'),
    ('2025-01-15', 2500, 1, 'Pranzo'),
    ('2025-01-22', 17050, 1, 'Spesa settimanale'),
    ('2025-01-08', 5000, 2, 'Abbonamento autobus'),
    ('2025-01-23', 7000, 2, 'Carburante'),
    ('2025-02-02', 4500, 1, 'Supermercato');

INSERT INTO budget (mese, id_categoria, limite_centesimi) VALUES
    ('2025-01', 1, 30000),
    ('2025-01', 2, 15000),
    ('2025-01', 3, 10000);

COMMIT;
