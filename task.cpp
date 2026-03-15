#include <iostream>
#include <string>

using namespace std;

class Engine
{
public:
  string type;
  int power;

  Engine()
  {
    type = "";
    power = 0;
  }

  Engine(string t, int p)
  {
    type = t;
    power = p;
  }
};

class Car
{
public:
  string brand;
  string model;
  string color;
  Engine engine;

  string *options;
  int optionCount;

  double price;

  Car()
  {
    options = NULL;
    optionCount = 0;
    price = 0;
  }

  Car(const Car &other)
  {
    brand = other.brand;
    model = other.model;
    color = other.color;
    engine = other.engine;
    price = other.price;

    optionCount = other.optionCount;
    options = new string[optionCount];

    for (int i = 0; i < optionCount; i++)
      options[i] = other.options[i];
  }

  virtual ~Car()
  {
    delete[] options;
  }

  void addOption(string opt)
  {
    string *newOptions = new string[optionCount + 1];

    for (int i = 0; i < optionCount; i++)
      newOptions[i] = options[i];

    newOptions[optionCount] = opt;

    delete[] options;
    options = newOptions;
    optionCount++;
  }

  virtual Car *clone() = 0;

  virtual void print()
  {
    cout << brand << " " << model << endl;
    cout << "Color: " << color << endl;
    cout << "Engine: " << engine.type << " " << engine.power << " hp" << endl;

    cout << "Options: ";
    for (int i = 0; i < optionCount; i++)
      cout << options[i] << " ";
    cout << endl;

    cout << "Price: " << price << endl;
    cout << endl;
  }
};

class Sedan : public Car
{
public:
  Car *clone()
  {
    return new Sedan(*this);
  }
};

class SUV : public Car
{
public:
  Car *clone()
  {
    return new SUV(*this);
  }
};

class ElectricCar : public Car
{
public:
  Car *clone()
  {
    return new ElectricCar(*this);
  }
};

class PrototypeRegistry
{
private:
  Car *cars[10];
  string names[10];
  int count;

  static PrototypeRegistry *instance;

  PrototypeRegistry()
  {
    count = 0;
  }

public:
  static PrototypeRegistry *getInstance()
  {
    if (instance == NULL)
      instance = new PrototypeRegistry();

    return instance;
  }

  void add(string name, Car *car)
  {
    names[count] = name;
    cars[count] = car;
    count++;
  }

  Car *create(string name)
  {
    for (int i = 0; i < count; i++)
    {
      if (names[i] == name)
        return cars[i]->clone();
    }
    return NULL;
  }
};

PrototypeRegistry *PrototypeRegistry::instance = NULL;

int main()
{
  PrototypeRegistry *registry = PrototypeRegistry::getInstance();

  Sedan *sedan = new Sedan();
  sedan->brand = "Toyota";
  sedan->model = "Camry";
  sedan->color = "White";
  sedan->engine = Engine("Petrol", 150);
  sedan->addOption("Air кондиционер");
  sedan->price = 25000;

  registry->add("sedan_basic", sedan);

  SUV *suv = new SUV();
  suv->brand = "BMW";
  suv->model = "X5";
  suv->color = "Black";
  suv->engine = Engine("Diesel", 300);
  suv->addOption("Leather");
  suv->addOption("Panorama roof");
  suv->price = 60000;

  registry->add("suv_luxury", suv);

  ElectricCar *ev = new ElectricCar();
  ev->brand = "Tesla";
  ev->model = "Model 3";
  ev->color = "White";
  ev->engine = Engine("Electric", 280);
  ev->addOption("Autopilot");
  ev->price = 45000;

  registry->add("ev_standard", ev);

  Car *car1 = registry->create("sedan_basic");
  car1->color = "Red";
  car1->addOption("Sport wheels");
  car1->engine.power = 180;

  Car *car2 = registry->create("suv_luxury");
  car2->color = "Blue";
  car2->engine.power = 320;

  Car *car3 = registry->create("ev_standard");
  car3->addOption("Premium audio");

  car1->print();
  car2->print();
  car3->print();
}