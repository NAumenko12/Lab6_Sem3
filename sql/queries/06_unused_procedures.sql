SELECT pr.name  AS "Процедура",
       pr.price AS "Цена"
FROM procedures pr
LEFT JOIN sessions s ON s.procedure_id = pr.id
WHERE s.id IS NULL;
