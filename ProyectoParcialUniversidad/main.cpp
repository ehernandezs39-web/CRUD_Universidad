#include <iostream>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <string>
#include <sstream>

using namespace std;




SQLHENV entorno;
SQLHDBC conexion;
SQLHSTMT consulta;



/* =========================
   By Emerson Hernandez
========================= */

void limpiar() {
    system("cls");
}

void pausar() {
    cout << "\nPresione una tecla para continuar...";
    system("pause");
}

string convertirTexto(int numero) {
    stringstream ss;
    ss << numero;
    return ss.str();
}

void ejecutarSQL(string sql) {
    SQLAllocHandle(SQL_HANDLE_STMT, conexion, &consulta);
    SQLRETURN ret = SQLExecDirect(consulta, (SQLCHAR*)sql.c_str(), SQL_NTS);

    if (SQL_SUCCEEDED(ret)) {
        cout << "\nOperacion realizada correctamente.\n";
    } else {
        cout << "\nError al ejecutar la consulta SQL.\n";
    }

    SQLFreeHandle(SQL_HANDLE_STMT, consulta);
}

bool conectarBD() {
    SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &entorno);
    SQLSetEnvAttr(entorno, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, 0);
    SQLAllocHandle(SQL_HANDLE_DBC, entorno, &conexion);

    SQLCHAR* cadena = (SQLCHAR*)"DRIVER={MySQL ODBC 8.0 ANSI Driver};SERVER=localhost;DATABASE=universidad;USER=root;PASSWORD=root;";

    SQLRETURN ret = SQLDriverConnect(conexion, NULL, cadena, SQL_NTS, NULL, 0, NULL, SQL_DRIVER_NOPROMPT);

    if (!SQL_SUCCEEDED(ret)) {
        cout << "Error de conexion a la base de datos.\n";
        return false;
    }

    return true;
}

void cerrarConexion() {
    SQLDisconnect(conexion);
    SQLFreeHandle(SQL_HANDLE_DBC, conexion);
    SQLFreeHandle(SQL_HANDLE_ENV, entorno);
}

/* =========================
   MODULO ALUMNOS
========================= */

void listarAlumnos() {
    limpiar();

    string sql =
    "SELECT a.id, a.nombres, a.apellidos, a.carnet, "
    "IFNULL(c.nombre, 'Sin cursos') AS curso, "
    "IFNULL(s.nombre, 'Sin seccion') AS seccion "
    "FROM alumnos a "
    "LEFT JOIN alumnos_cursos ac ON a.id = ac.alumno_id "
    "LEFT JOIN cursos c ON ac.curso_id = c.id "
    "LEFT JOIN alumnos_seccion ase ON a.id = ase.alumno_id "
    "LEFT JOIN secciones s ON ase.seccion_id = s.id";

    SQLAllocHandle(SQL_HANDLE_STMT, conexion, &consulta);

    if (SQL_SUCCEEDED(SQLExecDirect(consulta, (SQLCHAR*)sql.c_str(), SQL_NTS))) {
        SQLINTEGER id;
        SQLCHAR nombres[100], apellidos[100], carnet[50], curso[100], seccion[50];

        cout << "===== LISTADO DE ALUMNOS =====\n\n";

        while (SQLFetch(consulta) == SQL_SUCCESS) {
            SQLGetData(consulta, 1, SQL_C_SLONG, &id, 0, NULL);
            SQLGetData(consulta, 2, SQL_C_CHAR, nombres, 100, NULL);
            SQLGetData(consulta, 3, SQL_C_CHAR, apellidos, 100, NULL);
            SQLGetData(consulta, 4, SQL_C_CHAR, carnet, 50, NULL);
            SQLGetData(consulta, 5, SQL_C_CHAR, curso, 100, NULL);
            SQLGetData(consulta, 6, SQL_C_CHAR, seccion, 50, NULL);

            cout << "ID: " << id
                 << " | " << nombres << " " << apellidos
                 << " | Carnet: " << carnet
                 << " | Curso: " << curso
                 << " | Seccion: " << seccion << endl;
        }
    } else {
        cout << "Error al listar alumnos.\n";
    }

    SQLFreeHandle(SQL_HANDLE_STMT, consulta);
    pausar();
}

