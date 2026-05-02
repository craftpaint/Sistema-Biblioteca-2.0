#include <iostream> // Libreria estandar para entrada y salida de datos
#include <string>   // Libreria para el manejo de cadenas de texto profesional

using namespace std; // Uso del espacio de nombres estandar para evitar prefijos cin/cout

// =========================================================
// 1. FUNCIONES DE VALIDACIÓN MANUAL (REQUISITO TÉCNICO)
// =========================================================

// Funcion para validar enteros sin usar librerias externas como limits
int validarEntero() // Definicion de la funcion para procesar numeros enteros limpios
{ // Inicio del cuerpo de la funcion
	int valor; // Variable para almacenar el dato ingresado
	int bandera = 0; // Control de ciclo mediante entero (0 para falso, 1 para verdadero)
	while (bandera == 0) // Ciclo que persiste hasta que la entrada sea un numero real
	{ // Inicio del bucle de validacion
		if (cin >> valor) // Intenta extraer un entero del flujo de entrada
		{ // Inicio del condicional positivo
			if (cin.peek() == '\n') // Verifica que despues del numero solo haya un salto de linea
			{ // Inicio de la verificacion de limpieza
				bandera = 1; // El dato es correcto, se marca la salida del bucle
			} // Fin de la verificacion de limpieza
			else // Caso donde hay caracteres basura despues del numero
			{ // Inicio del manejo de basura
				cout << "Entrada invalida. Ingrese solo numeros: "; // Mensaje de advertencia
				cin.clear(); // Resetea los indicadores de error de la entrada
				while (cin.get() != '\n'); // Limpieza manual del buffer caracter por caracter
			} // Fin del manejo de basura
		} // Fin del condicional positivo
		else // Caso donde el primer caracter no es un numero
		{ // Inicio de manejo de error critico
			cout << "Error de tipo. Ingrese un valor numerico: "; // Mensaje de error
			cin.clear(); // Resetea los flags de error de la entrada
			while (cin.get() != '\n'); // Limpieza manual del buffer hasta encontrar el fin de linea
		} // Fin de manejo de error critico
	} // Fin del bucle de validacion
	return valor; // Retorna el entero validado al flujo principal
} // Fin de la funcion de validacion

// =========================================================
// 2. CLASE ESTÁTICA: CONTROL DE REGISTROS (REQUISITO TÉCNICO)
// =========================================================

class ContadorGlobal 
{
private:
	static int totalPersonas;
	static int totalLibros;
	static int totalSolicitudes; // Nueva métrica
	static int consultasRealizadas; // Nueva métrica
	
	//new: para personas registradas en opcion 7 de registro de personasstatic int personasRegistradas; // Atributo estático
	static int personasRegistradas; // Atributo estático
	
	// --- NUEVOS ATRIBUTOS 2.0 ---
	static int limiteLibrosPorPrestamo; // Máximo de ejemplares en un solo trámite
	static int limitePrestamosPorEstudiante; // Cuántas veces puede pedir un alumno
	
public:
	static void incrementarPersonas() { totalPersonas++; personasRegistradas++;}
	static void incrementarLibros() { totalLibros++; }
	static void incrementarSolicitudes() { totalSolicitudes++; }
	static void registrarConsulta() { consultasRealizadas++; }
	
	//NUEVOS GETTERS Y SETTERS VERSION 2.0
	// Getters y Setters para la configuración
	static void setLimiteLibros(int n) { limiteLibrosPorPrestamo = n; }
	static int getLimiteLibros() { return limiteLibrosPorPrestamo; }
	
	static void setLimitePrestamos(int n) { limitePrestamosPorEstudiante = n; }
	static int getLimitePrestamos() { return limitePrestamosPorEstudiante; }
	
	//new: metodos para opcion 7 de registro de usuarios
	static int getPersonasRegistradas() {
		return personasRegistradas;
	}
	
	static void mostrarEstadisticas() 
	{
		cout << "\n===================================================" << endl;
		cout << "       INFORME DE AUDITORIA E INVENTARIO           " << endl;
		cout << "===================================================" << endl;
		cout << "  [DATOS DE USUARIOS]" << endl;
		cout << "  -> Personas Registradas: " << totalPersonas << endl;
		cout << "  [ESTADO DE SOLICITUDES]" << endl;
		cout << "  -> Solicitudes Pendientes/Procesadas: " << totalSolicitudes << endl;
		cout << "  [METRICAS DE CONSULTA]" << endl;
		cout << "  -> Busquedas en Catalogo: " << consultasRealizadas << endl;
		cout << "\n  * Nota: El detalle por libro se consulta en el" << endl;
		cout << "    listado del Inventario General." << endl;
		cout << "===================================================" << endl;
	}
};

// Inicialización de las nuevas variables (Debajo de la clase)
int ContadorGlobal::totalPersonas = 0;
int ContadorGlobal::totalLibros = 0;
int ContadorGlobal::totalSolicitudes = 0;
int ContadorGlobal::consultasRealizadas = 0;

//new: inicilizador de registro de usuarios
int ContadorGlobal::personasRegistradas = 0;

//NUEVOS CONTADORES VERSION 2.0
// INICIALIZACIÓN (Debajo de la clase o antes del main)
int ContadorGlobal::limiteLibrosPorPrestamo = 5; // Valor por defecto
int ContadorGlobal::limitePrestamosPorEstudiante = 3; // Valor por defecto

// =========================================================
// 3. CLASE TEMPLATE: CAJA GENÉRICA (REQUISITO TÉCNICO)
// =========================================================

template <class T> // Definicion de plantilla para manejar cualquier tipo de objeto (Libro, Usuario, etc)
class Caja // Clase que actua como contenedor genérico de datos
{ // Inicio de la clase template
private: // Seccion de encapsulamiento de datos
	T* elementos; // Puntero para manejar un arreglo dinamico de objetos tipo T
	int capacidad; // Tamaño maximo actual del contenedor
	int cantidadActual; // Contador de objetos almacenados actualmente
public: // Interfaz publica para gestion de datos
	Caja() // Constructor por defecto de la caja [cite: 447, 537]
	{ // Inicio del constructor
		capacidad = 100; // Se define una capacidad base de 100 espacios
		elementos = new T[capacidad]; // Se reserva memoria dinamica para los elementos
		cantidadActual = 0; // Inicia sin elementos almacenados
	} // Fin del constructor
	
	void guardar(T objeto) // Metodo para insertar un nuevo objeto en el contenedor 
	{ // Inicio del metodo guardar
		if (cantidadActual < capacidad) // Verifica si aun hay espacio disponible en el arreglo
		{ // Inicio del condicional de espacio
			elementos[cantidadActual] = objeto; // Almacena el objeto en la posicion actual
			cantidadActual = cantidadActual + 1; // Incrementa el indice de llenado
		} // Fin del condicional de espacio
		else // Caso donde la caja esta llena
		{ // Inicio de manejo de desbordamiento
			cout << "Error: El contenedor esta lleno." << endl; // Informa al usuario del error
		} // Fin de manejo de desbordamiento
	} // Fin del metodo guardar
	
	T* obtenerElementos() // Metodo para exponer los elementos a procesos de busqueda
	{ // Inicio del metodo de acceso
		return elementos; // Retorna el puntero base del arreglo
	} // Fin del metodo de acceso
	
	int getCantidad() // Metodo para conocer cuantos elementos hay registrados
	{ // Inicio del metodo getter
		return cantidadActual; // Retorna el valor actual del contador
	} // Fin del metodo getter
}; // Fin de la clase template

// =========================================================
// 4. CLASE ABSTRACTA: PERSONA (BASE DE HERENCIA)
// =========================================================

class Persona // Clase base que define los atributos humanos comunes
{ // Inicio de la clase abstracta
protected: // Atributos protegidos para que las clases hijas puedan acceder a ellos [cite: 759]
	string nombre; // Almacena el nombre completo de la persona [cite: 496]
	string identificacion; // Almacena el documento unico de identidad [cite: 497]
	
	//new
	bool tieneMora; // Nuevo estado
	
public: // Metodos de comportamiento general
	Persona() : tieneMora(false)  // Por defecto todos inician en paz y salvo
	{ // Inicio del constructor
		nombre = ""; // Inicializa el nombre en blanco
		identificacion = ""; // Inicializa la identificacion en blanco
	} // Fin del constructor
	

	//new: para estados de mora:
	bool getTieneMora() { return tieneMora; }
	void setEstadoMora(bool estado) { tieneMora = estado; }
	
	//CORRECCION 1
	string getIdentificacion() // Getter para el pseudo-login
	{ // Inicio del metodo
		return identificacion; // Retorna el ID protegido
	} // Fin del metodo
	
	//new2: metodo get (getter) para obtener nombre
	string getNombre() { return nombre; }
	// Metodo virtual puro: Convierte a la clase en abstracta y obliga al polimorfismo
	
	//NUEVO 2.0 getters para tipo usuario e informacion adicional
	// NUEVAS FUNCIONES VIRTUALES PURAS PARA EL REPORTE
	virtual string getTipoUsuario() = 0; 
	virtual string getInformacionAdicional() = 0;
	
	virtual void mostrarInfo() = 0; // Funcion que cada tipo de personal debe implementar a su modo
	virtual ~Persona() // Destructor virtual para asegurar limpieza de memoria en clases derivadas
	{ // Inicio del destructor
	} // Fin del destructor
}; // Fin de la clase abstracta.


// =========================================================
// BLOQUE B: JERARQUÍA DE ACTORES Y REGISTRO ADAPTADO
// =========================================================

// ---------------------------------------------------------
// 2.1. CLASE HIJA: BIBLIOTECARIO (ADMINISTRATIVO)
// ---------------------------------------------------------

