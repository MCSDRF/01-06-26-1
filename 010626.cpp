#include <iostream>
#include <string>
#include <cmath>

using namespace std;

// Абстрактный базовый класс Транспортное средство
// protected - доступно в этом классе и в классах-наследниках
class Vehicle {
protected:
    string name;           // Название транспорта
    double speed;          // Скорость в км/ч
    double passengerCost;  // Стоимость перевозки одного пассажира за 1 км (руб)
    double cargoCost;      // Стоимость перевозки 1 кг груза за 1 км (руб)

public:
    // Конструктор - вызывается при создании объекта
    // Инициализирует все поля класса через список инициализации
    Vehicle(string n, double s, double pCost, double cCost)
        : name(n), speed(s), passengerCost(pCost), cargoCost(cCost) {
    }

    // Виртуальный деструктор - нужен для правильного удаления объектов-наследников
    // Обязателен при использовании полиморфизма
    virtual ~Vehicle() {}

    // Чисто виртуальные функции (обозначены = 0)
    // Делают класс абстрактным - нельзя создать объект Vehicle
    // Каждый наследник ОБЯЗАН переопределить эти функции
    virtual double calculateTime(double distance) = 0;              // Расчет времени в пути
    virtual double calculatePassengerCost(double distance, int passengers) = 0;  // Стоимость пассажиров
    virtual double calculateCargoCost(double distance, double weight) = 0;       // Стоимость груза

    // Обычный виртуальный метод - его можно переопределить, но не обязательно
    // Выводит общую информацию о транспорте
    virtual void showInfo() {
        cout << "Transport: " << name << endl;
        cout << "Skorost: " << speed << " km/h" << endl;
    }
};

// Класс Автомобиль - наследуется от Vehicle
// Знак ":" означает наследование, public - тип наследования
class Car : public Vehicle {
private:
    double fuelConsumption;  // Расход топлива в литрах на 100 км
    double fuelPrice;        // Цена одного литра топлива в рублях

public:
    // Конструктор Car вызывает конструктор Vehicle через список инициализации
    // Затем инициализирует свои поля
    Car(string n, double s, double pCost, double cCost, double fuelCons, double fuelPr)
        : Vehicle(n, s, pCost, cCost), fuelConsumption(fuelCons), fuelPrice(fuelPr) {
    }

    // override - проверяет, что мы действительно переопределяем виртуальную функцию из базового класса
    // Расчет времени по формуле: время = расстояние / скорость
    double calculateTime(double distance) override {
        return distance / speed;
    }

    // Расчет стоимости перевозки пассажиров: расстояние * цена_за_пассажира * количество_пассажиров
    double calculatePassengerCost(double distance, int passengers) override {
        return distance * passengerCost * passengers;
    }

    // Расчет стоимости перевозки груза: расстояние * цена_за_кг * вес_груза
    double calculateCargoCost(double distance, double weight) override {
        return distance * cargoCost * weight;
    }

    // Дополнительный метод - уникален для автомобиля
    // Рассчитывает стоимость потраченного топлива
    double calculateFuelCost(double distance) {
        double fuelNeeded = (fuelConsumption * distance) / 100.0;  // Сколько литров нужно на расстояние
        return fuelNeeded * fuelPrice;  // Стоимость = литры * цена_литра
    }

    // Переопределяем метод showInfo - сначала вызываем родительский, потом добавляем свое
    void showInfo() override {
        Vehicle::showInfo();  // Вызов метода из класса Vehicle
        cout << "Rashod topliva: " << fuelConsumption << " l/100km" << endl;
        cout << "Cena topliva: " << fuelPrice << " rub/l" << endl;
    }
};

// Класс Велосипед - наследуется от Vehicle
class Bicycle : public Vehicle {
public:
    // Конструктор - передает все параметры в конструктор Vehicle
    Bicycle(string n, double s, double pCost, double cCost)
        : Vehicle(n, s, pCost, cCost) {
    }

    // Расчет времени - формула та же, что у автомобиля
    double calculateTime(double distance) override {
        return distance / speed;
    }

