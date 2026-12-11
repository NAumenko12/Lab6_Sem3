SELECT pr.name   AS "Процедура",
       COUNT(*)  AS "Проведено раз"
FROM procedures pr
INNER JOIN sessions s ON s.procedure_id = pr.id
WHERE s.is_done = TRUE
GROUP BY pr.id, pr.name
HAVING COUNT(*) > $1::INTEGER
ORDER BY COUNT(*) DESC;
