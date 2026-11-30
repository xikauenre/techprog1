#ifndef TRUCK_HPP
#define TRUCK_HPP
#include "transport.hpp"
class Truck : public Transport {
private:
    struct Delivery {
        std::string city;
        double hours = 0;
    };
    int year_;
    std::string brand_;
    std::string model_;
    Delivery* deliveries_;
    int deliveryCount_;
    void checkIndex(int index) const;
public:
    Truck();
    Truck(int year, const std::string& brand, const std::string& model,
          double cargoVolume, int count, const std::string* cities, const double* hours);
    Truck(const Truck& other);
    Truck& operator=(const Truck& other);
    ~Truck() override;
    int getYear() const;
    void setYear(int value);
    const std::string& getBrand() const;
    void setBrand(const std::string& value);
    const std::string& getModel() const;
    void setModel(const std::string& value);
    int getDeliveryCount() const;
    void setDeliveryCount(int count);
    const std::string& getCity(int index) const;
    void setCity(int index, const std::string& city);
    double getHours(int index) const;
    void setHours(int index, double hours);
    void print(std::ostream& out) const override;
    void save(std::ostream& out) const override;
    void load(std::istream& in) override;
    Transport* clone() const override;
    std::string type() const override;
};
#endif
