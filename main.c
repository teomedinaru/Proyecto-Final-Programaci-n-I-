#include <stdio.h>
#include <stdlib.h>

#define ZONAS 5
#define MAX_DIAS 30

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
} Registro;

typedef struct {
    char nombre[30];
    Registro historial[MAX_DIAS];
    int diasRegistrados;
} Zona;

void cargarDatos(Zona zonas[]);
void guardarDatos(Zona zonas[]);
void ingresarDatos(Zona zonas[]);
void verEstadoActual(Zona zonas[]);
void calcularPromedios(Zona zonas[]);
float prediccionConClima(Zona *z, int contaminante);
void generarAlertas(Zona zonas[]);
void guardarReporte(Zona zonas[]);

int main() {
    Zona zonas[ZONAS] = {
        {"Centro", {}, 0},
        {"Norte", {}, 0},
        {"Sur", {}, 0},
        {"Este", {}, 0},
        {"Oeste", {}, 0}
    };

    cargarDatos(zonas);

    int opcion;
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
            case 1: ingresarDatos(zonas); break;
            case 2: verEstadoActual(zonas); break;
            case 3: calcularPromedios(zonas); break;
            case 4: generarAlertas(zonas); break;
            case 5: guardarReporte(zonas); break;
            case 0: guardarDatos(zonas);
                    printf("Datos guardados. Saliendo...\n"); break;
            default: printf("Opcion invalida\n");
        }
    } while (opcion != 0);

    return 0;
}

void ingresarDatos(Zona zonas[]) {
    int zona;

    printf("\nSeleccione zona (0-Centro, 1-Norte, 2-Sur, 3-Este, 4-Oeste): ");
    scanf("%d", &zona);

    if (zona < 0 || zona >= ZONAS) {
        printf("Zona invalida\n");
        return;
    }

    if (zonas[zona].diasRegistrados >= MAX_DIAS) {
        printf("Ya se alcanzo el maximo de 30 dias para esta zona.\n");
        return;
    }

    int d = zonas[zona].diasRegistrados;

    printf("\nIngresando datos para zona %s, dia %d\n",
           zonas[zona].nombre, d + 1);

    printf("CO2 SO2 NO2 PM2.5: ");
    scanf("%f %f %f %f",
          &zonas[zona].historial[d].co2,
          &zonas[zona].historial[d].so2,
          &zonas[zona].historial[d].no2,
          &zonas[zona].historial[d].pm25);

    printf("Temperatura Viento Humedad: ");
    scanf("%f %f %f",
          &zonas[zona].historial[d].temperatura,
          &zonas[zona].historial[d].viento,
          &zonas[zona].historial[d].humedad);

    zonas[zona].diasRegistrados++;

    printf("Datos registrados correctamente\n");
}

void verEstadoActual(Zona zonas[]) {
    for (int i = 0; i < ZONAS; i++) {
        if (zonas[i].diasRegistrados == 0) {
            printf("\nZona %s: Sin datos registrados\n", zonas[i].nombre);
            continue;
        }

        int d = zonas[i].diasRegistrados - 1;

        printf("\nZona %s - Ultimo registro:\n", zonas[i].nombre);
        printf("CO2: %.2f | SO2: %.2f | NO2: %.2f | PM2.5: %.2f\n",
               zonas[i].historial[d].co2,
               zonas[i].historial[d].so2,
               zonas[i].historial[d].no2,
               zonas[i].historial[d].pm25);

        printf("Temp: %.2f | Viento: %.2f | Humedad: %.2f\n",
               zonas[i].historial[d].temperatura,
               zonas[i].historial[d].viento,
               zonas[i].historial[d].humedad);
    }
}

void calcularPromedios(Zona zonas[]) {
    for (int i = 0; i < ZONAS; i++) {

        int dias = zonas[i].diasRegistrados;

        if (dias == 0) {
            printf("\nZona %s: Sin datos\n", zonas[i].nombre);
            continue;
        }

        float pCO2 = 0, pSO2 = 0, pNO2 = 0, pPM25 = 0;

        for (int d = 0; d < dias; d++) {
            pCO2 += zonas[i].historial[d].co2;
            pSO2 += zonas[i].historial[d].so2;
            pNO2 += zonas[i].historial[d].no2;
            pPM25 += zonas[i].historial[d].pm25;
        }

        printf("\nZona %s - Promedios (%d dias):\n",
               zonas[i].nombre, dias);

        printf("CO2: %.2f | SO2: %.2f | NO2: %.2f | PM2.5: %.2f\n",
               pCO2 / dias, pSO2 / dias, pNO2 / dias, pPM25 / dias);
    }
}

