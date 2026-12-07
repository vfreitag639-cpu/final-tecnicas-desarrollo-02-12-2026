#include "boveda.h"
#include <stdio.h>

int main(void) {
    Boveda b1;
    int opcion = 0;
    double monto = 0.0;
    double nuevo_saldo = 0.0;
    int res = crear_boveda(&b1, 101, 10000.0, 4);

    if (res != SUCCESS) {
        printf("Error al inicializar la boveda (codigo %d).\n", res);
        return 1;
    }

    printf("Boveda %d iniciada con saldo %.2f\n", b1.id_terminal, b1.saldo_actual);

    do {
        printf("\n=== BOVEDA #%d | Saldo: $%.2f | Movs: %d/%d ===\n",
               b1.id_terminal, b1.saldo_actual, b1.cantidad_movimientos, b1.capacidad_maxima);
        printf("1. Extraer Monto\n");
        printf("2. Evaluar Riesgo de Monto\n");
        printf("0. Salir\n");
        printf("Opcion: ");

        if (scanf("%d", &opcion) != 1) {
            printf("Entrada invalida.\n");
            while (getchar() != '\n');
            opcion = -1;
            continue;
        }

        if (opcion == 1) {
            printf("Ingrese monto a extraer: ");
            if (scanf("%lf", &monto) != 1) {
                printf("Monto invalido.\n");
                while (getchar() != '\n');
                continue;
            }

            res = registrar_extraccion(&b1, monto, &nuevo_saldo);
            if (res == SUCCESS) {
                printf("Extraccion OK. Nuevo saldo: %.2f\n", nuevo_saldo);
            } else if (res == ERR_INVALID_AMOUNT) {
                printf("Error: El monto debe ser mayor a cero.\n");
            } else if (res == ERR_INVALID_RANGE) {
                printf("Error: Saldo insuficiente o historial lleno.\n");
            } else {
                printf("Error inesperado (codigo %d).\n", res);
            }
        } else if (opcion == 2) {
            printf("Ingrese monto a evaluar: ");
            if (scanf("%lf", &monto) != 1) {
                printf("Monto invalido.\n");
                while (getchar() != '\n');
                continue;
            }

            res = evaluar_riesgo_operacion(monto);
            if (res == 1) {
                printf("Estado riesgo: 1 (Operacion normal)\n");
            } else if (res == 0) {
                printf("Estado riesgo: 0 (Alerta de Auditoria)\n");
            } else {
                printf("Estado riesgo: -1 (Monto invalido)\n");
            }
        } else if (opcion != 0) {
            printf("Opcion invalida.\n");
        }
    } while (opcion != 0);

    destruir_boveda(&b1);
    printf("Boveda cerrada y memoria liberada correctamente.\n");

    return 0;
}