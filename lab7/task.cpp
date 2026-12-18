#include <cstddef>
#include <format>
#include <iostream>
#include <print>
#include <string>

using std::format;
using std::print;
using std::println;
using std::string;

// Организация, страховая компания, нефтегазовая компания, завод

class IName {
  public:
    virtual string get_name() const = 0;
    virtual ~IName() = default;
};

class IStaff {
  public:
    virtual size_t get_employee_count() const = 0;
    virtual ~IStaff() = default;
};

class IGetDisplayString {
  public:
    virtual string get_display_string() const = 0;
    virtual ~IGetDisplayString() = default;
};

class Organization : public IName, public IStaff, public IGetDisplayString {
  protected:
    string name;
    size_t employee_count;

  public:
    Organization(string n, size_t ec) : name(n), employee_count(ec) {}

    string get_name() const override { return name; }

    size_t get_employee_count() const override { return employee_count; }

    virtual string get_display_string() const override = 0;
};

class InsuranceCompany : public Organization {
  private:
    size_t insured_cliencts_count;

  public:
    InsuranceCompany(string n, size_t ec, size_t icc)
        : Organization(n, ec), insured_cliencts_count(icc) {}

    string get_display_string() const override {
        return format(
            "Cтраховая компания: {}"
            "\n"
            "Сотрудников: {}"
            "\n"
            "Застрахованных клиентов: {}"
            "\n",
            name,
            employee_count,
            insured_cliencts_count
        );
    }
};

class OilGasCompany : public Organization {
  private:
    size_t gas_stations_count;

  public:
    OilGasCompany(string n, size_t ec, size_t gsc)
        : Organization(n, ec), gas_stations_count(gsc) {}

    string get_display_string() const override {
        return format(
            "Нефтегазовая компания: {}"
            "\n"
            "Сотрудников: {}"
            "\n"
            "Заправочных станций: {}"
            "\n",
            name,
            employee_count,
            gas_stations_count
        );
    }
};

class Factory : public Organization {
  private:
    size_t turning_machine_count;

  public:
    Factory(string n, size_t ec, size_t tmc)
        : Organization(n, ec), turning_machine_count(tmc) {}

    string get_display_string() const override {
        return format(
            "Завод: {}"
            "\n"
            "Сотрудников: {}"
            "\n"
            "Токарных станков: {}"
            "\n",
            name,
            employee_count,
            turning_machine_count
        );
    }
};

void show(const Organization &org) { println("{}", org.get_display_string()); }

int main() {
    string insurance_name, oil_name, factory_name;

    size_t insurance_staff, clients;
    size_t oil_staff, stations;
    size_t factory_staff, machines;

    println("Страховая компания:");
    print("    Название: ");
    std::getline(std::cin >> std::ws, insurance_name);
    print("    Количество сотрудников: ");
    std::cin >> insurance_staff;
    print("    Количество клиентов: ");
    std::cin >> clients;

    println("Нефтегазовая компания:");
    print("    Название: ");
    std::getline(std::cin >> std::ws, oil_name);
    print("    Количество сотрудников: ");
    std::cin >> oil_staff;
    print("    Количество заправочных станций: ");
    std::cin >> stations;

    println("Завод:");
    print("    Название: ");
    std::getline(std::cin >> std::ws, factory_name);
    print("    Количество сотрудников: ");
    std::cin >> factory_staff;
    print("    Количество токарных станков: ");
    std::cin >> machines;

    InsuranceCompany insurance(insurance_name, insurance_staff, clients);

    OilGasCompany oil(oil_name, oil_staff, stations);

    Factory factory(factory_name, factory_staff, machines);

    std::cout << "\n=== Информация об организациях ===\n";

    show(insurance);
    show(oil);
    show(factory);
}
