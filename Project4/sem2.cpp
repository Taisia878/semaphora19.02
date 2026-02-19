#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <semaphore>

std::counting_semaphore<3> parking(3);
// 3 свободных места на парковке

void car(int id) {
    using namespace std::chrono;

    std::cout << "Машина " << id << " подъехала и пытается припарковаться...\n";

    // Ожидание свободного места, если мест нет — поток блокируется
    parking.acquire();
    std::cout << "Машина " << id << " припарковалась.\n";

    // Машина стоит на парковке фиксированное время
    std::this_thread::sleep_for(seconds(1));

    std::cout << "Машина " << id << " уехала.\n";
    parking.release(); // освобождение места
}

int main() {
    setlocale(0, "ru");
    std::vector<std::thread> cars;

    // Пусть подъедут 6 машин
    for (int i = 1; i <= 6; ++i) {
        cars.emplace_back(car, i);
    }

    for (auto& t : cars) t.join();
    for (int i = 0; i < 6; i++) 
    {
        car[i].join();
    }
    std::cout << "Парковка свободна. Все машины обработаны.\n";
    return 0;
}
/*
Одновременно паркуются не более 3 машин, потому что семафор ограничивает доступ.
Остальные автомобили ожидают, пока кто?то не вызовет parking.release().
Логика потоков полностью детерминирована, нет случайных задержек.
*/

