#include <cstddef>
#include <format>
#include <iostream>
#include <memory>
#include <print>
#include <string>

using std::format;
using std::println;
using std::string;
using price_t = unsigned int;

// вар 9
//
// Товар, велосипед, горный велосипед, самокат

class Product {
  private:
    price_t price;
    string product_name;
    long article_number;
    string manufacturer;

  public:
    Product(
        price_t price,
        string product_name,
        long article_number,
        string manufacturer
    )
        : price(price), product_name(product_name),
          article_number(article_number), manufacturer(manufacturer) {}

    virtual ~Product() = default;

    price_t get_price() const { return price; }
    string get_product_name() const { return product_name; }
    long get_article_number() const { return article_number; }
    string get_manufacturer() const { return manufacturer; }

    virtual string to_display_string() const;

    static Product read_from(std::istream &in) {
        price_t price;
        string name;
        long article;
        string manufacturer;

        std::print("Цена: ");
        in >> price;

        std::print("Наименование: ");
        std::getline(in >> std::ws, name);

        std::print("Артикул: ");
        in >> article;

        std::print("Производитель: ");
        std::getline(in >> std::ws, manufacturer);

        return Product(price, name, article, manufacturer);
    }
};

template <> struct std::formatter<Product> {
    constexpr auto parse(std::format_parse_context &ctx) { return ctx.begin(); }

    auto format(const Product &c, std::format_context &ctx) const {
        return std::format_to(
            ctx.out(),
            "Цена: {}\nНаименование: {}\nАртикул: {}\nПроизводитель: {}",
            c.get_price(),
            c.get_product_name(),
            c.get_article_number(),
            c.get_manufacturer()
        );
    }
};

string Product::to_display_string() const { return format("{}", *this); }

class Bicycle : public Product {
  private:
    unsigned long frame_size;
    size_t gear_count;
    bool suspension;

  public:
    Bicycle(
        price_t price,
        string product_name,
        long article_number,
        string manufacturer,
        size_t frame_size,
        size_t gear_count,
        bool suspension
    )
        : Product(price, product_name, article_number, manufacturer),
          frame_size(frame_size), gear_count(gear_count),
          suspension(suspension) {}

    Bicycle(
        Product product,
        size_t frame_size,
        size_t gear_count,
        bool suspension
    )
        : Product(product), frame_size(frame_size), gear_count(gear_count),
          suspension(suspension) {}

    unsigned long get_frame_size() const { return frame_size; }
    size_t get_gear_count() const { return gear_count; }
    bool has_suspension() const { return suspension; }

    string to_display_string() const override {
        auto hs = "Нет";
        if (suspension) {
            hs = "Да";
        }

        return Product::to_display_string() +
               format(
                   "\nРазмер рамы (мм): {}\nКоличесво передач: {}\nЕсть "
                   "подвеска: {}",
                   frame_size,
                   gear_count,
                   hs
               );
    }

    static Bicycle read_from(std::istream &in) {
        Product product = Product::read_from(in);

        size_t frame_size;
        size_t gear_count;
        bool suspension;

        std::print("Размер рамы (мм): ");
        in >> frame_size;

        std::print("Количество передач: ");
        in >> gear_count;

        std::print("Есть подвеска (1/0): ");
        in >> suspension;

        return Bicycle(product, frame_size, gear_count, suspension);
    }
};

class MountainBicycle : public Bicycle {
  private:
    unsigned long tire_width;

  public:
    MountainBicycle(
        price_t price,
        string product_name,
        long article_number,
        string manufacturer,
        size_t frame_size,
        size_t gear_count,
        bool has_suspension,
        unsigned long tire_width
    )
        : Bicycle(
              price,
              product_name,
              article_number,
              manufacturer,
              frame_size,
              gear_count,
              has_suspension
          ),
          tire_width(tire_width) {}

    MountainBicycle(Bicycle bicycle, unsigned long tire_width)
        : Bicycle(bicycle), tire_width(tire_width) {}

    unsigned long get_tire_width() const { return tire_width; }
    string to_display_string() const override {
        return Bicycle::to_display_string() +
               format("\nШирина покрышки (мм): {}", tire_width);
    }

    static MountainBicycle read_from(std::istream &in) {
        Bicycle bicycle = Bicycle::read_from(in);

        unsigned long tire_width;
        std::print("Ширина покрышек (мм): ");
        in >> tire_width;

        return MountainBicycle(bicycle, tire_width);
    }
};

class Scooter : public Product {
  private:
    unsigned long max_load;
    bool foldable;

  public:
    Scooter(
        price_t price,
        string product_name,
        long article_number,
        string manufacturer,
        unsigned long max_load,
        bool foldable
    )
        : Product(price, product_name, article_number, manufacturer),
          max_load(max_load), foldable(foldable) {}

    Scooter(Product product, unsigned long max_load, bool foldable)
        : Product(product), max_load(max_load), foldable(foldable) {}

    unsigned long get_max_load() { return max_load; }
    bool is_foldable() { return foldable; }

    string to_display_string() const override {
        auto fld = "Нет";
        if (foldable) {
            fld = "Да";
        }

        return Product::to_display_string() +
               format(
                   "\nМаксимальная загрузка (гр): {}\nСкладной: {}",
                   max_load,
                   fld
               );
    }

    static Scooter read_from(std::istream &in) {
        Product product = Product::read_from(in);

        unsigned long max_load;
        bool foldable;

        std::cout << "Максимальная нагрузка (гр): ";
        in >> max_load;

        std::cout << "Складной (1/0): ";
        in >> foldable;

        return Scooter(product, max_load, foldable);
    }
};

int main() {
    std::cout << "Выберите товар:\n"
                 "1. Товар\n"
                 "2. Велосипед\n"
                 "3. Горный велосипед\n"
                 "4. Самокат\n"
                 "> ";

    int choice;
    std::cin >> choice;

    std::unique_ptr<Product> item;

    switch (choice) {
    case 1:
        item = std::make_unique<Product>(Product::read_from(std::cin));
        break;

    case 2:
        item = std::make_unique<Bicycle>(Bicycle::read_from(std::cin));
        break;

    case 3:
        item = std::make_unique<MountainBicycle>(
            MountainBicycle::read_from(std::cin)
        );
        break;

    case 4:
        item = std::make_unique<Scooter>(Scooter::read_from(std::cin));
        break;

    default:
        std::cout << "Неизвестный тип товара\n";
        return 1;
    }

    println(
        "----------------------------------------\n"
        "Вы ввели товар: \n"
        "{}",
        item->to_display_string()
    );
}
