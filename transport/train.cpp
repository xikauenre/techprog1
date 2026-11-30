#include "train.hpp"
#include "../input.hpp"
#include <iostream>
Train::Train() : Transport(), name_(), year_(0), route_(), wagonCount_(0) {
    std::cout << "Train: конструктор по умолчанию\n";
}
Train::Train(const std::string& name, int year, const std::string& route, int wagonCount, double cargoVolume) : Transport(cargoVolume) {
    setName(name);
    setYear(year);
    setRoute(route);
    setWagonCount(wagonCount);
    std::cout << "Train: конструктор с параметрами\n";
}
Train::Train(const Train& other) : Transport(other), name_(other.name_), year_(other.year_), route_(other.route_), wagonCount_(other.wagonCount_) {
    std::cout << "Train: конструктор копирования\n";
}
Train::~Train() { std::cout << "Train: деструктор\n"; }
const std::string& Train::getName() const { return name_; }
void Train::setName(const std::string& value) {
    validateText(value, "Наименование");
    name_ = value;
}
int Train::getYear() const { return year_; }
void Train::setYear(int value) {
    validatePositive(value, "Год выпуска");
    year_ = value;
}
const std::string& Train::getRoute() const { return route_; }
void Train::setRoute(const std::string& value) {
    validateText(value, "Полный маршрут");
    route_ = value;
}
int Train::getWagonCount() const { return wagonCount_; }
void Train::setWagonCount(int value) {
    validatePositive(value, "Количество вагонов");
    wagonCount_ = value;
}
void Train::print(std::ostream& out) const {
    out << "Поезд\n";
    out << "Наименование: " << name_ << '\n';
    out << "Год выпуска: " << year_ << '\n';
    out << "Полный маршрут: " << route_ << '\n';
    out << "Количество вагонов: " << wagonCount_ << '\n';
    printBase(out);
}
void Train::save(std::ostream& out) const {
    out << type() << '\n';
    out << name_ << '\n';
    out << year_ << '\n';
    out << route_ << '\n';
    out << wagonCount_ << '\n';
    saveBase(out);
}
void Train::load(std::istream& in) {
    setName(readText(in, "Наименование"));
    setYear(readInt(in, "Год выпуска"));
    setRoute(readText(in, "Полный маршрут"));
    setWagonCount(readInt(in, "Количество вагонов"));
    loadBase(in);
}
Transport* Train::clone() const { return new Train(*this); }
std::string Train::type() const { return "TRAIN"; }
