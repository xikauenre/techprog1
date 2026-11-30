#ifndef AIRPLANE_HPP
#define AIRPLANE_HPP
#include "transport.hpp"
class Airplane : public Transport {
private:
    std::string aircraftType_;
    std::string name_;
    double length_;
    double width_;
    double height_;
    std::string cities_;
public:
    Airplane();
    Airplane(const std::string& aircraftType, const std::string& name, double length, double width, double height, const std::string& cities, double cargoVolume);
    Airplane(const Airplane& other);
    ~Airplane() override;
    const std::string& getAircraftType() const;
    void setAircraftType(const std::string& value);
    const std::string& getName() const;
    void setName(const std::string& value);
    double getLength() const;
    void setLength(double value);
    double getWidth() const;
    void setWidth(double value);
    double getHeight() const;
    void setHeight(double value);
    const std::string& getCities() const;
    void setCities(const std::string& value);
    void print(std::ostream& out) const override;
    void save(std::ostream& out) const override;
    void load(std::istream& in) override;
    Transport* clone() const override;
    std::string type() const override;
};
#endif
