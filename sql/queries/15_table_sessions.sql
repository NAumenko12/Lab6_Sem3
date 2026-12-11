SELECT id           AS "ID",
       course_id    AS "ID курса",
       procedure_id AS "ID процедуры",
       session_date AS "Дата",
       CASE WHEN is_done THEN 'да' ELSE 'нет' END AS "Проведён"
FROM sessions
ORDER BY id;
