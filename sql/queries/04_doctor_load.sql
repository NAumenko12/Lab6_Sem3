SELECT d.full_name  AS "Врач",
       d.specialty  AS "Специальность",
       COUNT(c.id)  AS "Пациентов на лечении"
FROM doctors d
LEFT JOIN courses c ON c.doctor_id = d.id AND c.end_date IS NULL
GROUP BY d.id, d.full_name, d.specialty
ORDER BY COUNT(c.id) DESC, d.full_name;
