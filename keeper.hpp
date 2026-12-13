#ifndef KEEPER_HPP
#define KEEPER_HPP
#include "transport/transport.hpp"
#include <string>
class Keeper {
private:
    Transport** items_;
    int size_;
    void clear();
    void checkIndex(int index) const;
    void appendOwned(Transport* item);
    void swap(Keeper& other) noexcept;
public:
    Keeper();
    explicit Keeper(const Transport& first);
    Keeper(const Keeper& other);
    ~Keeper();
    Keeper& operator=(const Keeper& other);
    Keeper& operator+(const Transport& item);
    Keeper& operator-(int index);
    int getSize() const;
    const Transport& getTransport(int index) const;
    void setTransport(int index, const Transport& item);
    void print() const;
    void save(const std::string& filename) const;
    void load(const std::string& filename);
};
#endif
