# Технології програмування C/Embedded

Лабораторні роботи, плата STM32F407 Discovery (STM32F407VGT6), STM32CubeIDE 1.19.0.
Виконано на віддаленому стенді Kit #0.

| Лаба | Тема | Файли |
|---|---|---|
| 1 | Hello World: «світлодіодна гірлянда» на PD12–PD15 | [main.c](Lab1/main.c), [lab1.ioc](Lab1/lab1.ioc) |
| 2 | LEDs, Buttons, Interrupts: 4 алгоритми блимання, перемикання кожні 3 с | [main.c](Lab2/main.c), [lab2.ioc](Lab2/lab2.ioc) |
| 3 | Timers: Timer4 PWM, варіант 8 (3.38 кГц; 84/78/41/50 %) | [main.c](Lab3/main.c), [lab3.ioc](Lab3/lab3.ioc) |
| 4 | ADC: потенціометр на PA3 (ADC1_IN3), середнє з 256 вимірювань | [main.c](Lab4/main.c), [lab4.ioc](Lab4/lab4.ioc) |
| 5 | UART: керування світлодіодами з PuTTY через USART3 (PD8/PD9), 19200 8N1 | [main.c](Lab5/main.c), [lab5.ioc](Lab5/lab5.ioc) |
| 6 | I2C: аудіо-ЦАП CS43L22, Beep Generator, мелодія «Ода до радості» 3 рази | [main.c](Lab6/main.c), [lab6.ioc](Lab6/lab6.ioc) |
| 7 | SPI: акселерометр LIS3DSH (SPI1, PA5/PA6/PA7, CS PE3), нахил плати світлодіодами: вперед червоний, назад синій, вліво зелений, вправо помаранчевий | [main.c](Lab7/main.c), [lab7.ioc](Lab7/lab7.ioc) |

У кожній папці лежить `main.c` (код користувача між маркерами `USER CODE`) і `.ioc` (конфігурація CubeMX), з якого можна згенерувати решту проєкту.

## Практичні заняття

| Робота | Завдання | Файли |
|---|---|---|
| Математичні розрахунки | Варіант 8: z₁ = cos⁴x + sin²y + ¼·sin²2x − 1, z₂ = sin(x+y)·sin(x−y) | [main.c](Practice/2_Math/main.c) |
| Строки | Варіант 8: підрахунок голосних літер у рядку | [main.c](Practice/3_Strings/main.c) |
| Зв'язаний список | Серія книг про Гаррі Поттера в однозв'язному списку | [main.c](Practice/4_LinkedList/main.c) |
