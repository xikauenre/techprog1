#include "keeper.hpp"
#include "transport/airplane.hpp"
#include "transport/train.hpp"
#include "transport/truck.hpp"
#include "input.hpp"
#include "myexception.hpp"
#include <iostream>
#include <memory>
static void showMenu() {
    std::cout << "\n===== Грузоперевозчик =====\n"
        << "1. Создать контейнер\n2. Импорт из файла\n3. Экспорт в файл\n"
        << "4. Удалить контейнер\n5. Добавить транспорт\n6. Редактировать транспорт\n"
        << "7. Удалить транспорт\n8. Вывести все объекты\n9. Показать копию контейнера\n0. Выход\n";
}
static std::unique_ptr<Transport> createTransport() {
    std::cout << "1. Самолет\n2. Поезд\n3. Автомобиль\n";
    int type = readInt(std::cin, "Тип транспорта");
    std::unique_ptr<Transport> item;
    switch (type) {
        case 1: item.reset(new Airplane()); break;
        case 2: item.reset(new Train()); break;
        case 3: item.reset(new Truck()); break;
        default: throw MyException("Неизвестный тип транспорта");
    }
    std::cin >> *item;
    return item;
}
static Keeper& requireKeeper(const std::unique_ptr<Keeper>& keeper) {
    if (!keeper) throw MyException("Сначала создайте или импортируйте контейнер");
    return *keeper;
}
static int readIndex() {
    int number = readInt(std::cin, "Номер объекта");
    if (number <= 0) throw MyException("Нумерация объектов начинается с 1");
    return number - 1;
}
int main() {
    std::unique_ptr<Keeper> keeper;
    for (;;) {
        try {
            showMenu();
            int command = readInt(std::cin, "Ваш выбор");
            switch (command) {
                case 0: return 0;
                case 1:
                    if (keeper) throw MyException("Контейнер уже существует");
                    keeper.reset(new Keeper()); std::cout << "Контейнер создан\n"; break;
                case 2: {
                    std::string filename = readText(std::cin, "Имя файла");
                    if (keeper) keeper->load(filename);
                    else { std::unique_ptr<Keeper> next(new Keeper()); next->load(filename); keeper = std::move(next); }
                    std::cout << "Контейнер загружен\n"; break;
                }
                case 3: {
                    Keeper& k = requireKeeper(keeper);
                    k.save(readText(std::cin, "Имя файла")); std::cout << "Контейнер сохранен\n"; break;
                }
                case 4: requireKeeper(keeper); keeper.reset(); std::cout << "Контейнер удален\n"; break;
                case 5: {
                    Keeper& k = requireKeeper(keeper);
                    auto item = createTransport(); k + *item;
                    std::cout << "Транспорт добавлен\n"; break;
                }
                case 6: {
                    Keeper& k = requireKeeper(keeper);
                    int index = readIndex();
                    std::unique_ptr<Transport> item(k.getTransport(index).clone());
                    std::cout << "Текущие данные:\n" << *item << "Введите новые данные:\n";
                    std::cin >> *item; k.setTransport(index, *item);
                    std::cout << "Данные изменены\n"; break;
                }
                case 7: { Keeper& k = requireKeeper(keeper); k - readIndex(); std::cout << "Объект удален\n"; break; }
                case 8: requireKeeper(keeper).print(); break;
                case 9: { Keeper copy(requireKeeper(keeper)); copy.print(); break; }
                default: throw MyException("Выберите существующий пункт меню");
            }
        } catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << '\n';
            if (std::cin.eof() || std::cin.bad()) return 0;
        }
    }
}