    // Переопределяем расчет стоимости пассажиров с проверкой ограничений
    double calculatePassengerCost(double distance, int passengers) override {
        // Велосипед может перевозить только 1 пассажира (водителя)
        if (passengers > 1) {
            cout << "PREEDUPREZHDENIE: velosiped mozhet perevozit tolko 1 passazhira!" << endl;
            return distance * passengerCost;  // Считаем только за одного
        }
        return distance * passengerCost * passengers;
    }

    // Переопределяем расчет стоимости груза с проверкой ограничений
    double calculateCargoCost(double distance, double weight) override {
        // Велосипед не может перевозить груз тяжелее 20 кг
        if (weight > 20) {
            cout << "PREEDUPREZHDENIE: velosiped ne mozhet perevozit gruz tyazhelee 20 kg!" << endl;
            return 0;  // Груз не перевозится - стоимость 0
        }
        return distance * cargoCost * weight;
    }
};

// Класс Повозка (лошадиная повозка) - наследуется от Vehicle
class Cart : public Vehicle {
private:
    int horses;  // Количество лошадей в упряжке

public:
    // Конструктор - вызывает Vehicle и инициализирует поле horses
    Cart(string n, double s, double pCost, double cCost, int h)
        : Vehicle(n, s, pCost, cCost), horses(h) {
    }

    // Расчет времени с учетом отдыха лошадей
    // floor - округление вниз (из библиотеки cmath)
    double calculateTime(double distance) override {
        // Лошади отдыхают каждые 50 км по 2 часа
        double restTime = floor(distance / 50) * 2.0; // 2 часа отдыха за каждые полные 50 км
        return (distance / speed) + restTime;  // Время движения + время отдыха
    }

    // Стоимость пассажиров - без ограничений
    double calculatePassengerCost(double distance, int passengers) override {
        return distance * passengerCost * passengers;
    }

    // Стоимость груза - без ограничений
    double calculateCargoCost(double distance, double weight) override {
        return distance * cargoCost * weight;
    }

    // Переопределяем showInfo - добавляем количество лошадей
    void showInfo() override {
        Vehicle::showInfo();
        cout << "Kolichestvo loshadey: " << horses << endl;
    }
};

// Функция демонстрации работы транспорта
// Принимает указатель на базовый класс Vehicle - это и есть полиморфизм
// Может работать с любым наследником (Car, Bicycle, Cart)
void demonstrateTransport(Vehicle* vehicle, double distance, int passengers, double cargoWeight) {
    cout << "\nRaschet dlya" << endl;
    vehicle->showInfo();  // Полиморфный вызов - вызовется нужная версия showInfo

    double time = vehicle->calculateTime(distance);  // Полиморфный вызов calculateTime
    cout << "Vremya v puti na rasstoyanie " << distance << " km: " << time << " chasov" << endl;

    double passengerCost = vehicle->calculatePassengerCost(distance, passengers);  // Полиморфный вызов
    cout << "Stoimost perevozki " << passengers << " passazhirov: " << passengerCost << " rub" << endl;

    double cargoCost = vehicle->calculateCargoCost(distance, cargoWeight);  // Полиморфный вызов
    cout << "Stoimost perevozki gruza " << cargoWeight << " kg: " << cargoCost << " rub" << endl;
}

int main() {
    cout << "zadanie 1" << endl;

    // Создание объектов всех трех типов транспорта
    // Car - с параметрами: название, скорость, цена_пассажира, цена_груза, расход_топлива, цена_топлива
    Car car("Toyota Camry", 90.0, 1.5, 0.5, 8.5, 50.0);

    // Bicycle - велосипед бесплатный (цена 0 для пассажира и груза)
    Bicycle bike("GT Avalanche", 20.0, 0.0, 0.0);

    // Cart - повозка: название, скорость, цена_пассажира, цена_груза, количество_лошадей
    Cart cart("Konaya povozka", 15.0, 0.5, 0.3, 2);

    // Демонстрация работы через указатель на базовый класс (полиморфизм)
    // Берем адреса объектов (&) и передаем в функцию
    demonstrateTransport(&car, 200, 3, 100);    // Автомобиль: 200 км, 3 пассажира, 100 кг груза
    demonstrateTransport(&bike, 50, 1, 15);      // Велосипед: 50 км, 1 пассажир, 15 кг груза
    demonstrateTransport(&cart, 100, 4, 200);    // Повозка: 100 км, 4 пассажира, 200 кг груза

    return 0;  // Успешное завершение программы
}