SELECT p.full_name   AS "Пациент",
       SUM(pr.price) AS "Стоимость лечения"
FROM patients p
INNER JOIN courses c ON c.patient_id = p.id
INNER JOIN sessions s ON s.course_id = c.id
INNER JOIN procedures pr ON pr.id = s.procedure_id
GROUP BY p.id, p.full_name
HAVING SUM(pr.price) > (
    SELECT AVG(patient_total.total)
    FROM (
        SELECT SUM(pr2.price) AS total
        FROM courses c2
        INNER JOIN sessions s2 ON s2.course_id = c2.id
        INNER JOIN procedures pr2 ON pr2.id = s2.procedure_id
        GROUP BY c2.patient_id
    ) AS patient_total
)
ORDER BY SUM(pr.price) DESC;
