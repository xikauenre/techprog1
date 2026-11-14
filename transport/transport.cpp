#include "transport.hpp"
#include "../input.hpp"
#include <iostream>
Transport::Transport() : cargoVolume_(0) { std::cout << "Transport: конструктор по умолчанию\n"; }
Transport::Transport(double cargoVolume) : cargoVolume_(0) {
    setCargoVolume(cargoVolume);
    std::cout << "Transport: конструктор с параметрами\n";
}
Transport::Transport(const Transport& other) : cargoVolume_(other.cargoVolume_) {
    std::cout << "Transport: конструктор копирования\n";
}
Transport::~Transport() { std::cout << "Transport: деструктор\n"; }
double Transport::getCargoVolume() const { return cargoVolume_; }
void Transport::setCargoVolume(double value) {
    validateNonnegative(value, "Объем груза");
    cargoVolume_ = value;
}
void Transport::printBase(std::ostream& out) const { out << "Объем груза (м3): " << cargoVolume_ << '\n'; }
void Transport::saveBase(std::ostream& out) const { out << cargoVolume_ << '\n'; }
void Transport::loadBase(std::istream& in) { setCargoVolume(readDouble(in, "Объем груза (м3)")); }
std::ostream& operator<<(std::ostream& out, const Transport& item) { item.print(out); return out; }
std::istream& operator>>(std::istream& in, Transport& item) { item.load(in); return in; }
