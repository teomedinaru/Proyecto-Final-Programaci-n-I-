#include <stdio.h>
#include <stdlib.h>

#define ZONAS 5
#define DIAS 30

#define LIM_CO2 400
#define LIM_SO2 20
#define LIM_NO2 40
#define LIM_PM25 25

typedef struct {
    float co2;
    float so2;
    float no2;
    float pm25;
    float temperatura;
    float viento;
    float humedad;
} Contaminacion;

typedef struct {
    char nombre[30];
    Contaminacion historial[DIAS];
} Zona;

/* Prototipos */
void ingresarDatos(Zona zonas[]);
void mostrarActual(Zona zonas[]);
void calcularPromedios(Zona zonas[]);
float promedioPonderado(Zona *z, int tipo);
void generarAlertas(Zona zonas[]);
void guardarHistorial(Zona zonas[]);
void cargarHistorial(Zona zonas[]);
void guardarReporte(Zona zonas[]);

/* ---------------- MAIN ---------------- */
int main() {

    Zona zonas[ZONAS] = {
        {"Centro"}, {"Norte"}, {"Sur"}, {"Este"}, {"Oeste"}
    };

    int opcion;

    cargarHistorial(zonas);

    do {
        printf("\n--- SISTEMA DE GESTION DE CONTAMINACION ---\n");
        printf("1. Ingresar datos\n");
        printf("2. Ver estado actual\n");
        printf("3. Calcular promedios historicos\n");
        printf("4. Generar alertas y predicciones\n");
        printf("5. Exportar reporte\n");
        printf("0. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                ingresarDatos(zonas);
                guardarHistorial(zonas);
                break;
            case 2:
                mostrarActual(zonas);
                break;
            case 3:
                calcularPromedios(zonas);
                break;
            case 4:
                generarAlertas(zonas);
                break;
            case 5:
                guardarReporte(zonas);
                break;
            case 0:
                printf("Saliendo...\n");
                break;
            default:
                printf("Opcion invalida\n");
        }
    } while (opcion != 0);

    return 0;
}

/* ----------- FUNCIONES ----------- */

void ingresarDatos(Zona zonas[]) {
    for (int i = 0; i < ZONAS; i++) {
        printf("\nZona: %s\n", zonas[i].nombre);
        for (int d = 0; d < DIAS; d++) {
            printf("Dia %d\n", d + 1);
            printf("CO2 SO2 NO2 PM2.5: ");
            scanf("%f %f %f %f",
                  &zonas[i].historial[d].co2,
                  &zonas[i].historial[d].so2,
                  &zonas[i].historial[d].no2,
                  &zonas[i].historial[d].pm25);

            printf("Temperatura Viento Humedad: ");
            scanf("%f %f %f",
                  &zonas[i].historial[d].temperatura,
                  &zonas[i].historial[d].viento,
                  &zonas[i].historial[d].humedad);
        }
    }
}

void mostrarActual(Zona zonas[]) {
    printf("\n--- ESTADO ACTUAL (ULTIMO DIA) ---\n");

    for (int i = 0; i < ZONAS; i++) {
        Contaminacion c = zonas[i].historial[DIAS - 1];

        printf("\nZona: %s\n", zonas[i].nombre);
        printf("CO2: %.2f | SO2: %.2f | NO2: %.2f | PM2.5: %.2f\n",
               c.co2, c.so2, c.no2, c.pm25);

        if (c.co2 > LIM_CO2) printf("CO2 supera limite OMS\n");
        if (c.so2 > LIM_SO2) printf("SO2 supera limite OMS\n");
        if (c.no2 > LIM_NO2) printf("NO2 supera limite OMS\n");
        if (c.pm25 > LIM_PM25) printf("PM2.5 supera limite OMS\n");
    }
}

