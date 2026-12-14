#include <stdio.h>
#include "thermal_controller.h"

/* Simula 180 s de controle: setpoint de 60 °C a partir de 25 °C. */
int main(void) {
    const double setpoint = 60.0, dt = 1.0, safety_limit = 85.0;
    PidController pid; ThermalPlant plant;
    pid_init(&pid, 4.0, 0.08, 1.5);
    plant_init(&plant, 25.0);

    printf("tempo_s,temperatura_c,aquecedor_pct\n");
    for (int t = 0; t <= 180; t++) {
        double heater = thermal_safety_cutoff(plant.temperature_c, safety_limit)
                      ? 0.0 : pid_update(&pid, setpoint, plant.temperature_c, dt);
        if (t % 10 == 0)
            printf("%d,%.2f,%.1f\n", t, plant.temperature_c, heater);
        plant_step(&plant, heater, dt);
    }
    printf("Temperatura final: %.2f C (setpoint %.1f C)\n", plant.temperature_c, setpoint);
    return 0;
}
