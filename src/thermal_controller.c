#include "thermal_controller.h"

static double clamp(double v, double lo, double hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

void pid_init(PidController *pid, double kp, double ki, double kd) {
    pid->kp = kp; pid->ki = ki; pid->kd = kd;
    pid->integral = 0.0; pid->prev_error = 0.0;
    pid->out_min = 0.0; pid->out_max = 100.0;
}

double pid_update(PidController *pid, double setpoint_c, double measured_c, double dt_s) {
    double error = setpoint_c - measured_c;
    pid->integral += error * dt_s;
    /* Anti-windup simples: limita o integral ao que a saída consegue usar. */
    if (pid->ki != 0.0)
        pid->integral = clamp(pid->integral, pid->out_min / pid->ki, pid->out_max / pid->ki);
    double derivative = dt_s > 0.0 ? (error - pid->prev_error) / dt_s : 0.0;
    pid->prev_error = error;
    double out = pid->kp * error + pid->ki * pid->integral + pid->kd * derivative;
    return clamp(out, pid->out_min, pid->out_max);
}

void plant_init(ThermalPlant *plant, double ambient_c) {
    plant->temperature_c = ambient_c;
    plant->ambient_c = ambient_c;
    plant->heat_gain = 1.8;    /* °C/s em potência máxima */
    plant->loss_coeff = 0.02;  /* resfriamento proporcional ao delta */
}

double plant_step(ThermalPlant *plant, double heater_percent, double dt_s) {
    double heating = plant->heat_gain * clamp(heater_percent, 0.0, 100.0) / 100.0;
    double cooling = plant->loss_coeff * (plant->temperature_c - plant->ambient_c);
    plant->temperature_c += (heating - cooling) * dt_s;
    return plant->temperature_c;
}

int thermal_safety_cutoff(double temperature_c, double limit_c) {
    return temperature_c >= limit_c;
}