class Bibliotecario : public Persona // Hereda de la clase abstracta Persona
{ // Inicio de la clase Bibliotecario
private: // Atributos especificos para el personal de la biblioteca
	string codigoEmpleado; // Identificador laboral unico
	string turno; // Jornada de trabajo (Mañana/Tarde/Noche)
public: // Interfaz de registro y visualizacion
	Bibliotecario() : Persona() // Llama al constructor de la clase base
	{ // Inicio del constructor
		codigoEmpleado = ""; // Inicializa vacio
		turno = ""; // Inicializa vacio
	} // Fin del constructor
	
	void registrar() // Metodo para capturar los datos especificos del bibliotecario
	{ // Inicio del metodo registrar
		cout << "--- REGISTRO DE NUEVO BIBLIOTECARIO ---" << endl; // Encabezado
		cout << "Ingrese Nombre Completo: "; // Peticion de dato
		getline(cin >> ws, nombre); // Captura nombre con espacios, el ws es para corregir la omision de pedir el dato de nombre
		cout << "Ingrese Identificacion: "; // Peticion de ID
		getline(cin, identificacion); // Captura identificacion
		cout << "Ingrese Codigo de Empleado: "; // Atributo unico
		getline(cin, codigoEmpleado); // Captura codigo laboral
		cout << "Ingrese Turno (Mañana/Tarde/Noche): "; // Peticion de turno
		getline(cin, turno); // Captura horario
		ContadorGlobal::incrementarPersonas(); // Actualiza el contador estatico global
	} // Fin del metodo registrar
	
	//nuevo 2.0 getters de tipo usuario e informacion adicional:
	// DENTRO DE LA CLASE Bibliotecario:
	string getTipoUsuario() override { 
		return "Bibliotecario"; 
	}
	
	string getInformacionAdicional() override {
		return "Cod: " + codigoEmpleado + " | Turno: " + turno;
	
	}
	void mostrarInfo() override // Implementacion obligatoria del metodo virtual puro
	{ // Inicio del metodo polimorfico
		cout << "[BIBLIOTECARIO] Nombre: " << nombre // Muestra datos base
			<< " | ID: " << identificacion // Muestra ID
			<< " | Cod: " << codigoEmpleado // Muestra atributo unico
			<< " | Turno: " << turno << endl; // Muestra turno
	} // Fin del metodo polimorfico
}; // Fin de la clase Bibliotecario

// ---------------------------------------------------------
// 2.2. CLASE HIJA: ESTUDIANTE (CON SUB-CATEGORIZACIÓN)
// ---------------------------------------------------------

class Estudiante : public Persona // Hereda de Persona para representar al alumnado
{ // Inicio de la clase Estudiante
protected: // Atributos para hijos (Interno e Intercambio)
	string carrera; // Programa academico
	string semestre; // Nivel actual
	int tipoEstudiante; // 1 para Interno, 2 para Intercambio
public: // Metodos de gestion
	Estudiante() : Persona() // Constructor base del estudiante
	{ // Inicio del constructor
		carrera = ""; // Inicializa carrera
		semestre = ""; // Inicializa semestre
		tipoEstudiante = 0; // Inicializa sin tipo
	} // Fin del constructor
	
	// El metodo mostrarInfo se implementara en las sub-clases finales
}; // Fin de la clase Estudiante

// ---------------------------------------------------------
// 2.3. SUB-CLASE: ESTUDIANTE INTERNO
// ---------------------------------------------------------

class EstudianteInterno : public Estudiante // Especializacion para alumnos de la UMNG
{ // Inicio de la clase EstudianteInterno
private: // Atributos locales
	string facultad; // Sede o facultad a la que pertenece
public: // Interfaz
	void registrar() // Formulario adaptado para estudiante local
	{ // Inicio del metodo
		cout << "--- REGISTRO ESTUDIANTE INTERNO ---" << endl; // Encabezado
		cout << "Nombre: "; // Peticion
		getline(cin >> ws, nombre); // Captura, el ws es para corregir la omision de pedir el dato de nombre
		cout << "Identificacion: "; // Peticion
		getline(cin, identificacion); // Captura
		cout << "Carrera: "; // Dato de estudiante
		getline(cin, carrera); // Captura
		cout << "Facultad: "; // Dato especifico de interno
		getline(cin, facultad); // Captura
		ContadorGlobal::incrementarPersonas(); // Registro estatico
	} // Fin del metodo
	
	
	// nuevo: getters de tipo usuario e informacion adicional
	string getTipoUsuario() override { 
		return "Estudiante Interno"; 
	}
	
	string getInformacionAdicional() override {
		return "Carrera: " + carrera + " | Facultad: " + facultad;
	
	}
	void mostrarInfo() override // Polimorfismo: Muestra detalles de interno
	{ // Inicio del metodo
		cout << "[EST. INTERNO] " << nombre // Identifica tipo
			<< " | Carrera: " << carrera // Muestra carrera
			<< " | Facultad: " << facultad << endl; // Muestra facultad
	} // Fin del metodo
}; // Fin de la clase EstudianteInterno

// ---------------------------------------------------------
// 2.4. SUB-CLASE: ESTUDIANTE INTERCAMBIO
// ---------------------------------------------------------

class EstudianteIntercambio : public Estudiante // Alumnos de otras universidades
{ // Inicio de la clase EstudianteIntercambio
private: // Atributos de origen
	string universidadOrigen; // Institucion que lo envia
	string pais; // Pais de procedencia
public: // Interfaz
	void registrar() // Formulario con datos internacionales
	{ // Inicio del metodo
		cout << "--- REGISTRO ESTUDIANTE INTERCAMBIO ---" << endl; // Encabezado
		cout << "Nombre: "; // Peticion
		getline(cin >> ws, nombre); // Captura, el ws es para corregir la omision de pedir el dato de nombre
		cout << "Identificacion: "; 
		getline(cin, identificacion); // Obligatorio
		cout << "Universidad de Origen: "; // Dato unico
		getline(cin, universidadOrigen); // Captura
		cout << "Pais: "; // Dato unico
		getline(cin, pais); // Captura
		ContadorGlobal::incrementarPersonas(); // Registro estatico
	} // Fin del metodo
	
	// nuevo 2.0: getters para tipo de usuario e información adicional
	string getTipoUsuario() override { 
		return "Estudiante Externo"; 
	}
	
	string getInformacionAdicional() override {
		return "Origen: " + universidadOrigen + " | Pais: " + pais;
	
	}
	void mostrarInfo() override // Polimorfismo para visitantes
	{ // Inicio del metodo
		cout << "[EST. INTERCAMBIO] " << nombre // Identifica tipo
			<< " | Origen: " << universidadOrigen // Muestra universidad
			<< " | Pais: " << pais << endl; // Muestra procedencia
	} // Fin del metodo
}; // Fin de la clase EstudianteIntercambio

// ---------------------------------------------------------
// 2.5. CLASE HIJA: DOCENTE / ADMINISTRATIVO / EXTERNO
// ---------------------------------------------------------

class PersonalGeneral : public Persona // Clase para Docentes, Administrativos, Empleados y Externos
{ // Inicio de la clase PersonalGeneral
private: // Atributos compartidos por personal de planta y externos
	string dependencia; // Area o empresa de procedencia
	string categoria; // (Docente/Administrativo/Empleado/Externo)
public: // Interfaz
	void registrar(int tipo) // Recibe el tipo exacto desde el menu principal
	{ // Inicio del metodo
		// Ajustamos la asignación de categoría para que coincida con el menú del sistema
		if (tipo == 4) { categoria = "Docente"; } 
		else if (tipo == 5) { categoria = "Administrativo"; } 
		else if (tipo == 6) { categoria = "Personal Externo"; }
		else { categoria = "Empleado/General"; } // Caso por defecto para evitar vacíos
		
		cout << "\n--- FORMULARIO DE REGISTRO: " << categoria << " ---" << endl;
		
		// CAMPOS OBLIGATORIOS (Heredados de Persona)
		cout << "Nombre Completo: ";
		cin >> ws; // Limpia espacios en blanco del buffer antes de leer
		getline(cin, nombre); 
		
		cout << "Numero de Identificacion (ID): ";
		// No usamos ws aqui para que si el usuario presiona enter por error, lo obligue a escribir
		getline(cin, identificacion); 
		
		// CAMPO ESPECIFICO DE PERSONAL GENERAL
		cout << "Dependencia, Facultad o Empresa: ";
		getline(cin, dependencia);
		
		// Registro en la métrica global
		ContadorGlobal::incrementarPersonas(); 
		
		cout << "[SISTEMA] Registro de " << categoria << " exitoso.\n" << endl;
	} // Fin del metodo
	
	// nuevo 2.0 getters para tipo de usuario e información adicional
	string getTipoUsuario() override { 
		// Retornamos la categoria asignada en el registro (Docente, Administrativo, etc.)
		return categoria; 
	}
	
	string getInformacionAdicional() override {
		return "Dependencia: " + dependencia;
	}
	
	void mostrarInfo() override // Muestra la info segun la categoria asignada
	{ // Inicio del metodo
		cout << "[" << categoria << "] " << nombre // Identifica rol
			<< " | ID: " << identificacion // Muestra ID
			<< " | Depto: " << dependencia << endl; // Muestra dependencia
	} // Fin del metodo
}; // Fin de la clase PersonalGeneral


// =========================================================
// BLOQUE C: ENTIDADES DE NEGOCIO Y RELACIONES TÉCNICAS
// =========================================================

