#include "truck.hpp"
#include "../input.hpp"
#include "../myexception.hpp"
#include <iostream>
#include <memory>
#include <utility>
Truck::Truck() : Transport(), year_(0), deliveries_(nullptr), deliveryCount_(0) {
    std::cout << "Truck: конструктор по умолчанию\n";
}
Truck::Truck(int year, const std::string& brand, const std::string& model,
             double cargoVolume, int count, const std::string* cities, const double* hours)
    : Transport(cargoVolume), year_(0), deliveries_(nullptr), deliveryCount_(0) {
    setYear(year); setBrand(brand); setModel(model);
    if (count < 0 || (count > 0 && (!cities || !hours)))
        throw MyException("Некорректный список доставок");
    std::unique_ptr<Delivery[]> data(count ? new Delivery[count] : nullptr);
    for (int i = 0; i < count; ++i) {
        validateText(cities[i], "Город");
        validatePositive(hours[i], "Время доставки");
        data[i].city = cities[i]; data[i].hours = hours[i];
    }
    deliveries_ = data.release(); deliveryCount_ = count;
    std::cout << "Truck: конструктор с параметрами\n";
}
Truck::Truck(const Truck& other) : Transport(other), year_(other.year_),
    brand_(other.brand_), model_(other.model_), deliveries_(nullptr), deliveryCount_(other.deliveryCount_) {
    std::unique_ptr<Delivery[]> data(deliveryCount_ ? new Delivery[deliveryCount_] : nullptr);
    for (int i = 0; i < deliveryCount_; ++i) data[i] = other.deliveries_[i];
    deliveries_ = data.release();
    std::cout << "Truck: конструктор копирования\n";
}
Truck& Truck::operator=(const Truck& other) {
    if (this != &other) {
        Truck copy(other);
        setCargoVolume(copy.getCargoVolume());
        std::swap(year_, copy.year_); brand_.swap(copy.brand_); model_.swap(copy.model_);
        std::swap(deliveries_, copy.deliveries_); std::swap(deliveryCount_, copy.deliveryCount_);
    }
    return *this;
}
Truck::~Truck() { delete[] deliveries_; std::cout << "Truck: деструктор\n"; }
int Truck::getYear() const { return year_; }
void Truck::setYear(int value) { validatePositive(value, "Год выпуска"); year_ = value; }
const std::string& Truck::getBrand() const { return brand_; }
void Truck::setBrand(const std::string& value) { validateText(value, "Марка"); brand_ = value; }
const std::string& Truck::getModel() const { return model_; }
void Truck::setModel(const std::string& value) { validateText(value, "Модель"); model_ = value; }
int Truck::getDeliveryCount() const { return deliveryCount_; }
void Truck::setDeliveryCount(int count) {
    if (count < 0) throw MyException("Количество городов не может быть отрицательным");
    std::unique_ptr<Delivery[]> next(count ? new Delivery[count] : nullptr);
    for (int i = 0; i < count && i < deliveryCount_; ++i) next[i] = deliveries_[i];
    delete[] deliveries_; deliveries_ = next.release(); deliveryCount_ = count;
}
void Truck::checkIndex(int index) const {
    if (index < 0 || index >= deliveryCount_) throw MyException("Нет города с таким индексом");
}
const std::string& Truck::getCity(int index) const { checkIndex(index); return deliveries_[index].city; }
void Truck::setCity(int index, const std::string& city) {
    checkIndex(index); validateText(city, "Город"); deliveries_[index].city = city;
}
double Truck::getHours(int index) const { checkIndex(index); return deliveries_[index].hours; }
void Truck::setHours(int index, double hours) {
    checkIndex(index); validatePositive(hours, "Время доставки"); deliveries_[index].hours = hours;
}
void Truck::print(std::ostream& out) const {
    out << "Автомобиль\nГод выпуска: " << year_ << "\nМарка: " << brand_
        << "\nМодель: " << model_ << "\nГорода доставки: " << deliveryCount_ << '\n';
    for (int i = 0; i < deliveryCount_; ++i)
        out << i + 1 << ". " << getCity(i) << " — " << getHours(i) << " ч.\n";
    printBase(out);
}
void Truck::save(std::ostream& out) const {
    out << type() << '\n' << year_ << '\n' << brand_ << '\n' << model_ << '\n' << deliveryCount_ << '\n';
    for (int i = 0; i < deliveryCount_; ++i) out << getCity(i) << '\n' << getHours(i) << '\n';
    saveBase(out);
}
void Truck::load(std::istream& in) {
    setYear(readInt(in, "Год выпуска")); setBrand(readText(in, "Марка")); setModel(readText(in, "Модель"));
    setDeliveryCount(readInt(in, "Количество городов доставки"));
    for (int i = 0; i < deliveryCount_; ++i) {
        setCity(i, readText(in, "Город " + std::to_string(i + 1)));
        setHours(i, readDouble(in, "Время доставки в часах"));
    }
    loadBase(in);
}
Transport* Truck::clone() const { return new Truck(*this); }
std::string Truck::type() const { return "TRUCK"; }
