#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "../src/thermal_controller.h"

int main(void) {
    PidController pid; ThermalPlant plant;

    /* Saída do PID é saturada entre 0% e 100%. */
    pid_init(&pid, 10.0, 0.0, 0.0);
    assert(pid_update(&pid, 100.0, 0.0, 1.0) == 100.0);
    assert(pid_update(&pid, 0.0, 100.0, 1.0) == 0.0);

    /* Planta aquece com o aquecedor ligado e esfria desligada. */
    plant_init(&plant, 25.0);
    double heated = plant_step(&plant, 100.0, 10.0);
    assert(heated > 25.0);
    plant.temperature_c = 80.0;
    assert(plant_step(&plant, 0.0, 10.0) < 80.0);

    /* Corte de segurança dispara no limite. */
    assert(thermal_safety_cutoff(85.0, 85.0) == 1);
    assert(thermal_safety_cutoff(84.9, 85.0) == 0);

    /* Malha fechada converge para perto do setpoint. */
    pid_init(&pid, 4.0, 0.08, 1.5);
    plant_init(&plant, 25.0);
    for (int t = 0; t < 300; t++) {
        double heater = pid_update(&pid, 60.0, plant.temperature_c, 1.0);
        plant_step(&plant, heater, 1.0);
    }
    assert(fabs(plant.temperature_c - 60.0) < 2.0);

    printf("Todos os testes passaram.\n");
    return 0;
}
