#include <iostream>
#include <string>

class Automobile {
protected:
    std::string model;
    int max_speed;

public:
    Automobile(const std::string& m, int s) : model(m), max_speed(s) {}

    virtual void dynamic_print() const {
        std::cout << "Model: " << model << ", Max speed: " << max_speed << " km/h";
    }

    void static_print() const {
        std::cout << "Static print: Model=" << model << ", speed=" << max_speed;
    }

    virtual ~Automobile() {
        std::cout << "Automobile object destroyed" << std::endl;
    }
};

class Truck : public Automobile {
private:
    double load_capacity;

public:
    Truck(const std::string& m, int s, double cap)
        : Automobile(m, s), load_capacity(cap) {
    }

    void dynamic_print() const override {
        Automobile::dynamic_print();
        std::cout << ", Load capacity: " << load_capacity << " tons";
    }

    void static_print() const {
        Automobile::static_print();
        std::cout << ", Load capacity (static): " << load_capacity << " tons";
    }

    ~Truck() {
        std::cout << "Truck object destroyed" << std::endl;
    }
};

int main() {
    Automobile car("Nissan Z", 250);
    Truck truck("Volvo FH16", 120, 20.0);

    std::cout << "=== Direct calls ===" << std::endl;
    car.dynamic_print();
    std::cout << std::endl;
    truck.dynamic_print();
    std::cout << std::endl;
    truck.static_print();
    std::cout << std::endl;

    std::cout << "\n=== Static polymorphism ===" << std::endl;
    Automobile* ptr;
    ptr = &car;
    std::cout << "Pointer to Automobile -> Automobile: ";
    ptr->static_print();
    std::cout << std::endl;
    ptr = &truck;
    std::cout << "Pointer to Automobile -> Truck: ";
    ptr->static_print();
    std::cout << std::endl;

    std::cout << "\n=== Dynamic polymorphism ===" << std::endl;
    ptr = &car;
    std::cout << "Pointer to Automobile -> Automobile: ";
    ptr->dynamic_print();
    std::cout << std::endl;
    ptr = &truck;
    std::cout << "Pointer to Automobile -> Truck: ";
    ptr->dynamic_print();
    std::cout << std::endl;

    std::cout << "\nIf 'virtual' is removed from Automobile::dynamic_print(), "
        << "the last call would also execute the base version.\n";

    std::cout << "\n=== End of demonstration ===" << std::endl;
    return 0;
}