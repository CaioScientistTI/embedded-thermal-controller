# Controlador Térmico Embarcado Simulado (C)

> **Disclaimer:** projeto independente de estudo, criado para portfólio. Não é afiliado, patrocinado ou endossado pela Bosch.

## Problema
Sistemas embarcados automotivos e industriais controlam temperatura
(baterias, motores, câmaras climáticas) com malhas de controle e proteções
de segurança. Este projeto simula essa malha sem hardware.

## O que demonstra
- C11 limpo, sem alocação dinâmica, estado em structs (estilo firmware)
- Controlador PID com saturação de saída e anti-windup simples
- Planta térmica de 1ª ordem (aquecimento + perda para o ambiente)
- Corte de segurança por temperatura máxima
- Build com Makefile e testes com `assert` (inclui convergência da malha)

## Como rodar
```bash
make            # compila ./thermal_sim
./thermal_sim   # imprime tempo, temperatura e % do aquecedor (CSV)
```

## Como testar
```bash
make test
```

## Próximos passos
- Histerese (liga/desliga) como modo alternativo e comparação de consumo
- Ruído de sensor e filtro de média móvel na leitura
- Portar a lógica para um microcontrolador (ex.: ESP32/STM32) com PWM real

## Resultado verificável
A simulação parte de 25 °C e converge para o setpoint de 60 °C
(≈ 60,04 °C ao final), sem ultrapassar o corte de segurança.
`make test` valida a convergência da malha com `assert`.

## O que aprendi
- Anti-windup importa: sem ele, o integrador satura durante a subida
  e a temperatura passa do ponto.
- Código em estilo firmware (sem alocação dinâmica, estado em struct)
  é mais fácil de auditar e de portar para microcontrolador.
