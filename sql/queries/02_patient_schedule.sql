SELECT s.id           AS "Сеанс",
       s.session_date AS "Дата",
       pr.name        AS "Процедура",
       pr.price       AS "Цена",
       CASE WHEN s.is_done THEN 'проведён' ELSE 'запланирован' END AS "Статус"
FROM sessions s
INNER JOIN courses c ON c.id = s.course_id
INNER JOIN patients p ON p.id = c.patient_id
INNER JOIN procedures pr ON pr.id = s.procedure_id
WHERE p.full_name ILIKE '%' || $1 || '%'
ORDER BY s.session_date;