// ---------------------------------------------------------
// 3.1. CLASE ABSTRACTA: RECURSO BIBLIOGRAFICO
// ---------------------------------------------------------

class RecursoBibliografico // Clase base para cualquier material de la biblioteca
{ // Inicio de la clase
protected: // Atributos accesibles para clases derivadas (Libro, Revista, etc.)
	string titulo; // Nombre del recurso
	string codigo; // Identificador unico (ISBN o ID interno)
	int disponible; // 1 para disponible, 0 para prestado (uso de int segun requisito)
public: // Interfaz de gestion
	RecursoBibliografico() // Constructor base
	{ // Inicio del constructor
		titulo = ""; // Inicializa cadena vacia
		codigo = ""; // Inicializa cadena vacia
		disponible = 1; // Por defecto, todo recurso nuevo esta disponible
	} // Fin del constructor
	
	// Metodos de acceso (Getters y Setters)
	string getTitulo() { return titulo; } // Retorna el titulo
	string getCodigo() { return codigo; } // Retorna el codigo unico
	int estaDisponible() { return disponible; } // Retorna el estado actual
	void setDisponible(int estado) { disponible = estado; } // Cambia el estado (0 o 1)
	
	virtual void mostrarDetalles() = 0; // Metodo virtual puro para polimorfismo
	virtual ~RecursoBibliografico() {} // Destructor virtual
}; // Fin de la clase abstracta

// ---------------------------------------------------------
// 3.2. CLASE HIJA: LIBRO (ESPECIALIZACIÓN)
// ---------------------------------------------------------

class Libro : public RecursoBibliografico 
{
private:
	string autor;
	string areaEstudio;
	
	//nuevo 2.0: atributo facultad en objeto libro
	string facultad;
	
	// --- NUEVOS ATRIBUTOS DE INVENTARIO ---
	int cantidadTotal;      // Stock fisico total
	int cantidadPrestados;  // Cuantos estan afuera
	int cantidadEnMora;     // Cuantos estan en proceso de sancion
	int cantidadEnExtension; // Cuantos tienen plazo ampliado
	
public:
	Libro() : RecursoBibliografico() {
		autor = ""; areaEstudio = ""; facultad = "";
		cantidadTotal = 0; cantidadPrestados = 0;
		cantidadEnMora = 0; cantidadEnExtension = 0;
	}
	
	void registrarLibro() {
		cout << "--- FORMULARIO DE RECURSO ---" << endl;
		cout << "Ingrese Titulo: "; getline(cin >> ws, titulo);
		cout << "Ingrese Codigo (ISBN): "; getline(cin, codigo);
		cout << "Ingrese Autor: "; getline(cin, autor);
		cout << "Ingrese Area de Estudio: "; getline(cin, areaEstudio);
		cout << "Ingrese Facultad de Estudio: "; getline(cin, facultad);
		// La cantidad se asignara mediante un Setter desde el Sistema
	}
	
	//nuevo version 2.0: atributo agregado facultad
	string getFacultad() { return facultad; }
	
	//nuevo 2.0: getter de obtener autor
	string getAutor() { return autor; }
	
	// Setters y Getters para el control dinamico
	void setStockInicial(int cant) { cantidadTotal = cant; }
	int getStockDisponible() { return cantidadTotal - cantidadPrestados; }
	
	// Metodos que usaremos en los pasos 3, 4 y 5
	void registrarSalida() { cantidadPrestados++; }
	void registrarRetorno() { cantidadPrestados--; }
	void marcarMora(int s) { cantidadEnMora += s; } 
	void marcarExtension(int s) { cantidadEnExtension += s; }
	
	void mostrarDetalles() override {
		cout << "[LIBRO] " << titulo << " | Area: " << areaEstudio 
			<< " | Stock Total: " << cantidadTotal 
			<< " | Disponibles: " << getStockDisponible() 
			<< " | En Prestamo: " << cantidadPrestados << endl;
	}
	
	string getArea() { return areaEstudio; }
};

// ---------------------------------------------------------
// 3.3. CLASE: CATALOGO (RELACIÓN DE AGREGACIÓN)
// ---------------------------------------------------------

class Catalogo // Organiza los libros pero no es "dueño" de su existencia total
{ // Inicio de la clase
private: // El catalogo utiliza la Caja genérica para agrupar libros
	Caja<Libro> coleccion; // Agregacion: El catalogo "TIENE" libros
public: // Metodos de gestion de inventario
	void agregarAlCatalogo(Libro nuevoLibro) // Recibe un objeto libro ya creado
	{ // Inicio del metodo
		coleccion.guardar(nuevoLibro); // Almacena el libro en la caja del catalogo
	} // Fin del metodo
	
	// NUEVO GETTER PARA LA AUDITORIA DE INVENTARIO: Necesario para tener un puente de acceso a datos encapsulados como privados
	Caja<Libro>& getColeccion() { 
		return coleccion; 
	}
	
	//NUEVO 2.0: Cambio de funcion de buscar por área al MOTOR AVANZADO MULTICRITERIO
	void buscarAvanzado(string filtro) // Reemplaza a buscarPorArea
	{ 
		ContadorGlobal::registrarConsulta(); 
		cout << "\n--- RESULTADOS DE BUSQUEDA AVANZADA (Criterio: " << filtro << ") ---" << endl;
		
		Libro* lista = coleccion.obtenerElementos();
		int total = coleccion.getCantidad();
		int encontrados = 0;
		
		for (int i = 0; i < total; i++) 
		{
			// Aplicamos el motor de búsqueda multicriterio
			bool coincide = (lista[i].getFacultad().find(filtro) != string::npos ||
							 lista[i].getArea().find(filtro) != string::npos ||
							 lista[i].getAutor().find(filtro) != string::npos ||
							 lista[i].getTitulo().find(filtro) != string::npos ||
							 lista[i].getCodigo() == filtro);
			
			if (coincide) 
			{
				// Mantenemos la presentación actual del Módulo 6 (Detallada)
				lista[i].mostrarDetalles(); 
				cout << "---------------------------------------" << endl;
				encontrados++;
			}
		}
		
		if (encontrados == 0) 
		{
			cout << "[AVISO] No se encontraron coincidencias para su busqueda." << endl;
		} else {
			cout << "[SISTEMA] Se encontraron " << encontrados << " libros." << endl;
		}
	}
	
	// ---------------------------------------------------------
	// NUEVO: MOTOR DE BUSQUEDA DINÁMICO 2.0
	// ---------------------------------------------------------
	void mostrarJerarquiaFiltrada(string filtro = "") {
		// Registramos la consulta en las estadísticas globales
		ContadorGlobal::registrarConsulta(); 
		
		Libro* lista = coleccion.obtenerElementos();
		int total = coleccion.getCantidad();
		bool hayCoincidencias = false;
		
		cout << "\n============================================================" << endl;
		cout << "   RESULTADOS DE BUSQUEDA: " << (filtro == "" ? "TODO EL CATALOGO" : filtro) << endl;
		cout << "============================================================" << endl;
		
		for (int i = 0; i < total; i++) {
			// Convertimos la búsqueda a una validación dinámica multicriterio
			// El método find() busca el texto dentro de los atributos, si no lo halla devuelve npos
			bool coincide = (filtro == "" || 
							 lista[i].getFacultad().find(filtro) != string::npos ||
							 lista[i].getArea().find(filtro) != string::npos ||
							 lista[i].getAutor().find(filtro) != string::npos ||
							 lista[i].getTitulo().find(filtro) != string::npos ||
							 lista[i].getCodigo() == filtro);
			
			if (coincide) {
				hayCoincidencias = true;
				// Impresión jerárquica y organizada
				cout << "[FACULTAD]: " << lista[i].getFacultad() << endl;
				cout << "  |-- [AREA]:  " << lista[i].getArea() << endl;
				cout << "  |    |-- [AUTOR]: " << lista[i].getAutor() << endl;
				cout << "  |    |    |-- LIBRO: " << lista[i].getTitulo() 
					<< " (ISBN: " << lista[i].getCodigo() << ")" << endl;
				cout << "  |    |    |   STOCK ACTUAL: " << lista[i].getStockDisponible() << endl;
				cout << "  --------------------------------------------------------" << endl;
			}
		}
		
		if (!hayCoincidencias) {
			cout << "[AVISO] No se encontraron libros que coincidan con: " << filtro << endl;
		}
		cout << "============================================================\n" << endl;
	}
	
	
	Libro* buscarLibroPorCodigo(string cod) {
		for (int i = 0; i < coleccion.getCantidad(); i++) {
			if (coleccion.obtenerElementos()[i].getCodigo() == cod) {
				return &coleccion.obtenerElementos()[i]; // Retorna la dirección del libro
			}
		}
		return nullptr; // Si no lo encuentra 
	}
	
}; // Fin de la clase Catalogo

// ---------------------------------------------------------
// 3.4. CLASE: PRESTAMO (RELACIÓN DE COMPOSICIÓN)
// ---------------------------------------------------------

class Prestamo // Esta clase es el corazon de la transaccion
{ // Inicio de la clase
private: // Atributos de control de salida
	string idPrestamo; // Codigo unico de transaccion
	string fechaSalida; // Fecha de registro
	int diasPactados; // Tiempo de uso permitido
	Libro libroAsociado; // COMPOSICION: El prestamo contiene al objeto libro
	Persona* usuarioAsociado; // ASOCIACION: Vinculo con el usuario (puntero)
	int activo; // 1 si el prestamo sigue vigente, 0 si ya se devolvio
	