void grabarAlumno() {
    string nombres, apellidos, carnet;

    limpiar();
    cin.ignore();

    cout << "===== GRABAR ALUMNO =====\n\n";
    cout << "Nombres: ";
    getline(cin, nombres);

    cout << "Apellidos: ";
    getline(cin, apellidos);

    cout << "Carnet: ";
    getline(cin, carnet);

    string sql = "INSERT INTO alumnos(nombres, apellidos, carnet) VALUES('"
               + nombres + "', '" + apellidos + "', '" + carnet + "')";

    ejecutarSQL(sql);
    pausar();
}

void modificarAlumno() {
    int id;
    string nombres, apellidos, carnet;

    limpiar();

    cout << "===== MODIFICAR ALUMNO =====\n\n";
    cout << "ID del alumno: ";
    cin >> id;
    cin.ignore();

    cout << "Nuevos nombres: ";
    getline(cin, nombres);

    cout << "Nuevos apellidos: ";
    getline(cin, apellidos);

    cout << "Nuevo carnet: ";
    getline(cin, carnet);

    string sql = "UPDATE alumnos SET nombres='" + nombres
               + "', apellidos='" + apellidos
               + "', carnet='" + carnet
               + "' WHERE id=" + convertirTexto(id);

    ejecutarSQL(sql);
    pausar();
}

void eliminarAlumno() {
    int id;

    limpiar();

    cout << "===== ELIMINAR ALUMNO =====\n\n";
    cout << "ID del alumno a eliminar: ";
    cin >> id;

    string sql = "DELETE FROM alumnos WHERE id=" + convertirTexto(id);

    ejecutarSQL(sql);
    pausar();
}

/* =========================
   MODULO CURSOS
========================= */

void listarCursos() {
    limpiar();

    SQLAllocHandle(SQL_HANDLE_STMT, conexion, &consulta);

    if (SQL_SUCCEEDED(SQLExecDirect(consulta, (SQLCHAR*)"SELECT id, nombre, codigo FROM cursos", SQL_NTS))) {
        SQLINTEGER id;
        SQLCHAR nombre[100], codigo[50];

        cout << "===== LISTADO DE CURSOS =====\n\n";

        while (SQLFetch(consulta) == SQL_SUCCESS) {
            SQLGetData(consulta, 1, SQL_C_SLONG, &id, 0, NULL);
            SQLGetData(consulta, 2, SQL_C_CHAR, nombre, 100, NULL);
            SQLGetData(consulta, 3, SQL_C_CHAR, codigo, 50, NULL);

            cout << "ID: " << id << " | Curso: " << nombre << " | Codigo: " << codigo << endl;
        }
    } else {
        cout << "Error al listar cursos.\n";
    }

    SQLFreeHandle(SQL_HANDLE_STMT, consulta);
    pausar();
}

void grabarCurso() {
    string nombre, codigo;

    limpiar();
    cin.ignore();

    cout << "===== GRABAR CURSO =====\n\n";
    cout << "Nombre del curso: ";
    getline(cin, nombre);

    cout << "Codigo del curso: ";
    getline(cin, codigo);

    string sql = "INSERT INTO cursos(nombre, codigo) VALUES('"
               + nombre + "', '" + codigo + "')";

    ejecutarSQL(sql);
    pausar();
}

void modificarCurso() {
    int id;
    string nombre, codigo;

    limpiar();

    cout << "===== MODIFICAR CURSO =====\n\n";
    cout << "ID del curso: ";
    cin >> id;
    cin.ignore();

    cout << "Nuevo nombre: ";
    getline(cin, nombre);

    cout << "Nuevo codigo: ";
    getline(cin, codigo);

    string sql = "UPDATE cursos SET nombre='" + nombre
               + "', codigo='" + codigo
               + "' WHERE id=" + convertirTexto(id);

    ejecutarSQL(sql);
    pausar();
}

void eliminarCurso() {
    int id;

    limpiar();

    cout << "===== ELIMINAR CURSO =====\n\n";
    cout << "ID del curso a eliminar: ";
    cin >> id;

    string sql = "DELETE FROM cursos WHERE id=" + convertirTexto(id);

    ejecutarSQL(sql);
    pausar();
}

/* =========================
   MODULO SECCIONES
========================= */

