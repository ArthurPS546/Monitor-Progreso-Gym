#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// 1. ESTRUCTURAS
typedef struct {
    int repeticiones;
    double pesoKg;
} Serie;

typedef struct {
    char nombre[50];
    int numSeries;
    Serie* series; // Apuntador para arreglo dinamico de series
} Ejercicio;

// 2. PROTOTIPOS DE FUNCIONES
int leerEnteroRango(char mensaje[], int min, int max);
double leerPesoPositivo(char mensaje[]);
void leerTexto(char mensaje[], char destino[], int tamano);
void pausar();

void formatearParaArchivo(char texto[]);
void formatearParaMostrar(char texto[]);
int sonIgualesSinMayusculas(char a[], char b[]);
void liberarRutina(Ejercicio* rutina, int cantidad);

void registrarSesion();
double calcularVolumen(Ejercicio* ej);
double calcular1RM(Ejercicio* ej);
void guardarEnArchivo(Ejercicio* rutina, int totalEjercicios, char fecha[]);
void verHistorial();
void predecirPR();
void reiniciarHistorial();

// 3. FUNCION PRINCIPAL
int main() {
    int opcion = -1;

    while (opcion != 0) {
        printf("\n====================================\n");
        printf("   MONITOR DE PROGRESO EN EL GYM    \n");
        printf("====================================\n");
        printf("1. Registrar entrenamiento\n");
        printf("2. Ver historial guardado\n");
        printf("3. Predecir proximo PR (Record)\n");
        printf("4. Reiniciar historial\n");
        printf("0. Salir\n");

        opcion = leerEnteroRango("Elige una opcion: ", 0, 4);

        if (opcion == 1) {
            registrarSesion();
        } 
        else if (opcion == 2) {
            verHistorial();
        } 
        else if (opcion == 3) {
            predecirPR();
        } 
        else if (opcion == 4) {
            reiniciarHistorial();
        } 
        else if (opcion == 0) {
            printf("\nSaliendo del programa. Buen entreno!\n");
        }
    }

    return 0;
}

// 4. FUNCIONES AUXILIARES DE ENTRADA Y FORMATO

int leerEnteroRango(char mensaje[], int min, int max) {
    int valor = 0;
    int leidos = 0;

    while (1) {
        printf("%s", mensaje);
        leidos = scanf("%d", &valor);
        while (getchar() != '\n'); // Limpia el Enter y cualquier letra sobrante

        if (leidos == 1 && valor >= min && valor <= max) {
            return valor;
        }
        printf("   [!] Opcion invalida. Ingresa un numero entre %d y %d.\n", min, max);
    }
}

double leerPesoPositivo(char mensaje[]) {
    double valor = 0.0;
    int leidos = 0;

    while (1) {
        printf("%s", mensaje);
        leidos = scanf("%lf", &valor);
        while (getchar() != '\n');

        if (leidos == 1 && valor > 0) {
            return valor;
        }
        printf("   [!] Peso invalido. Ingresa un numero mayor a 0.\n");
    }
}

void leerTexto(char mensaje[], char destino[], int tamano) {
    char formato[20];
    sprintf(formato, " %%%d[^\n]", tamano - 1); // Genera " %49[^\n]" para leer con espacios

    while (1) {
        printf("%s", mensaje);
        if (scanf(formato, destino) == 1) {
            while (getchar() != '\n');
            if (strlen(destino) > 0) {
                return;
            }
        } else {
            while (getchar() != '\n');
        }
        printf("   [!] El texto no puede estar vacio.\n");
    }
}

void pausar() {
    printf("\nPresiona Enter para volver al menu...");
    while (getchar() != '\n');
}

void formatearParaArchivo(char texto[]) {
    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] == ' ') {
            texto[i] = '_';
        }
    }
}

void formatearParaMostrar(char texto[]) {
    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] == '_') {
            texto[i] = ' ';
        }
    }
}

int sonIgualesSinMayusculas(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            return 0;
        }
        i++;
    }
    return (a[i] == '\0' && b[i] == '\0');
}

void liberarRutina(Ejercicio* rutina, int cantidad) {
    if (rutina != NULL) {
        for (int i = 0; i < cantidad; i++) {
            free(rutina[i].series);
            rutina[i].series = NULL;
        }
        free(rutina);
    }
}

