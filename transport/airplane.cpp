#include "airplane.hpp"
#include "../input.hpp"
#include <iostream>
Airplane::Airplane() : Transport(), aircraftType_(), name_(), length_(0), width_(0), height_(0), cities_() {
    std::cout << "Airplane: конструктор по умолчанию\n";
}
Airplane::Airplane(const std::string& aircraftType, const std::string& name, double length, double width, double height, const std::string& cities, double cargoVolume) : Transport(cargoVolume) {
    setAircraftType(aircraftType);
    setName(name);
    setLength(length);
    setWidth(width);
    setHeight(height);
    setCities(cities);
    std::cout << "Airplane: конструктор с параметрами\n";
}
Airplane::Airplane(const Airplane& other) : Transport(other), aircraftType_(other.aircraftType_), name_(other.name_), length_(other.length_), width_(other.width_), height_(other.height_), cities_(other.cities_) {
    std::cout << "Airplane: конструктор копирования\n";
}
Airplane::~Airplane() { std::cout << "Airplane: деструктор\n"; }
const std::string& Airplane::getAircraftType() const { return aircraftType_; }
void Airplane::setAircraftType(const std::string& value) {
    validateText(value, "Тип самолета");
    aircraftType_ = value;
}
const std::string& Airplane::getName() const { return name_; }
void Airplane::setName(const std::string& value) {
    validateText(value, "Наименование");
    name_ = value;
}
double Airplane::getLength() const { return length_; }
void Airplane::setLength(double value) {
    validatePositive(value, "Длина (м)");
    length_ = value;
}
double Airplane::getWidth() const { return width_; }
void Airplane::setWidth(double value) {
    validatePositive(value, "Ширина (м)");
    width_ = value;
}
double Airplane::getHeight() const { return height_; }
void Airplane::setHeight(double value) {
    validatePositive(value, "Высота (м)");
    height_ = value;
}
const std::string& Airplane::getCities() const { return cities_; }
void Airplane::setCities(const std::string& value) {
    validateText(value, "Посещаемые города (через запятую)");
    cities_ = value;
}
void Airplane::print(std::ostream& out) const {
    out << "Самолет\n";
    out << "Тип самолета: " << aircraftType_ << '\n';
    out << "Наименование: " << name_ << '\n';
    out << "Длина (м): " << length_ << '\n';
    out << "Ширина (м): " << width_ << '\n';
    out << "Высота (м): " << height_ << '\n';
    out << "Посещаемые города (через запятую): " << cities_ << '\n';
    printBase(out);
}
void Airplane::save(std::ostream& out) const {
    out << type() << '\n';
    out << aircraftType_ << '\n';
    out << name_ << '\n';
    out << length_ << '\n';
    out << width_ << '\n';
    out << height_ << '\n';
    out << cities_ << '\n';
    saveBase(out);
}
void Airplane::load(std::istream& in) {
    setAircraftType(readText(in, "Тип самолета"));
    setName(readText(in, "Наименование"));
    setLength(readDouble(in, "Длина (м)"));
    setWidth(readDouble(in, "Ширина (м)"));
    setHeight(readDouble(in, "Высота (м)"));
    setCities(readText(in, "Посещаемые города (через запятую)"));
    loadBase(in);
}
Transport* Airplane::clone() const { return new Airplane(*this); }
std::string Airplane::type() const { return "AIRPLANE"; }
