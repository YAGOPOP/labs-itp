#include <cstddef>
#include <format>
#include <string>

using std::format;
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
            "Нефтегазовая компания: {}"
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

int main() {}
