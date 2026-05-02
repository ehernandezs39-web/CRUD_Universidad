DROP DATABASE IF EXISTS universidad;

CREATE DATABASE universidad;
USE universidad;

-- =========================
-- TABLA: alumnos
-- =========================
CREATE TABLE alumnos (
    id INT AUTO_INCREMENT PRIMARY KEY,
    nombres VARCHAR(100) NOT NULL,
    apellidos VARCHAR(100) NOT NULL,
    carnet VARCHAR(25) NOT NULL
);

-- =========================
-- TABLA: cursos
-- =========================
CREATE TABLE cursos (
    id INT AUTO_INCREMENT PRIMARY KEY,
    nombre VARCHAR(100) NOT NULL,
    codigo VARCHAR(25) NOT NULL
);

-- =========================
-- TABLA: secciones
-- =========================
CREATE TABLE secciones (
    id INT AUTO_INCREMENT PRIMARY KEY,
    nombre VARCHAR(50) NOT NULL,
    jornada VARCHAR(50) NOT NULL
);

-- =========================
-- TABLA: alumnos_cursos
-- =========================
CREATE TABLE alumnos_cursos (
    id INT AUTO_INCREMENT PRIMARY KEY,
    alumno_id INT NOT NULL,
    curso_id INT NOT NULL,
    FOREIGN KEY (alumno_id) REFERENCES alumnos(id)
        ON DELETE CASCADE,
    FOREIGN KEY (curso_id) REFERENCES cursos(id)
        ON DELETE CASCADE
);

-- =========================
-- TABLA: alumnos_seccion
-- =========================
CREATE TABLE alumnos_seccion (
    id INT AUTO_INCREMENT PRIMARY KEY,
    alumno_id INT NOT NULL,
    seccion_id INT NOT NULL,
    FOREIGN KEY (alumno_id) REFERENCES alumnos(id)
        ON DELETE CASCADE,
    FOREIGN KEY (seccion_id) REFERENCES secciones(id)
        ON DELETE CASCADE
);

select * from alumnos_seccion




INSERT INTO alumnos (nombres, apellidos, carnet) VALUES
('Juan Carlos', 'Perez Lopez', 'A001'),
('Maria Fernanda', 'Lopez Garcia', 'A002'),
('Carlos Eduardo', 'Ramirez Soto', 'A003'),
('Ana Lucia', 'Gomez Morales', 'A004'),
('Luis Fernando', 'Martinez Diaz', 'A005');

INSERT INTO cursos (nombre, codigo) VALUES
('Programacion 1', 'PROG101'),
('Base de Datos', 'BD202'),
('Matematica Discreta', 'MAT303'),
('Fisica 1', 'FIS104'),
('Algoritmos', 'ALG205');

INSERT INTO secciones (nombre, jornada) VALUES
('A', 'Matutina'),
('B', 'Vespertina'),
('C', 'Nocturna');

INSERT INTO alumnos_cursos (alumno_id, curso_id) VALUES
(1, 1),
(1, 2),
(2, 1),
(2, 3),
(3, 2),
(3, 4),
(4, 1),
(4, 5),
(5, 3),
(5, 4);

INSERT INTO alumnos_seccion (alumno_id, seccion_id) VALUES
(1, 1),
(2, 1),
(3, 2),
(4, 2),
(5, 3);


select * from alumnos



SELECT
    a.id,
    a.nombres,
    a.apellidos,
    a.carnet,
    IFNULL(c.nombre, 'Sin cursos') AS curso,
    IFNULL(s.nombre, 'Sin seccion') AS seccion
FROM alumnos a
LEFT JOIN alumnos_cursos ac ON a.id = ac.alumno_id
LEFT JOIN cursos c ON ac.curso_id = c.id
LEFT JOIN alumnos_seccion ase ON a.id = ase.alumno_id
LEFT JOIN secciones s ON ase.seccion_id = s.id;