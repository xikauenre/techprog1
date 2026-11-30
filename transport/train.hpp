#ifndef TRAIN_HPP
#define TRAIN_HPP
#include "transport.hpp"
class Train : public Transport {
private:
    std::string name_;
    int year_;
    std::string route_;
    int wagonCount_;
public:
    Train();
    Train(const std::string& name, int year, const std::string& route, int wagonCount, double cargoVolume);
    Train(const Train& other);
    ~Train() override;
    const std::string& getName() const;
    void setName(const std::string& value);
    int getYear() const;
    void setYear(int value);
    const std::string& getRoute() const;
    void setRoute(const std::string& value);
    int getWagonCount() const;
    void setWagonCount(int value);
    void print(std::ostream& out) const override;
    void save(std::ostream& out) const override;
    void load(std::istream& in) override;
    Transport* clone() const override;
    std::string type() const override;
};
#endif