void listarSecciones() {
    limpiar();

    SQLAllocHandle(SQL_HANDLE_STMT, conexion, &consulta);

    if (SQL_SUCCEEDED(SQLExecDirect(consulta, (SQLCHAR*)"SELECT id, nombre, jornada FROM secciones", SQL_NTS))) {
        SQLINTEGER id;
        SQLCHAR nombre[50], jornada[50];

        cout << "===== LISTADO DE SECCIONES =====\n\n";

        while (SQLFetch(consulta) == SQL_SUCCESS) {
            SQLGetData(consulta, 1, SQL_C_SLONG, &id, 0, NULL);
            SQLGetData(consulta, 2, SQL_C_CHAR, nombre, 50, NULL);
            SQLGetData(consulta, 3, SQL_C_CHAR, jornada, 50, NULL);

            cout << "ID: " << id << " | Seccion: " << nombre << " | Jornada: " << jornada << endl;
        }
    } else {
        cout << "Error al listar secciones.\n";
    }

    SQLFreeHandle(SQL_HANDLE_STMT, consulta);
    pausar();
}

void grabarSeccion() {
    string nombre, jornada;

    limpiar();
    cin.ignore();

    cout << "===== GRABAR SECCION =====\n\n";
    cout << "Nombre de seccion: ";
    getline(cin, nombre);

    cout << "Jornada: ";
    getline(cin, jornada);

    string sql = "INSERT INTO secciones(nombre, jornada) VALUES('"
               + nombre + "', '" + jornada + "')";

    ejecutarSQL(sql);
    pausar();
}

void modificarSeccion() {
    int id;
    string nombre, jornada;

    limpiar();

    cout << "===== MODIFICAR SECCION =====\n\n";
    cout << "ID de seccion: ";
    cin >> id;
    cin.ignore();

    cout << "Nuevo nombre: ";
    getline(cin, nombre);

    cout << "Nueva jornada: ";
    getline(cin, jornada);

    string sql = "UPDATE secciones SET nombre='" + nombre
               + "', jornada='" + jornada
               + "' WHERE id=" + convertirTexto(id);

    ejecutarSQL(sql);
    pausar();
}

void eliminarSeccion() {
    int id;

    limpiar();

    cout << "===== ELIMINAR SECCION =====\n\n";
    cout << "ID de seccion a eliminar: ";
    cin >> id;

    string sql = "DELETE FROM secciones WHERE id=" + convertirTexto(id);

    ejecutarSQL(sql);
    pausar();
}

/* =========================
   ALUMNOS - CURSOS
========================= */

void listarAlumnosCursos() {
    limpiar();

    string sql =
    "SELECT ac.id, a.nombres, a.apellidos, c.nombre, c.codigo "
    "FROM alumnos_cursos ac "
    "INNER JOIN alumnos a ON ac.alumno_id = a.id "
    "INNER JOIN cursos c ON ac.curso_id = c.id";

    SQLAllocHandle(SQL_HANDLE_STMT, conexion, &consulta);

    if (SQL_SUCCEEDED(SQLExecDirect(consulta, (SQLCHAR*)sql.c_str(), SQL_NTS))) {
        SQLINTEGER id;
        SQLCHAR nombres[100], apellidos[100], curso[100], codigo[50];

        cout << "===== ALUMNOS - CURSOS =====\n\n";

        while (SQLFetch(consulta) == SQL_SUCCESS) {
            SQLGetData(consulta, 1, SQL_C_SLONG, &id, 0, NULL);
            SQLGetData(consulta, 2, SQL_C_CHAR, nombres, 100, NULL);
            SQLGetData(consulta, 3, SQL_C_CHAR, apellidos, 100, NULL);
            SQLGetData(consulta, 4, SQL_C_CHAR, curso, 100, NULL);
            SQLGetData(consulta, 5, SQL_C_CHAR, codigo, 50, NULL);

            cout << "ID asignacion: " << id
                 << " | Alumno: " << nombres << " " << apellidos
                 << " | Curso: " << curso
                 << " | Codigo: " << codigo << endl;
        }
    } else {
        cout << "Error al listar asignaciones.\n";
    }

    SQLFreeHandle(SQL_HANDLE_STMT, consulta);
    pausar();
}

