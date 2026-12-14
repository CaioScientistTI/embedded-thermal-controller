#ifndef THERMAL_CONTROLLER_H
#define THERMAL_CONTROLLER_H

/* Controlador PID simples + planta térmica simulada (1ª ordem).
   Pensado como exercício de firmware: sem alocação dinâmica, estado
   explícito em structs e saída saturada entre 0% e 100%. */

typedef struct {
    double kp, ki, kd;      /* ganhos */
    double integral;        /* acumulador do termo integral */
    double prev_error;      /* erro anterior (termo derivativo) */
    double out_min, out_max;
} PidController;

typedef struct {
    double temperature_c;   /* temperatura atual simulada */
    double ambient_c;       /* temperatura ambiente */
    double heat_gain;       /* °C/s com aquecedor em 100% */
    double loss_coeff;      /* perda para o ambiente (1/s) */
} ThermalPlant;

void   pid_init(PidController *pid, double kp, double ki, double kd);
double pid_update(PidController *pid, double setpoint_c, double measured_c, double dt_s);
void   plant_init(ThermalPlant *plant, double ambient_c);
double plant_step(ThermalPlant *plant, double heater_percent, double dt_s);
/* Segurança: retorna 1 se a temperatura exige corte do aquecedor. */
int    thermal_safety_cutoff(double temperature_c, double limit_c);

#endif
