#include <iostream>
#include <string>

using namespace std;

class Product
{
private:
    string name_;
    double price_;
    int count_;

public:
    Product(const string &name, double price, int count)
        : name_(name), price_(price), count_(count)
    {
    }

    double total() const
    {
        return price_ * count_;
    }

    bool sell(int n)
    {
        if (n <= 0 || n > count_)
            return false;
        count_ -= n;
        return true;
    }

    bool restock(int n)
    {
        if (n <= 0)
            return false;
        count_ += n;
        return true;
    }

    void print() const
    {
        cout << "Товар: " << name_ << ", цена: " << price_
             << ", остаток: " << count_ << ", общая стоимость: " << total() << endl;
    }
};

void trySell(Product &product, int n)
{
    cout << "\nПродаём штук: " << n << endl;
    if (product.sell(n))
        cout << "Продажа прошла успешно\n";
    else
        cout << "Продажа не прошла: неверное количество или не хватает товара\n";
    product.print();
}

void tryRestock(Product &product, int n)
{
    cout << "\nПополняем на штук: " << n << endl;
    if (product.restock(n))
        cout << "Запасы пополнены\n";
    else
        cout << "Количество должно быть больше нуля\n";
    product.print();
}

int main()
{
    Product product("Клавиатура", 1500, 10);
    product.print();

    trySell(product, 3);
    trySell(product, 20);
    tryRestock(product, 15);
    trySell(product, 20);

    return 0;
}