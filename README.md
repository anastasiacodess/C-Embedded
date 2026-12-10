# Технології програмування C/Embedded

Лабораторні роботи, плата STM32F407 Discovery (STM32F407VGT6), STM32CubeIDE 1.19.0.
Виконано на віддаленому стенді Kit #0.

| Лаба | Тема | Файли |
|---|---|---|
| 1 | Hello World: «світлодіодна гірлянда» на PD12–PD15 | [main.c](Lab1/main.c), [lab1.ioc](Lab1/lab1.ioc) |
| 2 | LEDs, Buttons, Interrupts: 4 алгоритми блимання, перемикання кожні 3 с | [main.c](Lab2/main.c), [lab2.ioc](Lab2/lab2.ioc) |
| 3 | Timers: Timer4 PWM, варіант 8 (3.38 кГц; 84/78/41/50 %) | [main.c](Lab3/main.c), [lab3.ioc](Lab3/lab3.ioc) |
| 4 | ADC: потенціометр на PA3 (ADC1_IN3), середнє з 256 вимірювань | [main.c](Lab4/main.c), [lab4.ioc](Lab4/lab4.ioc) |

У кожній папці лежить `main.c` (код користувача між маркерами `USER CODE`) і `.ioc` (конфігурація CubeMX), з якого можна згенерувати решту проєкту.
