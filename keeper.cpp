#include "keeper.hpp"
#include "transport/airplane.hpp"
#include "transport/train.hpp"
#include "transport/truck.hpp"
#include "myexception.hpp"
#include "input.hpp"
#include <fstream>
#include <iostream>
#include <memory>
#include <utility>
#include <iomanip>
#include <limits>
Keeper::Keeper() : items_(nullptr), size_(0) { std::cout << "Keeper: конструктор по умолчанию\n"; }
Keeper::Keeper(const Transport& first) : items_(nullptr), size_(0) {
    *this + first;
    std::cout << "Keeper: конструктор с параметрами\n";
}
Keeper::Keeper(const Keeper& other) : items_(nullptr), size_(0) {
    try { for (int i = 0; i < other.size_; ++i) *this + *other.items_[i]; }
    catch (...) { clear(); throw; }
    std::cout << "Keeper: конструктор копирования\n";
}
Keeper::~Keeper() { clear(); std::cout << "Keeper: деструктор\n"; }
void Keeper::clear() {
    for (int i = 0; i < size_; ++i) delete items_[i];
    delete[] items_; items_ = nullptr; size_ = 0;
}
void Keeper::swap(Keeper& other) noexcept { std::swap(items_, other.items_); std::swap(size_, other.size_); }
Keeper& Keeper::operator=(const Keeper& other) {
    if (this != &other) { Keeper copy(other); swap(copy); }
    return *this;
}
void Keeper::checkIndex(int index) const {
    if (index < 0 || index >= size_) throw MyException("Нет объекта с таким номером");
}
void Keeper::appendOwned(Transport* item) {
    if (size_ == std::numeric_limits<int>::max()) throw MyException("Контейнер переполнен");
    Transport** next = new Transport*[size_ + 1];
    for (int i = 0; i < size_; ++i) next[i] = items_[i];
    next[size_] = item;
    delete[] items_; items_ = next; ++size_;
}
Keeper& Keeper::operator+(const Transport& item) {
    std::unique_ptr<Transport> copy(item.clone());
    appendOwned(copy.get()); copy.release();
    return *this;
}
Keeper& Keeper::operator-(int index) {
    checkIndex(index);
    Transport** next = size_ > 1 ? new Transport*[size_ - 1] : nullptr;
    for (int i = 0, j = 0; i < size_; ++i) if (i != index) next[j++] = items_[i];
    delete items_[index]; delete[] items_; items_ = next; --size_;
    return *this;
}
int Keeper::getSize() const { return size_; }
const Transport& Keeper::getTransport(int index) const { checkIndex(index); return *items_[index]; }
void Keeper::setTransport(int index, const Transport& item) {
    checkIndex(index);
    std::unique_ptr<Transport> copy(item.clone());
    delete items_[index]; items_[index] = copy.release();
}
void Keeper::print() const {
    if (size_ == 0) std::cout << "Контейнер пуст\n";
    for (int i = 0; i < size_; ++i) std::cout << "\nОбъект №" << i + 1 << '\n' << *items_[i];
}
void Keeper::save(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) throw MyException("Не удалось открыть файл для записи: " + filename);
    out << std::setprecision(std::numeric_limits<double>::max_digits10) << size_ << '\n';
    for (int i = 0; i < size_; ++i) items_[i]->save(out);
    out.close();
    if (!out) throw MyException("Ошибка записи файла: " + filename);
}
void Keeper::load(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) throw MyException("Не удалось открыть файл для чтения: " + filename);
    const int count = readInt(in, "Количество объектов");
    if (count < 0) throw MyException("Некорректное количество объектов в файле");
    Keeper temp;
    for (int i = 0; i < count; ++i) {
        std::string tag = readText(in, "Тип транспорта");
        std::unique_ptr<Transport> item;
        if (tag == "AIRPLANE") item.reset(new Airplane());
        else if (tag == "TRAIN") item.reset(new Train());
        else if (tag == "TRUCK") item.reset(new Truck());
        else throw MyException("Неизвестный тип транспорта: " + tag);
        item->load(in);
        temp.appendOwned(item.get()); item.release();
    }
    in >> std::ws;
    if (!in.eof() || in.bad()) throw MyException("Лишние данные или ошибка чтения файла");
    swap(temp);
}