	//new: dato para simular dias trasncurridos para sanciones y mora
	int diasTranscurridos; // Para simular el paso del tiempo en la prueba
	
public: // Interfaz de control
	//new: nuevos métodos para obtener usuarios de prestamos de libros
	// Agrega estos métodos si no los tienes:
	int isActivo() { return activo; }
	string getCodigoLibroAsociado() { return libroAsociado.getCodigo(); }
	Persona* getUsuarioAsociado() { return usuarioAsociado; }
	
	//new: obtener ide prestamo:
	string getIdPrestamo() { return idPrestamo; }
	
	
	Prestamo() : diasTranscurridos(0)// Constructor por defecto NEW: herencia para dias trasncurridos
	{ // Inicio del constructor
		idPrestamo = ""; // Inicializa ID
		activo = 0; // Inicia inactivo
		usuarioAsociado = NULL; // Puntero nulo inicialmente
		
		//new: para simulacion de dias trasncurridos para gestion de sanciones
		diasTranscurridos = 0; 
		activo = 0;
	} // Fin del constructor
	
	//new: // Método para que el Bibliotecario "fuerce" el paso del tiempo
	void setDiasManual(int d) { diasTranscurridos = d; }
	
	//new: Metodo para simular que pasaron dias (util para la prueba)
	void setDiasTranscurridos(int d) { diasTranscurridos = d; }
	int getDiasPactados() { return diasPactados; }
	int getDiasTranscurridos() { return diasTranscurridos; }
	
	//mew: metodo para dias pactados de renovacion de prestamo:
	void setDiasPactados(int d) { diasPactados = d; }
	
	// Metodo para crear la COMPOSICION real
	void crearPrestamo(string id, Libro& lib, Persona* user, int dias)//Libro& recibe por referencia para que pueda bajar el stock 
	{ // Recibimos el libro por referencia (&) para modificar su stock real
		if (lib.getStockDisponible() > 0) 
		{
			idPrestamo = id;
			libroAsociado = lib; // Se guarda la copia del libro en el registro
			usuarioAsociado = user;
			diasPactados = dias;
			activo = 1;
			
			// ACTUALIZACIÓN DINÁMICA:
			lib.registrarSalida(); // Esto descuenta 1 del stock disponible en el catálogo
			cout << "\n[SISTEMA] Prestamo exitoso. ID: " << idPrestamo << endl;
		}
		else 
		{
			cout << "\n[ERROR] No hay ejemplares disponibles de este libro." << endl;
		}
	}
	
	void mostrarEstadoPrestamo() // Visualizacion de la transaccion activa
	{ // Inicio del metodo
		if (activo == 1) // Solo si el prestamo no ha cerrado
		{ // Inicio del if
			cout << "PRESTAMO ID: " << idPrestamo << " | Usuario: "; // Cabecera
			usuarioAsociado->mostrarInfo(); // Polimorfismo: Muestra info de quien lo tiene
			cout << "Detalle del Recurso: "; // Subcabecera
			libroAsociado.mostrarDetalles(); // Muestra el libro que "posee" el prestamo
		} // Fin del if
	} // Fin del metodo
	
	//new: nuevo metodo que finaliza el prestamo
	void finalizarPrestamo(Libro& libroOriginal) {
		if (activo == 1) {
			activo = 0; // El prestamo ya no cuenta para auditoria
			libroOriginal.registrarRetorno(); // Incrementa el stock disponible
			cout << "[SISTEMA] Devolucion procesada. El stock ha sido actualizado." << endl;
		}
	}
}; // Fin de la clase Prestamo


// =========================================================
// BLOQUE D: DEPENDENCIA, LÓGICA DE MULTAS E INTEGRACIÓN FINAL
// =========================================================

// ---------------------------------------------------------
// 4.1. CLASE: MULTA (RELACIÓN DE DEPENDENCIA CON PRESTAMO)
// ---------------------------------------------------------

class Multa // La multa depende de los datos de un prestamo vencido
{ // Inicio de la clase Multa
private: // Atributos de sancion
	double valorTotal; // Monto economico de la deuda
	int diasMora; // Cantidad de dias de retraso
	int pagada; // 1 para Si, 0 para No
public: // Interfaz de gestion de sanciones
	Multa() // Constructor por defecto
	{ // Inicio del constructor
		valorTotal = 0.0; // Inicia sin deuda
		diasMora = 0; // Inicia sin retraso
		pagada = 1; // Se asume "limpio" hasta que se genere una mora
	} // Fin del constructor
	
	// Metodo que demuestra la DEPENDENCIA: Recibe un objeto Prestamo por referencia
	void generarSancion(int diasRetraso) 
	{ // Inicio del metodo
		if (diasRetraso > 0) // Solo si hay dias de mora reales
		{ // Inicio del if
			diasMora = diasRetraso; // Asigna los dias
			valorTotal = diasMora * 5000.0; // Tarifa de 5000 COP por dia
			pagada = 0; // Se marca como deuda pendiente (booleano o int)
			
			cout << "\n-----------------------------------------------" << endl;
			cout << "           NOTIFICACIoN DE SANCIN              " << endl;
			cout << "-----------------------------------------------" << endl;
			cout << " [+] Dias de retraso acumulados: " << diasMora << endl;
			cout << " [+] Valor por dia: $5000 COP" << endl;
			cout << " [+] TOTAL DEUDA: $" << valorTotal << " COP" << endl;
			cout << " [+] ESTADO: CUENTA BLOQUEADA (Mora Activa)" << endl;
			cout << "-----------------------------------------------" << endl;
			
			// Nota: El bloqueo fisico del objeto Persona se hace en SistemaBiblioteca
			// mediante el puntero al usuario, como lo pusimos en gestionarSanciones.
		} // Fin del if
	} // Fin del metodo
	
	int estaPazYSalvo() { return pagada; } // Getter de estado de cuenta
	
	void registrarPago() // Proceso de rehabilitacion del usuario
	{ // Inicio del metodo
		pagada = 1; // Cambia estado a pagado
		valorTotal = 0.0; // Limpia la deuda
		cout << "Pago procesado satisfactoriamente. Usuario rehabilitado." << endl; // Aviso
	} // Fin del metodo
}; // Fin de la clase Multa

// ---------------------------------------------------------
// 4.2. CLASE INTEGRADORA: BIBLIOTECA (EL SISTEMA)
// ---------------------------------------------------------

// =========================================================
// SISTEMA CON FLUJO DE SOLICITUDES Y APROBACIÓN DE LIBROS
// =========================================================

class SistemaBiblioteca 
{
private:
	// Contenedores de Actores
	Caja<Bibliotecario> staff;
	Caja<EstudianteInterno> alumnosInternos;
	Caja<EstudianteIntercambio> alumnosExternos;
	Caja<PersonalGeneral> docentes;
	Caja<PersonalGeneral> administrativos;
	Caja<PersonalGeneral> externos;
	
	// Contenedores de Libros
	Catalogo miCatalogo; // Libros aprobados y oficiales
	Caja<Libro> solicitudesPendientes; // Libros en espera de aprobación
	
	//new: caja prestamo para almacenar los tramites de prestamo
	Caja<Prestamo> registroPrestamos;
	
	Persona* usuarioActivo;
	int rolActivo; 
	
	// --- LÓGICA DE SOLICITUDES (NUEVA) ---
	
