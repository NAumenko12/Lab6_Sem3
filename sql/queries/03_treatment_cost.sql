SELECT p.full_name   AS "Пациент",
       COUNT(s.id)   AS "Сеансов",
       SUM(pr.price) AS "Стоимость лечения"
FROM patients p
INNER JOIN courses c ON c.patient_id = p.id
INNER JOIN sessions s ON s.course_id = c.id
INNER JOIN procedures pr ON pr.id = s.procedure_id
GROUP BY p.id, p.full_name
ORDER BY SUM(pr.price) DESC;