float prediccionConClima(Zona *z, int contaminante) {
    if (z->diasRegistrados == 0)
        return 0;

    float suma = 0, pesoTotal = 0;

    for (int d = 0; d < z->diasRegistrados; d++) {
        float peso = d + 1;
        pesoTotal += peso;

        float valor = 0;

        switch (contaminante) {
            case 0: valor = z->historial[d].co2; break;
            case 1: valor = z->historial[d].so2; break;
            case 2: valor = z->historial[d].no2; break;
            case 3: valor = z->historial[d].pm25; break;
        }

        // Ajuste por factores climáticos
        float ajuste = 1.0;

        if (z->historial[d].viento > 15)
            ajuste -= 0.10;      // viento alto reduce contaminación

        if (z->historial[d].temperatura > 30)
            ajuste += 0.05;      // más calor aumenta contaminación

        if (z->historial[d].humedad > 80)
            ajuste += 0.05;      // humedad alta empeora condiciones

        suma += (valor * ajuste) * peso;
    }

    return suma / pesoTotal;
}

void generarAlertas(Zona zonas[]) {
    for (int i = 0; i < ZONAS; i++) {

        if (zonas[i].diasRegistrados == 0) {
            printf("\nZona %s: Sin datos para predecir\n", zonas[i].nombre);
            continue;
        }

        float co2 = prediccionConClima(&zonas[i], 0);
        float so2 = prediccionConClima(&zonas[i], 1);
        float no2 = prediccionConClima(&zonas[i], 2);
        float pm25 = prediccionConClima(&zonas[i], 3);

        printf("\nZona %s - Prediccion ajustada por clima:\n",
               zonas[i].nombre);

        if (co2 > LIM_CO2) printf("ALERTA CO2 ALTO\n");
        if (so2 > LIM_SO2) printf("ALERTA SO2 ALTO\n");
        if (no2 > LIM_NO2) printf("ALERTA NO2 ALTO\n");
        if (pm25 > LIM_PM25) printf("ALERTA PM2.5 ALTO\n");

        if (co2 > LIM_CO2 || so2 > LIM_SO2 ||
            no2 > LIM_NO2 || pm25 > LIM_PM25) {

            printf("Recomendacion: Reducir trafico y actividades al aire libre\n");
        } else {
            printf("Calidad de aire aceptable\n");
        }
    }
}

void guardarDatos(Zona zonas[]) {
    FILE *f = fopen("datos.bin", "wb");
    fwrite(zonas, sizeof(Zona), ZONAS, f);
    fclose(f);
}

void cargarDatos(Zona zonas[]) {
    FILE *f = fopen("datos.bin", "rb");

    if (f == NULL) {
        printf("No hay datos previos. Ingrese informacion nueva.\n");
        return;
    }

    fread(zonas, sizeof(Zona), ZONAS, f);
    fclose(f);

    printf("Datos cargados correctamente.\n");
}

void guardarReporte(Zona zonas[]) {
    FILE *f = fopen("reporte.txt", "w");

    for (int i = 0; i < ZONAS; i++) {
        fprintf(f, "\nZona: %s\n", zonas[i].nombre);

        if (zonas[i].diasRegistrados == 0) {
            fprintf(f, "Sin datos registrados\n");
            continue;
        }

        fprintf(f, "Prediccion CO2: %.2f\n", prediccionConClima(&zonas[i], 0));
        fprintf(f, "Prediccion SO2: %.2f\n", prediccionConClima(&zonas[i], 1));
        fprintf(f, "Prediccion NO2: %.2f\n", prediccionConClima(&zonas[i], 2));
        fprintf(f, "Prediccion PM2.5: %.2f\n", prediccionConClima(&zonas[i], 3));
    }

    fclose(f);
    printf("Reporte exportado correctamente\n");
}