DROP TABLE IF EXISTS sessions;
DROP TABLE IF EXISTS courses;
DROP TABLE IF EXISTS procedures;
DROP TABLE IF EXISTS doctors;
DROP TABLE IF EXISTS patients;

CREATE TABLE patients (
    id         SERIAL PRIMARY KEY,
    full_name  VARCHAR(100) NOT NULL,
    birth_date DATE NOT NULL,
    phone      VARCHAR(20)
);

CREATE TABLE doctors (
    id        SERIAL PRIMARY KEY,
    full_name VARCHAR(100) NOT NULL,
    specialty VARCHAR(50) NOT NULL
);

CREATE TABLE procedures (
    id    SERIAL PRIMARY KEY,
    name  VARCHAR(100) NOT NULL,
    price NUMERIC(10, 2) NOT NULL CHECK (price >= 0)
);

CREATE TABLE courses (
    id         SERIAL PRIMARY KEY,
    patient_id INTEGER NOT NULL REFERENCES patients (id),
    doctor_id  INTEGER NOT NULL REFERENCES doctors (id),
    diagnosis  VARCHAR(200) NOT NULL,
    start_date DATE NOT NULL,
    end_date   DATE CHECK (end_date >= start_date)
);

CREATE TABLE sessions (
    id           SERIAL PRIMARY KEY,
    course_id    INTEGER NOT NULL REFERENCES courses (id) ON DELETE CASCADE,
    procedure_id INTEGER NOT NULL REFERENCES procedures (id),
    session_date DATE NOT NULL,
    is_done      BOOLEAN NOT NULL DEFAULT FALSE
);
