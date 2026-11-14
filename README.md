# Лабораторная работа №1 — вариант 9 «Грузоперевозчик»

Сборка: `clang++ -std=c++17 -Wall -Wextra -pedantic main.cpp keeper.cpp myexception.cpp input.cpp transport/*.cpp -o lab1`

Запуск: `./lab1`

Объем груза задается в м³, габариты в метрах, время доставки в часах. Города самолета и маршрут поезда вводятся одной строкой. Для автомобиля каждый город и время вводятся отдельно; список хранится в динамическом массиве. При редактировании вводятся заново все поля выбранного объекта. Для сохранения укажите имя файла, например freight.txt.

## Этапы работы с Git

1. Базовый класс Transport, исключения и ввод: `.gitignore`, `README.md`, `myexception.hpp`, `myexception.cpp`, `input.hpp`, `input.cpp`, `transport/transport.hpp`, `transport/transport.cpp`.
2. Производные классы: `transport/airplane.hpp`, `transport/airplane.cpp`, `transport/train.hpp`, `transport/train.cpp`, `transport/truck.hpp`, `transport/truck.cpp`.
3. Контейнер и меню: `keeper.hpp`, `keeper.cpp`, `main.cpp`, `CMakeLists.txt`.

Коммиты делать по мере реальной работы и проверки этапов. Первые два этапа можно проверять компиляцией отдельных файлов (`-c`); полноценное приложение собирается после третьего. Не использовать `git add .`, пока не готовы все этапы.