	//NUEVA 2.0: Renovacion de funcion ejecutarPrestamo con motor de busqueda implementado
	void ejecutarPrestamo() {
		Prestamo* listaP = registroPrestamos.obtenerElementos();
		bool bloqueoPorMora = false;
		int tramitesActivosContados = 0;
		string ultimoIdContado = "";
		
		for (int i = 0; i < registroPrestamos.getCantidad(); i++) {
			// Solo evaluamos préstamos del usuario que NO han sido cerrados totalmente
			if (listaP[i].getUsuarioAsociado() == usuarioActivo && listaP[i].isActivo()) {
				
				// Contamos trámites únicos
				if (listaP[i].getIdPrestamo() != ultimoIdContado) {
					tramitesActivosContados++;
					ultimoIdContado = listaP[i].getIdPrestamo();
				}
				
				// EVALUACIÓN DE MORA REAL:
				// Si el libro está activo y ya pasó el tiempo, activamos bloqueo.
				if (listaP[i].getDiasTranscurridos() > listaP[i].getDiasPactados()) {
					bloqueoPorMora = true;
				}
			}
		}
		
		// Forzamos el estado en el objeto usuario para que persista en la sesión
		usuarioActivo->setEstadoMora(bloqueoPorMora);
		
		if (bloqueoPorMora) {
			cout << "\n[SISTEMA - BLOQUEO CRITICO]" << endl;
			cout << "Usted tiene libros VENCIDOS en uno o mas tramites." << endl;
			cout << "Hasta que no devuelva la TOTALIDAD de los libros de los tramites vencidos," << endl;
			cout << "no podra realizar nuevas solicitudes." << endl;
			return;
		}
		
		if (tramitesActivosContados >= ContadorGlobal::getLimitePrestamos()) {
			cout << "\n[BLOQUEO] Limite de tramites simultaneos alcanzado (" << ContadorGlobal::getLimitePrestamos() << ")." << endl;
			return;
		}
		
		// 2. INICIO DEL TRÁMITE MULTILIBRO
		cout << "\n--- MODULO DE TRAMITE DE PRESTAMO (V 2.0) ---" << endl;
		cout << "Cuantos libros desea solicitar en este tramite? (Max: " << ContadorGlobal::getLimiteLibros() << "): ";
		int totalAPedir = validarEntero();
		
		if (totalAPedir <= 0 || totalAPedir > ContadorGlobal::getLimiteLibros()) {
			cout << "[ERROR] Cantidad no permitida." << endl;
			return;
		}
		
		// Arreglo temporal para gestionar la selección antes de guardar
		Libro* seleccionados[10]; // Soportamos hasta 10 por trámite
		int contadorSeleccion = 0;
		
		while (contadorSeleccion < totalAPedir) {
			cout << "\n>>> Seleccionando libro " << (contadorSeleccion + 1) << " de " << totalAPedir << endl;
			cout << "Busqueda multicriterio (Facultad, Area, Autor o Titulo). \nEscriba su busqueda o 'ver' para todo: ";
			string busq;
			cin >> ws; getline(cin, busq);
			if (busq == "ver") busq = "";
			
			// Llamamos al motor dinámico que creamos en el paso anterior
			miCatalogo.mostrarJerarquiaFiltrada(busq);
			
			//nuevo 2.0: verificacion interna individual: no se puede solicitar el mismo libro mas de 1 vez en un proceso de tramite de prestamo
			cout << "Ingrese el CODIGO (ISBN) exacto del libro deseado: ";
			string isbn;
			cin >> isbn;
			
			// --- CANDADO 1: ¿YA ESTÁ EN EL CARRITO ACTUAL? (Nueva Mejora) ---
			bool yaEnCarrito = false;
			for (int j = 0; j < contadorSeleccion; j++) {
				if (seleccionados[j]->getCodigo() == isbn) {
					yaEnCarrito = true;
					break;
				}
			}
			
			if (yaEnCarrito) {
				cout << "[ERROR] Ya tienes este libro en tu lista de seleccion actual. No puedes repetir ejemplares." << endl;
				continue; // Regresa al inicio del bucle para pedir otro
			}
			
			// --- CANDADO 2: ¿ESTÁ PRESTADO EN OTRO TRÁMITE GLOBAL? (Validación Existente) ---
			bool libroYaPrestado = false;
			for (int k = 0; k < registroPrestamos.getCantidad(); k++) {
				if (registroPrestamos.obtenerElementos()[k].isActivo() && 
													   registroPrestamos.obtenerElementos()[k].getCodigoLibroAsociado() == isbn) {
					libroYaPrestado = true;
					break;
				}
			}
			
			if (libroYaPrestado) {
				cout << "[ERROR] Este ejemplar ya esta prestado a otro usuario en el sistema." << endl;
				continue;
			}
			
			Libro* L = miCatalogo.buscarLibroPorCodigo(isbn);
			if (L != nullptr && L->getStockDisponible() > 0) {
				seleccionados[contadorSeleccion] = L;
				contadorSeleccion++;
				cout << "[AGREGADO EXITOSAMENTE]" << endl;
			} else {
				cout << "[ERROR] Libro no encontrado o sin stock disponible." << endl;
			}
		}
		
		// 3. MÓDULO DE REVISIÓN Y CONFIRMACIÓN FINAL
		bool procesoFinalizado = false;
		while (!procesoFinalizado) {
			cout << "\n--- RESUMEN DE SELECCION PARA " << usuarioActivo->getNombre() << " ---" << endl;
			for (int i = 0; i < contadorSeleccion; i++) {
				cout << i + 1 << ". " << seleccionados[i]->getTitulo() << " (" << seleccionados[i]->getCodigo() << ")" << endl;
			}
			
			cout << "\n1. Confirmar prestamo de todos los libros" << endl;
			cout << "2. Eliminar un libro de la lista" << endl;
			cout << "3. Cancelar todo el tramite" << endl;
			cout << "Seleccione: ";
			int opc = validarEntero();
			
			if (opc == 1) { // Confirmar todo
				// Generamos UN SOLO ID para todo el grupo de libros
				string idUnicoParaTodoElTramite = "T" + to_string(registroPrestamos.getCantidad() + 1);
				
				for (int i = 0; i < contadorSeleccion; i++) {
					Prestamo nuevoP;
					// Todos los libros del 'carrito' reciben el mismo idUnicoParaTodoElTramite
					nuevoP.crearPrestamo(idUnicoParaTodoElTramite, *seleccionados[i], usuarioActivo, 8);
					registroPrestamos.guardar(nuevoP);
				}
				cout << "\n[SISTEMA] Tramite " << idUnicoParaTodoElTramite << " registrado con " << contadorSeleccion << " libros." << endl;
				procesoFinalizado = true;
			}
			else if (opc == 2) {
				if (contadorSeleccion == 0) {
					cout << "No hay libros para eliminar." << endl;
					continue;
				}
				cout << "Ingrese el numero del libro a quitar (1-" << contadorSeleccion << "): ";
				int pos = validarEntero();
				if (pos > 0 && pos <= contadorSeleccion) {
					// Desplazamos los elementos para "eliminar" del arreglo temporal
					for (int j = pos - 1; j < contadorSeleccion - 1; j++) {
						seleccionados[j] = seleccionados[j+1];
					}
					contadorSeleccion--;
					cout << "[SISTEMA] Libro removido de la lista temporal." << endl;
					if (contadorSeleccion == 0) return; // Salir si ya no quedan libros
				}
			} 
			else if (opc == 3) {
				cout << "[AVISO] Tramite cancelado. No se registro ningun prestamo." << endl;
				return;
			}
		}
	}	
	
	//NUEVO 2.0: METODO PARA MOSTRAR ESTADO DETALLADO DE TRAMITES
	void mostrarEstadoDeTramites(bool esBibliotecario = false) {
		cout << "\n============================================================" << endl;
		cout << "       INFORME DE TRAMITES DE PRESTAMOS - VERSION 2.0" << endl;
		cout << "============================================================" << endl;
		
		// Categorias para organizar el reporte
		string categorias[] = {"Estudiante Interno", "Estudiante Externo", "Docente"};
		Prestamo* listaP = registroPrestamos.obtenerElementos();
		int totalP = registroPrestamos.getCantidad();
		
		for (int c = 0; c < 3; c++) { // Recorremos las 3 categorías definidas
			string catActual = categorias[c];
			bool tituloCategoriaImpreso = false;
			string ultimoUsuarioProcesadoId = "";
			
			for (int i = 0; i < totalP; i++) {
				// Accedemos al puntero del usuario directamente desde el objeto Prestamo
				// Usamos -> para acceder a los metodos del usuario asociado
				
				// REGLA DE PRIVACIDAD: Si no es bibliotecario y el ID del prestamo no coincide con el activo
				if (!esBibliotecario && listaP[i].getUsuarioAsociado()->getIdentificacion() != usuarioActivo->getIdentificacion()) {
					continue;
				}
				
				// Filtrar por la categoría del bucle actual
				if (listaP[i].getUsuarioAsociado()->getTipoUsuario() != catActual) continue;
				
				// Evitar duplicados de usuario en el reporte usando su ID unico
				if (listaP[i].getUsuarioAsociado()->getIdentificacion() == ultimoUsuarioProcesadoId) continue;
				
				if (!tituloCategoriaImpreso) {
					cout << "\n>>> " << catActual << " <<<" << endl;
					tituloCategoriaImpreso = true;
				}
				
				// Imprimimos la cabecera del usuario
				cout << "\n- " << listaP[i].getUsuarioAsociado()->getNombre() 
					<< " | ID: " << listaP[i].getUsuarioAsociado()->getIdentificacion() 
					<< " | Info: " << listaP[i].getUsuarioAsociado()->getInformacionAdicional() << endl;
				
				// --- AGRUPACIÓN POR TRAMITES DEL USUARIO ESPECIFICO ---
				string idTramiteActual = "";
				for (int j = 0; j < totalP; j++) {
					// Verificamos si este prestamo pertenece al usuario de la cabecera
					if (listaP[j].getUsuarioAsociado()->getIdentificacion() == listaP[i].getUsuarioAsociado()->getIdentificacion()) {
						
						if (listaP[j].getIdPrestamo() != idTramiteActual) {
							idTramiteActual = listaP[j].getIdPrestamo();
							
							// Calculo de metadata del tramite
							int librosContados = 0;
							bool tienePendientes = false;
							for(int k=0; k<totalP; k++) {
								if(listaP[k].getIdPrestamo() == idTramiteActual) {
									librosContados++;
									if(listaP[k].isActivo()) tienePendientes = true;
								}
							}
							
							cout << "\n    * PRESTAMO ID: " << idTramiteActual << endl;
							cout << "    * CANTIDAD DE LIBROS: " << librosContados << endl;
							
							// Detalle de cada libro
							for(int k=0; k<totalP; k++) {
								if(listaP[k].getIdPrestamo() == idTramiteActual) {
									Libro* L = miCatalogo.buscarLibroPorCodigo(listaP[k].getCodigoLibroAsociado());
									cout << "      - [" << listaP[k].getCodigoLibroAsociado() << "] " 
										<< (L ? L->getTitulo() : "Recurso no hallado")
										<< " | " << (listaP[k].isActivo() ? "(NO DEVUELTO)" : "(DEVUELTO)") << endl;
								}
							}
							cout << "    ESTADO TRAMITE: " << (tienePendientes ? "ACTIVO" : "INACTIVO") << endl;
						}
					}
				}
				ultimoUsuarioProcesadoId = listaP[i].getUsuarioAsociado()->getIdentificacion();
			}
		}
		cout << "\n============================================================\n" << endl;
	}
	