// 5. FUNCIONES PRINCIPALES DEL SISTEMA

void registrarSesion() {
    printf("\n=========================================\n");
    printf("       REGISTRO DE NUEVA SESION          \n");
    printf("=========================================\n");

    int cantidadEjercicios = leerEnteroRango("Cuantos ejercicios hiciste hoy? (0 para volver al menu): ", 0, 30);
    if (cantidadEjercicios == 0) {
        return;
    }

    char fecha[20];
    leerTexto("Fecha (ej. 05/12/2026, o 0 para cancelar): ", fecha, 20);
    if (strcmp(fecha, "0") == 0) {
        return;
    }

    Ejercicio* rutina = (Ejercicio*)malloc(cantidadEjercicios * sizeof(Ejercicio));
    if (rutina == NULL) {
        printf("Error al asignar memoria.\n");
        return;
    }

    for (int i = 0; i < cantidadEjercicios; i++) {
        printf("\n-----------------------------------------\n");
        printf(" EJERCICIO %d DE %d\n", i + 1, cantidadEjercicios);
        printf("-----------------------------------------\n");
        printf("  [1] Press Banca        [4] Dominadas\n");
        printf("  [2] Sentadilla Libre   [5] Press Militar\n");
        printf("  [3] Peso Muerto        [6] Otro (escribir nombre)\n");
        printf("  [0] Cancelar registro y volver al menu\n");

        int opcionEj = leerEnteroRango("Opcion: ", 0, 6);
        if (opcionEj == 0) {
            liberarRutina(rutina, i);
            printf("\n[Registro cancelado]\n");
            return;
        }

        char nombreElegido[50];
        if (opcionEj == 1) strcpy(nombreElegido, "Press Banca");
        else if (opcionEj == 2) strcpy(nombreElegido, "Sentadilla Libre");
        else if (opcionEj == 3) strcpy(nombreElegido, "Peso Muerto");
        else if (opcionEj == 4) strcpy(nombreElegido, "Dominadas");
        else if (opcionEj == 5) strcpy(nombreElegido, "Press Militar");
        else {
            leerTexto("Escribe el nombre del ejercicio (o 0 para cancelar): ", nombreElegido, 50);
            if (strcmp(nombreElegido, "0") == 0) {
                liberarRutina(rutina, i);
                printf("\n[Registro cancelado]\n");
                return;
            }
        }

        strcpy(rutina[i].nombre, nombreElegido);
        formatearParaArchivo(rutina[i].nombre);

        char preguntaSeries[100];
        sprintf(preguntaSeries, "Cuantas series hiciste de %s? (0 para cancelar): ", nombreElegido);
        rutina[i].numSeries = leerEnteroRango(preguntaSeries, 0, 30);

        if (rutina[i].numSeries == 0) {
            liberarRutina(rutina, i);
            printf("\n[Registro cancelado]\n");
            return;
        }

        rutina[i].series = (Serie*)malloc(rutina[i].numSeries * sizeof(Serie));
        if (rutina[i].series == NULL) {
            printf("Error al asignar memoria para series.\n");
            liberarRutina(rutina, i);
            return;
        }

        printf("\nCaptura los datos de cada serie:\n");
        for (int j = 0; j < rutina[i].numSeries; j++) {
            printf("  -> Serie #%d\n", j + 1);
            rutina[i].series[j].pesoKg = leerPesoPositivo("     Peso (kg): ");
            rutina[i].series[j].repeticiones = leerEnteroRango("     Repeticiones: ", 1, 200);
        }
    }

    printf("\n=========================================\n");
    printf("      RESUMEN DE LA SESION (%s)\n", fecha);
    printf("=========================================\n");
    for (int i = 0; i < cantidadEjercicios; i++) {
        double vol = calcularVolumen(&rutina[i]);
        double rm = calcular1RM(&rutina[i]);

        char nombreMostrar[50];
        strcpy(nombreMostrar, rutina[i].nombre);
        formatearParaMostrar(nombreMostrar);

        printf("* %s\n", nombreMostrar);
        printf("  Volumen total: %.1f kg  |  1RM Estimado: %.1f kg\n", vol, rm);
    }

    guardarEnArchivo(rutina, cantidadEjercicios, fecha);
    liberarRutina(rutina, cantidadEjercicios);
    pausar();
}