void grabarAlumnoCurso() {
    int alumnoId, cursoId;

    limpiar();

    cout << "===== ASIGNAR CURSO A ALUMNO =====\n\n";
    cout << "ID del alumno: ";
    cin >> alumnoId;

    cout << "ID del curso: ";
    cin >> cursoId;

    string sql = "INSERT INTO alumnos_cursos(alumno_id, curso_id) VALUES("
               + convertirTexto(alumnoId) + ", "
               + convertirTexto(cursoId) + ")";

    ejecutarSQL(sql);
    pausar();
}

void modificarAlumnoCurso() {
    int id, cursoId;

    limpiar();

    cout << "===== MODIFICAR ASIGNACION ALUMNO-CURSO =====\n\n";
    cout << "ID de asignacion: ";
    cin >> id;

    cout << "Nuevo ID de curso: ";
    cin >> cursoId;

    string sql = "UPDATE alumnos_cursos SET curso_id="
               + convertirTexto(cursoId)
               + " WHERE id=" + convertirTexto(id);

    ejecutarSQL(sql);
    pausar();
}

void eliminarAlumnoCurso() {
    int id;

    limpiar();

    cout << "===== ELIMINAR ASIGNACION ALUMNO-CURSO =====\n\n";
    cout << "ID de asignacion: ";
    cin >> id;

    string sql = "DELETE FROM alumnos_cursos WHERE id=" + convertirTexto(id);

    ejecutarSQL(sql);
    pausar();
}

/* =========================
   ALUMNOS - SECCION
========================= */

void listarAlumnosSeccion() {
    limpiar();

    string sql =
    "SELECT ase.id, a.nombres, a.apellidos, s.nombre, s.jornada "
    "FROM alumnos_seccion ase "
    "INNER JOIN alumnos a ON ase.alumno_id = a.id "
    "INNER JOIN secciones s ON ase.seccion_id = s.id";

    SQLAllocHandle(SQL_HANDLE_STMT, conexion, &consulta);

    if (SQL_SUCCEEDED(SQLExecDirect(consulta, (SQLCHAR*)sql.c_str(), SQL_NTS))) {
        SQLINTEGER id;
        SQLCHAR nombres[100], apellidos[100], seccion[50], jornada[50];

        cout << "===== ALUMNOS - SECCION =====\n\n";

        while (SQLFetch(consulta) == SQL_SUCCESS) {
            SQLGetData(consulta, 1, SQL_C_SLONG, &id, 0, NULL);
            SQLGetData(consulta, 2, SQL_C_CHAR, nombres, 100, NULL);
            SQLGetData(consulta, 3, SQL_C_CHAR, apellidos, 100, NULL);
            SQLGetData(consulta, 4, SQL_C_CHAR, seccion, 50, NULL);
            SQLGetData(consulta, 5, SQL_C_CHAR, jornada, 50, NULL);

            cout << "ID asignacion: " << id
                 << " | Alumno: " << nombres << " " << apellidos
                 << " | Seccion: " << seccion
                 << " | Jornada: " << jornada << endl;
        }
    } else {
        cout << "Error al listar asignaciones.\n";
    }

    SQLFreeHandle(SQL_HANDLE_STMT, consulta);
    pausar();
}

void grabarAlumnoSeccion() {
    int alumnoId, seccionId;

    limpiar();

    cout << "===== ASIGNAR SECCION A ALUMNO =====\n\n";
    cout << "ID del alumno: ";
    cin >> alumnoId;

    cout << "ID de seccion: ";
    cin >> seccionId;

    string sql = "INSERT INTO alumnos_seccion(alumno_id, seccion_id) VALUES("
               + convertirTexto(alumnoId) + ", "
               + convertirTexto(seccionId) + ")";

    ejecutarSQL(sql);
    pausar();
}

void modificarAlumnoSeccion() {
    int id, seccionId;

    limpiar();

    cout << "===== MODIFICAR ASIGNACION ALUMNO-SECCION =====\n\n";
    cout << "ID de asignacion: ";
    cin >> id;

    cout << "Nuevo ID de seccion: ";
    cin >> seccionId;

    string sql = "UPDATE alumnos_seccion SET seccion_id="
               + convertirTexto(seccionId)
               + " WHERE id=" + convertirTexto(id);

    ejecutarSQL(sql);
    pausar();
}

