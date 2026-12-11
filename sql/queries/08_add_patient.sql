INSERT INTO patients (full_name, birth_date, phone)
VALUES ($1, $2::DATE, $3)
RETURNING id AS "ID", full_name AS "Пациент", birth_date AS "Дата рождения", phone AS "Телефон";