	//NUEVA FUNCION PARA VERSION 2.0: opciond de submenu para Configuracion de parametros de tramites de prestamo
	void configurarTramites() {
		// Verificación de seguridad extra
		if (rolActivo != 1) { 
			cout << "[ACCESO DENEGADO] Solo el Bibliotecario puede configurar parametros." << endl;
			return;
		}
		
		cout << "\n--- PANEL DE CONFIGURACION DE TRAMITES (V 2.0) ---" << endl;
		
		cout << "1. Libros maximos por tramite (Actual: " << ContadorGlobal::getLimiteLibros() << "): ";
		int limL = validarEntero();
		ContadorGlobal::setLimiteLibros(limL);
		
		cout << "2. Prestamos maximos por Estudiante (Actual: " << ContadorGlobal::getLimitePrestamos() << "): ";
		int limP = validarEntero();
		ContadorGlobal::setLimitePrestamos(limP);
		
		cout << "\n[SISTEMA] Configuracion guardada exitosamente." << endl;
	}
	
	//new: metodo para renovar prestamo:
	void renovarPrestamo() {
		cout << "\n--- MODULO DE RENOVACION 2.0 ---" << endl;
		cout << "Ingrese el ISBN del libro a renovar: ";
		string cod;
		cin >> ws; getline(cin, cod);
		
		bool encontrado = false;
		Prestamo* listaP = registroPrestamos.obtenerElementos();
		
		for (int i = 0; i < registroPrestamos.getCantidad(); i++) {
			if (listaP[i].isActivo() && 
				listaP[i].getUsuarioAsociado() == usuarioActivo &&
				listaP[i].getCodigoLibroAsociado() == cod) 
			{
				encontrado = true;
				
				// --- VALIDACION CRITICA 2.0 ---
				// Solo se puede renovar si NO se ha pasado de los días pactados
				if (listaP[i].getDiasTranscurridos() > listaP[i].getDiasPactados()) {
					cout << "[RENOVACION DENEGADA] El plazo ya vencio (" 
						<< listaP[i].getDiasTranscurridos() << " dias de " 
						<< listaP[i].getDiasPactados() << " pactados)." << endl;
					cout << "Debe devolver el recurso y pagar la sancion correspondiente." << endl;
					
					// Aprovechamos para marcar la mora en el usuario
					usuarioActivo->setEstadoMora(true);
				} else {
					// Si está dentro del plazo, permitimos la renovación (ej: +7 días)
					int nuevosDias = listaP[i].getDiasPactados() + 7;
					listaP[i].setDiasPactados(nuevosDias);
					cout << "[OK] Renovacion exitosa. Nuevo plazo total: " << nuevosDias << " dias." << endl;
				}
				break;
			}
		}
		if (!encontrado) cout << "[ERROR] No se hallo un prestamo activo de este recurso." << endl;
	}
	
	//new: INTERACCIÓN/PROCESO PRINCIPAL 2: DEVOLUCIÓN DE PRESTAMO
	void realizarDevolucion() {
		cout << "\n--- MODULO DE DEVOLUCION DE RECURSOS ---" << endl;
		cout << "Ingrese el Codigo (ISBN) del libro a devolver: ";
		string cod;
		cin >> ws; getline(cin, cod);
		
		Prestamo* listaP = registroPrestamos.obtenerElementos();
		int totalP = registroPrestamos.getCantidad();
		bool encontrado = false;
		
		for (int i = 0; i < totalP; i++) {
			// Buscamos un prestamo que: esté activo, sea del usuario logueado y coincida con el ISBN
			if (listaP[i].isActivo() && 
				listaP[i].getUsuarioAsociado()->getIdentificacion() == usuarioActivo->getIdentificacion() &&
				listaP[i].getCodigoLibroAsociado() == cod) 
			{
				// Buscamos el libro real en el catalogo para devolverle su stock
				Libro* librosCata = miCatalogo.getColeccion().obtenerElementos();
				for (int j = 0; j < miCatalogo.getColeccion().getCantidad(); j++) {
					if (librosCata[j].getCodigo() == cod) {
						listaP[i].finalizarPrestamo(librosCata[j]);
						encontrado = true;
						break;
					}
				}
			}
		}
		
		if (!encontrado) {
			cout << "[ERROR] No se encontro un prestamo activo de este libro para su usuario." << endl;
		}
	}
	
	//new: metodo para mostrar registros de usuarios:
	void mostrarRegistrosUsuarios() {
		cout << "\n=================================================" << endl;
		cout << "       REGISTRO GLOBAL DE USUARIOS SISTEMA       " << endl;
		cout << "=================================================" << endl;
		
		// 1. Mostrar Bibliotecarios
		cout << "\n[1] PERSONAL DE BIBLIOTECA (STAFF):" << endl;
		if (staff.getCantidad() == 0) cout << "    No hay personal registrado." << endl;
		for (int i = 0; i < staff.getCantidad(); i++) {
			cout << "    " << i + 1 << ". "; staff.obtenerElementos()[i].mostrarInfo();
		}
		
		// 2. Mostrar Estudiantes Internos
		cout << "\n[2] ESTUDIANTES INTERNOS:" << endl;
		if (alumnosInternos.getCantidad() == 0) cout << "    No hay estudiantes internos." << endl;
		for (int i = 0; i < alumnosInternos.getCantidad(); i++) {
			cout << "    " << i + 1 << ". "; alumnosInternos.obtenerElementos()[i].mostrarInfo();
		}
		
		// 3. Mostrar Estudiantes de Intercambio
		cout << "\n[3] ESTUDIANTES DE INTERCAMBIO:" << endl;
		if (alumnosExternos.getCantidad() == 0) cout << "    No hay estudiantes de intercambio." << endl;
		for (int i = 0; i < alumnosExternos.getCantidad(); i++) {
			cout << "    " << i + 1 << ". "; alumnosExternos.obtenerElementos()[i].mostrarInfo();
		}
		
		// 4. Mostrar Docentes
		cout << "\n[4] DOCENTES:" << endl;
		if (docentes.getCantidad() == 0) cout << "    No hay docentes registrados." << endl;
		for (int i = 0; i < docentes.getCantidad(); i++) {
			cout << "    " << i + 1 << ". "; docentes.obtenerElementos()[i].mostrarInfo();
		}
		
		// 5. Mostrar Administrativos
		cout << "\n[5] ADMINISTRATIVOS:" << endl;
		if (administrativos.getCantidad() == 0) cout << "    No hay administrativos registrados." << endl;
		for (int i = 0; i < administrativos.getCantidad(); i++) {
			cout << "    " << i + 1 << ". "; administrativos.obtenerElementos()[i].mostrarInfo();
		}
		
		// 6. Mostrar Externos
		cout << "\n[6] PERSONAL EXTERNO:" << endl;
		if (externos.getCantidad() == 0) cout << "    No hay personal externo." << endl;
		for (int i = 0; i < externos.getCantidad(); i++) {
			cout << "    " << i + 1 << ". "; externos.obtenerElementos()[i].mostrarInfo();
		}
		
		cout << "\n-------------------------------------------------" << endl;
		cout << "TOTAL PERSONAS EN SISTEMA: " << ContadorGlobal::getPersonasRegistradas() << endl;
		cout << "=================================================" << endl;
	}
	
	//new: funcin para mostrar quien tiene un libro especifico:
	void mostrarUsuariosConLibro(string codigoLibro) 
	{
		int encontrados = 0;
		Prestamo* listaP = registroPrestamos.obtenerElementos();
		int totalP = registroPrestamos.getCantidad();
		
		for (int i = 0; i < totalP; i = i + 1) 
		{
			// Solo verificamos préstamos activos que coincidan con el código del libro
			// Nota: Para esto, necesitamos que la clase Prestamo tenga un getter del código del libro
			if (listaP[i].isActivo() && listaP[i].getCodigoLibroAsociado() == codigoLibro) 
			{
				if (encontrados == 0) cout << "    -> Usuarios con este ejemplar: " << endl;
				cout << "       * "; 
				listaP[i].getUsuarioAsociado()->mostrarInfo(); // Polimorfismo en acción
				encontrados = encontrados + 1;
			}
		}
		if (encontrados == 0) cout << "    -> Sin prestamos activos actualmente." << endl;
	}
	
	void procesarSolicitudes() // Solo accesible para Bibliotecario
	{ // Inicio del metodo
		if (solicitudesPendientes.getCantidad() == 0) {
			cout << "\nNo hay solicitudes de registro pendientes." << endl;
			return;
		}
		
		cout << "\n--- BANDEJA DE ENTRADA: SOLICITUDES DE LIBROS ---" << endl;
		for (int i = 0; i < solicitudesPendientes.getCantidad(); i = i + 1)
		{ // Inicio revision
			cout << "\nSolicitud #" << i + 1 << ":" << endl;
			solicitudesPendientes.obtenerElementos()[i].mostrarDetalles();
			
			cout << "¿Desea aprobar este registro? (1: Si / 0: No): ";
			int decision = validarEntero();
			
			if (decision == 1) {
				cout << "Asigne la cantidad de ejemplares para el inventario: ";
				int stock = validarEntero();
				solicitudesPendientes.obtenerElementos()[i].setStockInicial(stock);
				
				miCatalogo.agregarAlCatalogo(solicitudesPendientes.obtenerElementos()[i]);
				ContadorGlobal::incrementarLibros();
				cout << "ESTADO: Aceptada con " << stock << " unidades." << endl;
			} else {
				cout << "ESTADO: Solicitud RECHAZADA por cuestiones internas del sistema." << endl;
			}
		}
		// Nota: En una fase posterior podriamos implementar la limpieza de la caja de solicitudes
	} // Fin del metodo
	
