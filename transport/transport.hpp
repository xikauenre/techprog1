#ifndef TRANSPORT_HPP
#define TRANSPORT_HPP
#include <iosfwd>
#include <string>
class Transport {
private:
    double cargoVolume_;
protected:
    void printBase(std::ostream& out) const;
    void saveBase(std::ostream& out) const;
    void loadBase(std::istream& in);
public:
    Transport();
    explicit Transport(double cargoVolume);
    Transport(const Transport& other);
    virtual ~Transport();
    double getCargoVolume() const;
    void setCargoVolume(double value);
    virtual void print(std::ostream& out) const = 0;
    virtual void save(std::ostream& out) const = 0;
    virtual void load(std::istream& in) = 0;
    virtual Transport* clone() const = 0;
    virtual std::string type() const = 0;
    friend std::ostream& operator<<(std::ostream& out, const Transport& item);
    friend std::istream& operator>>(std::istream& in, Transport& item);
};
#endif