double calcularVolumen(Ejercicio* ej) {
    double suma = 0.0;
    for (int i = 0; i < ej->numSeries; i++) {
        suma += (ej->series[i].pesoKg * ej->series[i].repeticiones);
    }
    return suma;
}

double calcular1RM(Ejercicio* ej) {
    double mayor = 0.0;
    for (int i = 0; i < ej->numSeries; i++) {
        double peso = ej->series[i].pesoKg;
        int reps = ej->series[i].repeticiones;
        double estimado = (reps == 1) ? peso : peso * (1.0 + (reps / 30.0));

        if (estimado > mayor) {
            mayor = estimado;
        }
    }
    return mayor;
}

void guardarEnArchivo(Ejercicio* rutina, int totalEjercicios, char fecha[]) {
    FILE* archivo = fopen("historial_gym.txt", "a");

    if (archivo != NULL) {
        char fechaSegura[20];
        strcpy(fechaSegura, fecha);
        formatearParaArchivo(fechaSegura);

        for (int i = 0; i < totalEjercicios; i++) {
            double vol = calcularVolumen(&rutina[i]);
            double rm = calcular1RM(&rutina[i]);

            fprintf(archivo, "%s %s %.2f %.2f\n", fechaSegura, rutina[i].nombre, vol, rm);
        }
        fclose(archivo);
        printf("\n[Guardado correctamente en historial_gym.txt]\n");
    } else {
        printf("\n[!] Error al abrir el archivo para guardar.\n");
    }
}

void verHistorial() {
    FILE* archivo = fopen("historial_gym.txt", "r");
    
    if (archivo == NULL) {
        printf("\n[!] Aun no hay entrenamientos guardados.\n");
        pausar();
        return;
    }

    char fecha[20], nombre[50];
    double vol, rm;
    int hayDatos = 0;
    int resultado = 0;

    printf("\n=========================================\n");
    printf("       HISTORIAL DE ENTRENAMIENTOS       \n");
    printf("=========================================\n");

    while ((resultado = fscanf(archivo, "%19s %49s %lf %lf", fecha, nombre, &vol, &rm)) != EOF) {
        if (resultado == 4) {
            formatearParaMostrar(fecha);
            formatearParaMostrar(nombre);
            printf("Fecha: %-10s | %-18s | Vol: %7.1f kg | 1RM: %5.1f kg\n", 
                   fecha, nombre, vol, rm);
            hayDatos = 1;
        } else {
            // Si hay una linea mal formada en el txt, salta hasta el siguiente renglon sin trabarse
            int c;
            while ((c = fgetc(archivo)) != '\n' && c != EOF);
        }
    }

    if (!hayDatos) {
        printf("El archivo esta vacio.\n");
    }

    fclose(archivo);
    pausar();
}