void calcularPromedios(Zona zonas[]) {
    for (int i = 0; i < ZONAS; i++) {
        float pCO2 = 0, pSO2 = 0, pNO2 = 0, pPM25 = 0;

        for (int d = 0; d < DIAS; d++) {
            pCO2 += zonas[i].historial[d].co2;
            pSO2 += zonas[i].historial[d].so2;
            pNO2 += zonas[i].historial[d].no2;
            pPM25 += zonas[i].historial[d].pm25;
        }

        printf("\nZona %s - Promedios 30 dias:\n", zonas[i].nombre);
        printf("CO2: %.2f | SO2: %.2f | NO2: %.2f | PM2.5: %.2f\n",
               pCO2/DIAS, pSO2/DIAS, pNO2/DIAS, pPM25/DIAS);
    }
}

float promedioPonderado(Zona *z, int tipo) {
    float suma = 0, pesoTotal = 0;

    for (int d = 0; d < DIAS; d++) {
        float peso = d + 1;
        pesoTotal += peso;

        switch(tipo) {
            case 0: suma += z->historial[d].co2 * peso; break;
            case 1: suma += z->historial[d].so2 * peso; break;
            case 2: suma += z->historial[d].no2 * peso; break;
            case 3: suma += z->historial[d].pm25 * peso; break;
        }
    }
    return suma / pesoTotal;
}

void generarAlertas(Zona zonas[]) {
    printf("\n--- PREDICCIONES Y ALERTAS ---\n");

    for (int i = 0; i < ZONAS; i++) {
        float co2 = promedioPonderado(&zonas[i], 0);
        float so2 = promedioPonderado(&zonas[i], 1);
        float no2 = promedioPonderado(&zonas[i], 2);
        float pm25 = promedioPonderado(&zonas[i], 3);

        Contaminacion clima = zonas[i].historial[DIAS - 1];

        /* Ajuste simple por clima */
        if (clima.viento < 10) {
            pm25 *= 1.1;
            no2 *= 1.05;
        }

        if (clima.temperatura > 30) {
            co2 *= 1.05;
        }

        printf("\nZona %s\n", zonas[i].nombre);

        if (co2 > LIM_CO2) printf("ALERTA: CO2 alto\n");
        if (so2 > LIM_SO2) printf("ALERTA: SO2 alto\n");
        if (no2 > LIM_NO2) printf("ALERTA: NO2 alto\n");
        if (pm25 > LIM_PM25) printf("ALERTA: PM2.5 alto\n");

        if (co2 > LIM_CO2 || so2 > LIM_SO2 ||
            no2 > LIM_NO2 || pm25 > LIM_PM25) {

            printf("Recomendaciones:\n");
            printf("- Reducir trafico vehicular\n");
            printf("- Evitar actividades al aire libre\n");
            printf("- Controlar emisiones industriales\n");
        } else {
            printf("Calidad de aire aceptable\n");
        }
    }
}

void guardarHistorial(Zona zonas[]) {
    FILE *f = fopen("historial.dat", "wb");

    if (f == NULL) {
        printf("Error guardando datos\n");
        return;
    }

    fwrite(zonas, sizeof(Zona), ZONAS, f);
    fclose(f);

    printf("\nDatos guardados correctamente\n");
}

void cargarHistorial(Zona zonas[]) {
    FILE *f = fopen("historial.dat", "rb");

    if (f != NULL) {
        fread(zonas, sizeof(Zona), ZONAS, f);
        fclose(f);
        printf("Datos cargados correctamente\n");
    } else {
        printf("No hay datos previos. Ingrese informacion nueva.\n");
    }
}

void guardarReporte(Zona zonas[]) {
    FILE *f = fopen("reporte.txt", "w");

    if (f == NULL) {
        printf("Error al crear reporte\n");
        return;
    }

    for (int i = 0; i < ZONAS; i++) {
        fprintf(f, "\nZona: %s\n", zonas[i].nombre);
        fprintf(f, "Prediccion CO2: %.2f\n", promedioPonderado(&zonas[i], 0));
        fprintf(f, "Prediccion SO2: %.2f\n", promedioPonderado(&zonas[i], 1));
        fprintf(f, "Prediccion NO2: %.2f\n", promedioPonderado(&zonas[i], 2));
        fprintf(f, "Prediccion PM2.5: %.2f\n", promedioPonderado(&zonas[i], 3));
    }

    fclose(f);
    printf("Reporte exportado correctamente\n");
}