void eliminarAlumnoSeccion() {
    int id;

    limpiar();

    cout << "===== ELIMINAR ASIGNACION ALUMNO-SECCION =====\n\n";
    cout << "ID de asignacion: ";
    cin >> id;

    string sql = "DELETE FROM alumnos_seccion WHERE id=" + convertirTexto(id);

    ejecutarSQL(sql);
    pausar();
}

/* =========================
   MENUS
========================= */

void menuAlumnos() {
    int opcion;

    do {
        limpiar();

        cout << "===== MODULO ALUMNOS =====\n";
        cout << "1. Listar\n";
        cout << "2. Grabar\n";
        cout << "3. Modificar\n";
        cout << "4. Eliminar\n";
        cout << "5. Regresar\n";
        cout << "Opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: listarAlumnos(); break;
            case 2: grabarAlumno(); break;
            case 3: modificarAlumno(); break;
            case 4: eliminarAlumno(); break;
        }

    } while (opcion != 5);
}

void menuCursos() {
    int opcion;

    do {
        limpiar();

        cout << "===== MODULO CURSOS =====\n";
        cout << "1. Listar\n";
        cout << "2. Grabar\n";
        cout << "3. Modificar\n";
        cout << "4. Eliminar\n";
        cout << "5. Regresar\n";
        cout << "Opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: listarCursos(); break;
            case 2: grabarCurso(); break;
            case 3: modificarCurso(); break;
            case 4: eliminarCurso(); break;
        }

    } while (opcion != 5);
}

void menuSecciones() {
    int opcion;

    do {
        limpiar();

        cout << "===== MODULO SECCIONES =====\n";
        cout << "1. Listar\n";
        cout << "2. Grabar\n";
        cout << "3. Modificar\n";
        cout << "4. Eliminar\n";
        cout << "5. Regresar\n";
        cout << "Opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: listarSecciones(); break;
            case 2: grabarSeccion(); break;
            case 3: modificarSeccion(); break;
            case 4: eliminarSeccion(); break;
        }

    } while (opcion != 5);
}

void menuAlumnosCursos() {
    int opcion;

    do {
        limpiar();

        cout << "===== MODULO ALUMNOS - CURSOS =====\n";
        cout << "1. Listar\n";
        cout << "2. Grabar\n";
        cout << "3. Modificar\n";
        cout << "4. Eliminar\n";
        cout << "5. Regresar\n";
        cout << "Opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: listarAlumnosCursos(); break;
            case 2: grabarAlumnoCurso(); break;
            case 3: modificarAlumnoCurso(); break;
            case 4: eliminarAlumnoCurso(); break;
        }

    } while (opcion != 5);
}

void menuAlumnosSeccion() {
    int opcion;

    do {
        limpiar();

        cout << "===== MODULO ALUMNOS - SECCION =====\n";
        cout << "1. Listar\n";
        cout << "2. Grabar\n";
        cout << "3. Modificar\n";
        cout << "4. Eliminar\n";
        cout << "5. Regresar\n";
        cout << "Opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: listarAlumnosSeccion(); break;
            case 2: grabarAlumnoSeccion(); break;
            case 3: modificarAlumnoSeccion(); break;
            case 4: eliminarAlumnoSeccion(); break;
        }

    } while (opcion != 5);
}

void menuPrincipal() {
    int opcion;

    do {
        limpiar();

        cout << "===== SISTEMA UNIVERSIDAD =====\n";
        cout << "1. Alumnos\n";
        cout << "2. Cursos\n";
        cout << "3. Secciones\n";
        cout << "4. Alumnos - Cursos\n";
        cout << "5. Alumnos - Seccion\n";
        cout << "6. Salir\n";
        cout << "Opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: menuAlumnos(); break;
            case 2: menuCursos(); break;
            case 3: menuSecciones(); break;
            case 4: menuAlumnosCursos(); break;
            case 5: menuAlumnosSeccion(); break;
            case 6:
                cerrarConexion();
                cout << "\nConexion cerrada. Saliendo del sistema...\n";
                break;
        }

    } while (opcion != 6);
}

int main() {
    if (conectarBD()) {
        menuPrincipal();
    } else {
        system("pause");
    }

    return 0;
}