void predecirPR() {
    FILE* archivo = fopen("historial_gym.txt", "r");
    if (archivo == NULL) {
        printf("\n[!] No existe historial. Registra al menos 2 sesiones primero.\n");
        pausar();
        return;
    }
    fclose(archivo);

    printf("\n=========================================\n");
    printf("     SELECCIONA EJERCICIO A PREDECIR     \n");
    printf("=========================================\n");
    printf("  [1] Press Banca        [4] Dominadas\n");
    printf("  [2] Sentadilla Libre   [5] Press Militar\n");
    printf("  [3] Peso Muerto        [6] Otro (escribir nombre)\n");
    printf("  [0] Volver al menu principal\n");

    int opcionEj = leerEnteroRango("Opcion: ", 0, 6);
    if (opcionEj == 0) {
        return;
    }

    char ejercicioEntrada[50];
    if (opcionEj == 1) strcpy(ejercicioEntrada, "Press Banca");
    else if (opcionEj == 2) strcpy(ejercicioEntrada, "Sentadilla Libre");
    else if (opcionEj == 3) strcpy(ejercicioEntrada, "Peso Muerto");
    else if (opcionEj == 4) strcpy(ejercicioEntrada, "Dominadas");
    else if (opcionEj == 5) strcpy(ejercicioEntrada, "Press Militar");
    else {
        leerTexto("Escribe el nombre del ejercicio (o 0 para volver): ", ejercicioEntrada, 50);
        if (strcmp(ejercicioEntrada, "0") == 0) {
            return;
        }
    }

    char ejercicioBuscado[50];
    strcpy(ejercicioBuscado, ejercicioEntrada);
    formatearParaArchivo(ejercicioBuscado);

    int sesionesFuturas = leerEnteroRango("A cuantas sesiones a futuro quieres predecir? (0 para volver): ", 0, 100);
    if (sesionesFuturas == 0) {
        return;
    }

    // 1. Contar registros coincidentes
    archivo = fopen("historial_gym.txt", "r");
    char fecha[20], nombre[50];
    double vol, rm;
    int contador = 0;
    int resultado = 0;

    while ((resultado = fscanf(archivo, "%19s %49s %lf %lf", fecha, nombre, &vol, &rm)) != EOF) {
        if (resultado == 4) {
            if (sonIgualesSinMayusculas(nombre, ejercicioBuscado)) {
                contador++;
            }
        } else {
            int c;
            while ((c = fgetc(archivo)) != '\n' && c != EOF);
        }
    }
    fclose(archivo);

    if (contador < 2) {
        printf("\n[!] Necesitas al menos 2 registros de '%s' para predecir (tienes %d).\n", 
               ejercicioEntrada, contador);
        pausar();
        return;
    }

    // 2. Reservar arreglo dinamico exacto
    double* historialRM = (double*)malloc(contador * sizeof(double));
    if (historialRM == NULL) {
        printf("Error de memoria.\n");
        return;
    }

    // 3. Cargar los 1RM en el arreglo
    archivo = fopen("historial_gym.txt", "r");
    int indice = 0;
    while ((resultado = fscanf(archivo, "%19s %49s %lf %lf", fecha, nombre, &vol, &rm)) != EOF) {
        if (resultado == 4) {
            if (sonIgualesSinMayusculas(nombre, ejercicioBuscado)) {
                historialRM[indice] = rm;
                indice++;
            }
        } else {
            int c;
            while ((c = fgetc(archivo)) != '\n' && c != EOF);
        }
    }
    fclose(archivo);

    // 4. Regresion lineal (minimos cuadrados)
    double sumaX = 0, sumaY = 0, sumaXY = 0, sumaX2 = 0;
    double recordActual = 0;

    for (int i = 0; i < contador; i++) {
        double x = i + 1;
        double y = historialRM[i];

        if (y > recordActual) {
            recordActual = y;
        }

        sumaX += x;
        sumaY += y;
        sumaXY += (x * y);
        sumaX2 += (x * x);
    }

    double denominador = (contador * sumaX2 - sumaX * sumaX);
    double m = (denominador != 0) ? (contador * sumaXY - sumaX * sumaY) / denominador : 0;
    double b = (sumaY - m * sumaX) / contador;

    double xFuturo = contador + sesionesFuturas;
    double prediccion = (m * xFuturo) + b;

    printf("\n=========================================\n");
    printf("   PREDICCION DE FUERZA (%s)\n", ejercicioEntrada);
    printf("=========================================\n");
    printf("Sesiones analizadas:          %d\n", contador);
    printf("Tu mejor 1RM actual:          %.1f kg\n", recordActual);
    printf("Progreso promedio por sesion: %.2f kg\n", m);

    if (m > 0) {
        printf("En %d sesiones levantaras aprox: %.1f kg\n", sesionesFuturas, prediccion);
    } else {
        printf("Tendencia estancada o a la baja; no se proyecta aumento.\n");
    }
    printf("=========================================\n");

    free(historialRM);
    historialRM = NULL;
    pausar();
}

void reiniciarHistorial() {
    int confirmar = leerEnteroRango("\nSeguro que quieres borrar todo el historial? (1 = Si, 0 = Cancelar): ", 0, 1);
    if (confirmar == 0) {
        printf("[Operacion cancelada]\n");
        return;
    }
 
    FILE* archivo = fopen("historial_gym.txt", "w");
    if (archivo != NULL) {
        fclose(archivo);
        printf("[OK] Historial reiniciado desde cero.\n");
    } else {
        printf("[!] Error al reiniciar el archivo.\n");
    }
    pausar();
}