	// NEW: METODO PARA GESTION DE SANCIONES CON ACTUALIZACIÓN DE ESTADO
	void gestionarSanciones() {
		cout << "\n--- MODULO DE GESTION DE SANCIONES ---" << endl;
		cout << "1. Ver informe de deudores (Actualiza bloqueos)" << endl;
		cout << "2. Simular dias de mora (Simulacion Academica)" << endl;
		
		//new: opcion para anular mora
		cout << "3. Procesar pago / Anular Mora (Limpiar usuario)" << endl;
		
		cout << "Seleccione: ";
		int subOp = validarEntero();
		
		if (subOp == 2) { // SIMULACIÓN DE DÍAS (ACTUALIZADO PARA TRÁMITES MULTILIBRO)
			cout << "Ingrese el ID del Tramite (ej: T1): ";
			string idBusq; 
			cin >> ws; getline(cin, idBusq);
			
			cout << "Ingrese cuantos dias han pasado realmente: ";
			int d = validarEntero();
			
			bool encontradoP = false;
			Prestamo* listaOriginal = registroPrestamos.obtenerElementos(); // Acceso al puntero original
			int total = registroPrestamos.getCantidad();
			
			for (int i = 0; i < total; i++) {
				// Buscamos TODOS los registros que coincidan con el ID del trámite
				if (listaOriginal[i].getIdPrestamo() == idBusq) {
					// Usamos setDiasManual o setDiasTranscurridos (asegúrate que el nombre coincida con tu clase Prestamo)
					listaOriginal[i].setDiasManual(d); 
					encontradoP = true;
					// IMPORTANTE: NO ponemos 'break' aquí, para que actualice todos los libros del trámite T1
				}
			}
			
			if (encontradoP) {
				cout << "\n[SIMULACION] Dias actualizados correctamente para TODOS los libros del tramite " << idBusq << "." << endl;
				cout << "[SISTEMA] El bloqueo se hara efectivo cuando el usuario intente un nuevo tramite." << endl;
			} else {
				cout << "[ERROR] No se encontro el ID de tramite: " << idBusq << endl;
			}
		}
		else if (subOp == 3) { // MODIFICADO: Gestión de subsanación
			cout << "\n--- LISTADO GENERAL DE DEUDAS PENDIENTES ---" << endl;
			Prestamo* lista = registroPrestamos.obtenerElementos();
			bool deudasCargadas = false;
			
			// Mostramos todas las deudas del sistema para que el Bibliotecario elija
			for (int i = 0; i < registroPrestamos.getCantidad(); i++) {
				if (lista[i].getUsuarioAsociado()->getTieneMora()) {
					cout << "ID Prestamo: " << lista[i].getIdPrestamo() 
						<< " | Usuario: " << lista[i].getUsuarioAsociado()->getNombre()
						<< " | Estado Libro: " << (lista[i].isActivo() ? "NO DEVUELTO" : "DEVUELTO") << endl;
					deudasCargadas = true;
				}
			}
			
			if (!deudasCargadas) {
				cout << "[OK] No hay usuarios con mora pendientes de pago." << endl;
				return; 
			}
			
			cout << "\nIngrese el ID del Prestamo a subsanar: ";
			string idBusq;
			cin >> ws; getline(cin, idBusq);
			
			bool encontradoP = false;
			for (int i = 0; i < registroPrestamos.getCantidad(); i++) {
				if (lista[i].getIdPrestamo() == idBusq) {
					encontradoP = true;
					
					// --- INICIO DE LA REGLA DE NEGOCIO ---
					// REGLA DE ORO: SÓLO SI YA DEVOLVIÓ EL LIBRO
					// Verificamos si el libro aún está en manos del usuario
					if (lista[i].isActivo()) { 
						// Si isActivo es true, significa que el libro NO ha pasado por la Opción 2 (Devolución)
						cout << "\n[!] ERROR DE PROCEDIMIENTO:" << endl;
						cout << "El recurso (" << lista[i].getCodigoLibroAsociado() << ") aun no ha sido devuelto." << endl;
						cout << "REQUISITO: El usuario debe entregar el libro fisicamente antes de sanear la mora." << endl;
					} 
					else {
						// Si llegamos aquí, es porque isActivo es false (El libro ya entró a la biblioteca)
						cout << "\n[OK] Recurso verificado en estanteria." << endl;
						cout << "Usuario: " << lista[i].getUsuarioAsociado()->getNombre();
						cout << "\n¿Aprobar subsanacion de sancion? (1: Si / 2: No): ";
						int confirm; cin >> confirm;
						
						if (confirm == 1) {
							lista[i].getUsuarioAsociado()->setEstadoMora(false);
							cout << "[SISTEMA] Mora eliminada. El usuario ya no tiene restricciones." << endl;
						} else {
							cout << "[AVISO] Solicitud rechazada por el bibliotecario." << endl;
						}
					}
					// --- FIN DE LA REGLA DE NEGOCIO ---
					
					break;
				}
			}
			if (!encontradoP) cout << "[ERROR] El ID " << idBusq << " no existe en el registro." << endl;
		}
		else { // Opción 1: Ver informe (se mantiene igual pero corregí el flujo de los if)
			Prestamo* lista = registroPrestamos.obtenerElementos();
			bool hayDeudores = false;
			
			for (int i = 0; i < registroPrestamos.getCantidad(); i++) {
				if (lista[i].isActivo() && lista[i].getDiasTranscurridos() > lista[i].getDiasPactados()) {
					hayDeudores = true;
					int mora = lista[i].getDiasTranscurridos() - lista[i].getDiasPactados();
					cout << "\n[!] USUARIO EN MORA DETECTADO:" << endl;
					lista[i].getUsuarioAsociado()->setEstadoMora(true); 
					lista[i].getUsuarioAsociado()->mostrarInfo();
					
					Multa m;
					m.generarSancion(mora);
					cout << "---------------------------------------" << endl;
				}
			}
			
			if (!hayDeudores) cout << "\n[OK] No se registran usuarios con mora en el sistema." << endl;
			else cout << "\n[AVISO] Los usuarios listados han sido bloqueados." << endl;
		}
	}
	
	//new: metodo para anular sancion:
	void solicitarAnulacionSancion() {
		if (!usuarioActivo->getTieneMora()) {
			cout << "\n[INFO] Usted no registra sanciones activas actualmente." << endl;
			return;
		}
		
		cout << "\n--- SOLICITUD DE ANULACION DE SANCION ---" << endl;
		cout << "Usted tiene una multa pendiente. ¿Desea enviar una solicitud de revision al Bibliotecario?" << endl;
		cout << "1. Si, enviar solicitud\n2. Cancelar" << endl;
		int opt = validarEntero();
		
		if (opt == 1) {
			// En un sistema real, esto se guardaria en una caja de "Solicitudes de Pago"
			// Para esta etapa, simularemos que el Bibliotecario recibe la notificacion.
			cout << "[OK] Solicitud enviada. Acerquese a la ventanilla para formalizar el pago." << endl;
		}
	}
	
	//desde aqui menu
	//METODO DE INICIO DE SESION
	int iniciarSesion() 
	{
		cout << "\n--- INGRESO AL SISTEMA ---" << endl;
		cout << "Seleccione su tipo de usuario:" << endl;
		cout << "1. Bibliotecario\n2. Est. Interno\n3. Est. Intercambio\n4. Docente\n5. Administrativo\n6. Externo" << endl;
		cout << "Seleccione: ";
		int tipo = validarEntero();
		
		cout << "Digite su Numero de Identificacion: ";
		string id;
		cin >> ws; getline(cin, id);
		
		bool encontrado = false;
		
		// Busqueda segmentada por caja
		switch(tipo) {
		case 1: // Bibliotecario
			for(int i=0; i<staff.getCantidad(); i++) {
				if(staff.obtenerElementos()[i].getIdentificacion() == id) {
					usuarioActivo = &staff.obtenerElementos()[i];
					rolActivo = 1; encontrado = true; break;
				}
			} break;
		case 2: // Est. Interno
			for(int i=0; i<alumnosInternos.getCantidad(); i++) {
				if(alumnosInternos.obtenerElementos()[i].getIdentificacion() == id) {
					usuarioActivo = &alumnosInternos.obtenerElementos()[i];
					rolActivo = 0; encontrado = true; break;
				}
			} break;
		case 3: // Est. Intercambio
			for(int i=0; i<alumnosExternos.getCantidad(); i++) {
				if(alumnosExternos.obtenerElementos()[i].getIdentificacion() == id) {
					usuarioActivo = &alumnosExternos.obtenerElementos()[i];
					rolActivo = 0; encontrado = true; break;
				}
			} break;
		case 4: // Docente
			for(int i=0; i<docentes.getCantidad(); i++) {
				if(docentes.obtenerElementos()[i].getIdentificacion() == id) {
					usuarioActivo = &docentes.obtenerElementos()[i];
					rolActivo = 0; encontrado = true; break;
				}
			} break;
		case 5: // Administrativo
			for(int i=0; i<administrativos.getCantidad(); i++) {
				if(administrativos.obtenerElementos()[i].getIdentificacion() == id) {
					usuarioActivo = &administrativos.obtenerElementos()[i];
					rolActivo = 0; encontrado = true; break;
				}
			} break;
		case 6: // Externo
			for(int i=0; i<externos.getCantidad(); i++) {
				if(externos.obtenerElementos()[i].getIdentificacion() == id) {
					usuarioActivo = &externos.obtenerElementos()[i];
					rolActivo = 0; encontrado = true; break;
				}
			} break;
		default:
			cout << "Tipo de usuario no valido." << endl;
			return 0;
		}
		
		if(encontrado) {
			cout << "\n[OK] Acceso concedido." << endl;
			return 1;
		} else {
			cout << "\n[ERROR] Credenciales no encontradas en la categoria seleccionada." << endl;
			return 0;
		}
	}
	
