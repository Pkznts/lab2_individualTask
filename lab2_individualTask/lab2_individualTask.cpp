#include "pch.h"

using namespace System;
using namespace System::Collections::Generic;

// Интерфейс стратегии скидки
public interface class IDiscountStrategy {
    property String^ Name { String^ get(); }
    double ApplyDiscount(double originalPrice);
    bool CanApply(double originalPrice);
};

// Процентная скидка
public ref class PercentDiscount : public IDiscountStrategy {
private:
    double percent;
public:
    PercentDiscount(double percent) : percent(percent) {}

    virtual property String^ Name {
        String^ get() { return String::Format("Процентная скидка ({0}%)", percent); }
    }

    virtual double ApplyDiscount(double originalPrice) override {
        return originalPrice * (1 - percent / 100.0);
    }

    virtual bool CanApply(double originalPrice) override {
        return originalPrice > 0 && percent >= 0 && percent <= 100;
    }
};

// Фиксированная скидка
public ref class FixedDiscount : public IDiscountStrategy {
private:
    double amount;
public:
    FixedDiscount(double amount) : amount(amount) {}

    virtual property String^ Name {
        String^ get() { return String::Format("Фиксированная скидка ({0:F2})", amount); }
    }

    virtual double ApplyDiscount(double originalPrice) override {
        return Math::Max(0.0, originalPrice - amount);
    }

    virtual bool CanApply(double originalPrice) override {
        return originalPrice >= amount && amount >= 0;
    }
};

// Пороговая скидка
public ref class ThresholdDiscount : public IDiscountStrategy {
private:
    double threshold;
    double discountPercent;
public:
    ThresholdDiscount(double threshold, double discountPercent)
        : threshold(threshold), discountPercent(discountPercent) {
    }

    virtual property String^ Name {
        String^ get() {
            return String::Format("Пороговая скидка (от {0:F2} -> {1}%)", threshold, discountPercent);
        }
    }

    virtual double ApplyDiscount(double originalPrice) override {
        if (originalPrice >= threshold) {
            return originalPrice * (1 - discountPercent / 100.0);
        }
        return originalPrice;
    }

    virtual bool CanApply(double originalPrice) override {
        return originalPrice > 0 && threshold >= 0 && discountPercent >= 0 && discountPercent <= 100;
    }
};

// Класс товара
public ref class Product {
public:
    property String^ Name;
    property double Price;

    Product(String^ name, double price) {
        this->Name = name;
        this->Price = price;
    }
};

// Главный класс программы
public ref class DiscountManager {
private:
    List<Product^>^ products;
    List<IDiscountStrategy^>^ strategies;

public:
    DiscountManager() {
        products = gcnew List<Product^>();
        strategies = gcnew List<IDiscountStrategy^>();
    }

    void AddProduct(String^ name, double price) {
        products->Add(gcnew Product(name, price));
    }

    void AddStrategy(IDiscountStrategy^ strategy) {
        strategies->Add(strategy);
    }

    void Run() {
        Console::WriteLine("=== СИСТЕМА УПРАВЛЕНИЯ СКИДКАМИ ===");
        Console::WriteLine();

        bool running = true;
        while (running) {
            ShowMenu();
            String^ choice = Console::ReadLine();

            switch (Convert::ToInt32(choice)) {
            case 1: AddProductInteractive(); break;
            case 2: AddStrategyInteractive(); break;
            case 3: ApplyDiscounts(); break;
            case 4: running = false; break;
            default:
                Console::WriteLine("Неверный выбор!");
                break;
            }
        }
    }

private:
    void ShowMenu() {
        Console::WriteLine("\n=== ГЛАВНОЕ МЕНЮ ===");
        Console::WriteLine("1. Добавить товар");
        Console::WriteLine("2. Добавить стратегию скидки");
        Console::WriteLine("3. Применить скидки и показать результаты");
        Console::WriteLine("4. Выход");
        Console::Write("Выберите действие: ");
    }

    void AddProductInteractive() {
        Console::WriteLine("\n--- Добавление товара ---");
        Console::Write("Введите название товара: ");
        String^ name = Console::ReadLine();

        Console::Write("Введите цену товара: ");
        double price = Convert::ToDouble(Console::ReadLine());

        AddProduct(name, price);

        Console::WriteLine("Товар успешно добавлен!");
    }

    void AddStrategyInteractive() {
        Console::WriteLine("\n--- Добавление стратегии скидки ---");
        Console::WriteLine("1. Процентная скидка");
        Console::WriteLine("2. Фиксированная скидка");
        Console::WriteLine("3. Пороговая скидка");
        Console::Write("Выберите тип скидки: ");

        int choice = Convert::ToInt32(Console::ReadLine());

        switch (choice) {
        case 1: {
            Console::Write("Введите процент скидки: ");
            double percent = Convert::ToDouble(Console::ReadLine());
            AddStrategy(gcnew PercentDiscount(percent));
            break;
        }
        case 2: {
            Console::Write("Введите фиксированную сумму скидки: ");
            double amount = Convert::ToDouble(Console::ReadLine());
            AddStrategy(gcnew FixedDiscount(amount));
            break;
        }
        case 3: {
            Console::Write("Введите пороговую сумму: ");
            double threshold = Convert::ToDouble(Console::ReadLine());
            Console::Write("Введите процент скидки после порога: ");
            double discountPercent = Convert::ToDouble(Console::ReadLine());
            AddStrategy(gcnew ThresholdDiscount(threshold, discountPercent));
            break;
        }
        default:
            Console::WriteLine("Неверный выбор!");
            return;
        }

        Console::WriteLine("Стратегия успешно добавлена!");
    }

    void ApplyDiscounts() {
        if (products->Count == 0 || strategies->Count == 0) {
            Console::WriteLine("Добавьте хотя бы один товар и одну стратегию!");
            return;
        }

        Console::WriteLine("\n=== РЕЗУЛЬТАТЫ ПРИМЕНЕНИЯ СКИДОК ===");

        List<String^>^ warnings = gcnew List<String^>();

        // Заголовок таблицы
        Console::WriteLine();
        Console::WriteLine("{0,-15} {1,-12} {2,-20} {3,-20} {4,-20}",
            "Товар", "Исходная", "Процентная", "Фиксированная", "Пороговая");
        Console::WriteLine(gcnew String('-', 90));

        for each (Product ^ product in products) {
            Console::Write("{0,-15} {1,-12:F2}", product->Name, product->Price);

            for each (IDiscountStrategy ^ strategy in strategies) {
                if (strategy->CanApply(product->Price)) {
                    double discounted = strategy->ApplyDiscount(product->Price);
                    Console::Write(" {0,-20}", String::Format("{0:F2}", discounted));
                }
                else {
                    Console::Write(" {0,-20}", "Не применима");
                    warnings->Add(String::Format("{0}: {1} не применима",
                        product->Name, strategy->Name));
                }
            }
            Console::WriteLine();
        }

        // Вывод предупреждений
        if (warnings->Count > 0) {
            Console::WriteLine("\n=== ПРЕДУПРЕЖДЕНИЯ ===");
            for each (String ^ warning in warnings) {
                Console::WriteLine("- {0}", warning);
            }
        }
    }
};

int main(array<System::String^>^ args) {
    // Создаем менеджер скидок
    DiscountManager^ manager = gcnew DiscountManager();

    // Запускаем программу
    manager->Run();

    Console::WriteLine("\nПрограмма завершена. Нажмите любую клавишу...");
    Console::ReadKey();

    return 0;
}