#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <semaphore>
#include <string>
using namespace std;

class Car{
	string model;
	string number;
	string color;
public:
	Car() {};
	Car(string m, string n, string c)
	{
		model = m;
		number = n;
		color = c;
	}
	string GetModel() const
	{
		return model;
	}
	string GetNumber() const
	{
		return number;
	}
	string GetColor() const
	{
		return color;
	}
};


std::counting_semaphore<3> parking(3);

void Park(Car car)
{
	using namespace std::chrono;

	std::cout << "Машина " << car.GetModel() << "\t" << car.GetNumber() << "\t" << car.GetColor() << " подъехала и пытается припарковаться...\n";
	parking.acquire();
	std::cout << "Машина " << car.GetModel() << "\t" << car.GetNumber() << "\t" << car.GetColor() << " припарковалась.\n";
	std::this_thread::sleep_for(seconds(2));
	std::cout << "Машина " << car.GetModel() << "\t" << car.GetNumber() << "\t" << car.GetColor() << " уехала.\n";
	parking.release();

}
int main()
{
	setlocale(0, "ru");
	std::vector<thread> Cars;

	std::vector<Car> car;
	car.push_back(Car("BMW", "A123BC", "Black"));
	car.push_back(Car("Audi", "B456CD", "White"));
	car.push_back(Car("Toyota", "C789DE", "Red"));
	car.push_back(Car("Ford", "D321EF", "Blue"));
	car.push_back(Car("Kia", "E654FG", "Gray"));
	

	for (int i = 0; i < 5; ++i)
	{
		Cars.emplace_back(Park, car[i]);
	}
	for (auto& t : Cars)t.join();
	cout << "Порковка свободна" << endl;
	return 0;
}