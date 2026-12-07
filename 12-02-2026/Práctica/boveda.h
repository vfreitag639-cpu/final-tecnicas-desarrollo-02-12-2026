#ifndef BOVEDA_H
#define BOVEDA_H

/* Códigos de retorno estandarizados */
#define SUCCESS 0
#define ERR_NULL_POINTER -1
#define ERR_INVALID_RANGE -2
#define ERR_NO_MEMORY -3
#define ERR_INVALID_AMOUNT -4

/* Constantes de operación (sin números mágicos) */
#define MONTO_MINIMO_OPERABLE 100.0
#define MONTO_MAXIMO_SIN_ALERTA 50000.0

/* Estructura principal de la Bóveda */
typedef struct {
    int id_terminal;
    double saldo_actual;
    double *historial_movimientos;
    int cantidad_movimientos;
    int capacidad_maxima;
} Boveda;

/* Prototipos públicos de funciones */
int crear_boveda(Boveda *const bov, const int id_terminal, const double saldo_inicial, const int capacidad_maxima);
int registrar_extraccion(Boveda *const bov, const double monto, double *const nuevo_saldo);
int evaluar_riesgo_operacion(const double monto);
int destruir_boveda(Boveda *const bov);

#endif /* BOVEDA_H */