	// Nuevo método para mostrar el inventario con jerarquía 2.0 y trazabilidad
	void mostrarInventarioDetallado() 
	{
		if (miCatalogo.getColeccion().getCantidad() == 0) {
			cout << "\n[AVISO] El inventario fisico esta vacio." << endl;
			return;
		}
		
		cout << "\n--- AUDITORIA DE INVENTARIO Y TRAZABILIDAD (V 2.0) ---" << endl;
		cout << "Jerarquia: Facultad > Area > Autor > Titulo" << endl;
		
		// 1. Catálogo organizado jerárquicamente
		miCatalogo.mostrarJerarquiaFiltrada(""); 
		
		// 2. NUEVA TRAZABILIDAD AGRUPADA POR TRÁMITE
		cout << "\n--- REPORTE DE TRAMITES Y PRESTAMOS ACTIVOS ---" << endl;
		bool hayPrestamos = false;
		Prestamo* listaP = registroPrestamos.obtenerElementos();
		string idActual = ""; // Variable de control para detectar cambio de trámite
		
		for (int j = 0; j < registroPrestamos.getCantidad(); j++) 
		{
			// Solo procesamos lo que no ha sido devuelto
			if (listaP[j].isActivo()) 
			{
				hayPrestamos = true;
				
				// Si el ID de préstamo es diferente al anterior, es un nuevo Trámite (grupo de libros)
				if (listaP[j].getIdPrestamo() != idActual) 
				{
					idActual = listaP[j].getIdPrestamo();
					cout << "\n-------------------------------------------------" << endl;
					cout << "TRAMITE ID: " << idActual << endl;
					cout << "USUARIO: " << listaP[j].getUsuarioAsociado()->getNombre() 
						<< " [ID: " << listaP[j].getUsuarioAsociado()->getIdentificacion() << "]" << endl;
					cout << "ESTADO PLAZO: " << (listaP[j].getDiasTranscurridos() > listaP[j].getDiasPactados() ? "!!! EN MORA !!!" : "AL DIA") << endl;
					cout << "LIBROS PENDIENTES EN ESTE TRAMITE:" << endl;
				}
				
				// Buscamos el título del libro para que el reporte sea legible
				Libro* L = miCatalogo.buscarLibroPorCodigo(listaP[j].getCodigoLibroAsociado());
				string titulo = (L != nullptr) ? L->getTitulo() : "Titulo no encontrado";
				
				cout << "   > [" << listaP[j].getCodigoLibroAsociado() << "] " << titulo << endl;
			}
		}
		
		if (!hayPrestamos) {
			cout << "\n[OK] No hay libros circulando. Todo el stock esta en estanteria." << endl;
		}
		cout << "\n-------------------------------------------------------------" << endl;
	}
	
		//nuevo 2.0, reorganizacion del menu de control total
	void panelDeControl() 
	{
		int opcion = -1;
		while (opcion != 0)
		{
			cout << "\n=================================================" << endl;
			cout << "             PANEL DE CONTROL UMNG               " << endl;
			cout << "=================================================" << endl;
			cout << "Usuario: "; usuarioActivo->mostrarInfo();
			cout << "Nivel de Acceso: " << (rolActivo == 1 ? "BIBLIOTECARIO" : "USUARIO") << endl;
			cout << "-------------------------------------------------" << endl;
			
			// --- SECCIÓN DE MENÚ DINÁMICO ---
			cout << "1. Tramites de Prestamos, Devoluciones y Estados" << endl; // Modulo unificado
			cout << "6. Busqueda Avanzada de Libros" << endl;
			
			if (rolActivo == 1) // OPCIONES EXCLUSIVAS BIBLIOTECARIO
			{
				cout << "3. Gestion de Sanciones y Pagos" << endl;
				cout << "4. Auditoria, Inventario y Estadisticas" << endl;
				cout << "7. Ver Registros de Usuarios" << endl;
				cout << "8. Registrar Nuevo Libro (Directo)" << endl;
				cout << "9. Revisar Solicitudes de Registro" << endl;
			} 
			else // OPCIONES EXCLUSIVAS USUARIOS ESTÁNDAR
			{
				cout << "8. Solicitar Registro de Nuevo Libro" << endl;
				cout << "10. Solicitar Anulacion de Sancion/Mora" << endl;
			}
			
			cout << "0. Cerrar Sesion" << endl;
			cout << "Seleccione: ";
			opcion = validarEntero();
			
			// --- LÓGICA DE PROCESAMIENTO ---
			
			if (opcion == 1) // SUBMENÚ UNIFICADO DE TRÁMITES
			{
				cout << "\n--- SUBMENU DE GESTION DE TRAMITES ---" << endl;
				cout << "1. Solicitar Nuevo Prestamo (Multilibro)" << endl;
				cout << "2. Realizar Devolucion de Recurso" << endl;
				cout << "3. Renovar Plazo de Prestamo" << endl;
				
				// Texto dinámico según el rol
				if (rolActivo == 1) 
					cout << "4. Revisar Estados de Tramites (GLOBAL - TODOS)" << endl;
				else 
					cout << "4. Revisar Mis Estados de Tramites (PERSONAL)" << endl;
				
				if (rolActivo == 1) cout << "5. Configurar Parametros del Sistema" << endl;
				
				cout << "0. Volver al Panel Principal" << endl;
				cout << "Seleccione: ";
				int subOp = validarEntero();
				
				if (subOp == 1) ejecutarPrestamo();
				else if (subOp == 2) realizarDevolucion();
				else if (subOp == 3) renovarPrestamo();
				else if (subOp == 4) {
					// Aquí aplicamos la lógica de privacidad:
					// Si es Bibliotecario (1) manda true, si es Usuario (0) manda false.
					mostrarEstadoDeTramites(rolActivo == 1); 
				}
				else if (subOp == 5 && rolActivo == 1) configurarTramites();
			}
			
			else if (opcion == 3 && rolActivo == 1) gestionarSanciones(); 
			
			else if (opcion == 4 && rolActivo == 1) 
			{
				ContadorGlobal::mostrarEstadisticas(); 
				mostrarInventarioDetallado();
			}
			
			else if (opcion == 6) // BÚSQUEDA AVANZADA (Misma presentación para todos)
			{
				cout << "\nDigite criterio (Facultad, Area, Autor, Titulo o ISBN): ";
				string busq;
				cin >> ws; getline(cin, busq);
				miCatalogo.buscarAvanzado(busq);
			}
			
			else if (opcion == 7 && rolActivo == 1) mostrarRegistrosUsuarios();
			
			else if (opcion == 8) // REGISTRO / SOLICITUD
			{
				Libro nuevo;
				nuevo.registrarLibro();
				if (rolActivo == 1) {
					cout << "Ingrese stock inicial: ";
					int q = validarEntero();
					nuevo.setStockInicial(q);
					miCatalogo.agregarAlCatalogo(nuevo);
					ContadorGlobal::incrementarLibros();
					cout << "[OK] Libro ingresado al catalogo directamente." << endl;
				} else {
					solicitudesPendientes.guardar(nuevo);
					ContadorGlobal::incrementarSolicitudes();
					cout << "[OK] Solicitud enviada para aprobacion del Bibliotecario." << endl;
				}
			}
			
			else if (opcion == 9 && rolActivo == 1) procesarSolicitudes();
			
			else if (opcion == 10 && rolActivo == 0) solicitarAnulacionSancion();
			
			else if (opcion != 0) {
				cout << "[ERROR] Opcion invalida o permisos insuficientes." << endl;
			}
			
		} // Fin del bucle
	} // Fin del metodo
	
public:
		void mostrarMenu() 
		{
			int opcion = -1;
			while (opcion != 0)
			{
				cout << "\n========================================" << endl;
				cout << "       SISTEMA BIBLIOTECARIO UMNG       " << endl;
				cout << "========================================" << endl;
				cout << "1. Iniciar Sesion" << endl;
				cout << "2. Registrar Persona (Modulo de Acceso)" << endl;
				cout << "0. Salir" << endl;
				cout << "Opcion: ";
				opcion = validarEntero();
				
				if (opcion == 1) 
				{ 
					if(iniciarSesion()) panelDeControl(); 
				}
				else if (opcion == 2) 
				{
					cout << "\n1.Bibliotecario, \n2.Estudiante.Interno, \n3.Estudiante.Intercambio, \n4.Docente, \n5.Administrativos, \n6.Externo: ";
					int t = validarEntero();
					if (t == 1) { Bibliotecario b; b.registrar(); staff.guardar(b); ContadorGlobal::incrementarPersonas(); }
					else if (t == 2) { EstudianteInterno e; e.registrar(); alumnosInternos.guardar(e); ContadorGlobal::incrementarPersonas();}
					else if (t == 3) { EstudianteIntercambio i; i.registrar(); alumnosExternos.guardar(i); ContadorGlobal::incrementarPersonas();}
					else if (t == 4) { PersonalGeneral d; d.registrar(4); docentes.guardar(d); ContadorGlobal::incrementarPersonas();}
					else if (t == 5) { PersonalGeneral a; a.registrar(5); administrativos.guardar(a); ContadorGlobal::incrementarPersonas();}
					else if (t == 6) { PersonalGeneral ex; ex.registrar(6); externos.guardar(ex); ContadorGlobal::incrementarPersonas();}
				}
			}
		}
};

// ---------------------------------------------------------
// 4.3. FUNCION PRINCIPAL: MAIN
// ---------------------------------------------------------

int main() // Punto de entrada oficial
{ // Inicio del main
	SistemaBiblioteca miBiblio; // Instancia el sistema completo
	miBiblio.mostrarMenu(); // Inicia la experiencia del usuario
	
	cout << "Programa finalizado. Gracias por usar BiblioTech." << endl;
	return 0; // Retorno de exito al sistema operativo
} // Fin del main
