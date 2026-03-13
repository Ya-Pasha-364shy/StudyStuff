#include <iostream>

#include "../common.hpp"
#include "threadpool.h"

using namespace std;

/**
 * Первый паттерн конкурентности - это пул потоков.
 * Он заключается в том, что при запуске программы
 * создаётся небольшой набор долгоживующих рабочих потоков,
 * которые затем помещаются в пул (контейнер). Когда
 * нужно выполнить задачу, пул берёт один из заранее созданных
 * потоков и выполняет его. Разработчикам даже не приходится
 * создавать потоки самостоятельно. Задачи отправляются в пул потоков также,
 * как они добавляются в список задач потоков-исполнителей.
 * 
 * Повторное использование потоков из пула потоков избавляет от затрат на создание новых потоков
 * и защищает от непредвиденных сбоев - например, возбуждение исключения не повлияет на исполнитель.
 * 
 * Повторное использование потоков становится ощутимым преимуществом, когда для того, чтобы выполнить
 * задачу, требуется меньше времени, чем для того, чтобы создать новый поток.
 */

int cpu_waster1(int a)
{
    cout << KGRN "cpu_waster called in thread with params: " << a << RESET << std::endl;
    return 0;
}

int cpu_waster2(int a, int b)
{
    cout << KGRN "cpu_waster called in thread with params: " << a << ", " << b << RESET << std::endl;
    return 0;
}

int main() {
    cout << KBLU "main thread: create threadpool !" RESET << endl;
    ThreadPool thrpool(5);
    for (int i = 0; i < 50; i++) {
        if (i % 2) {
            thrpool.submitTask(make_task(cpu_waster1, (i+1)*100));
        } else {
            thrpool.submitTask(make_task(cpu_waster2, (i+1)*100, 0));
        }
    }

    // locked until any task exists in queue
    while (thrpool.anyTaskExists()) {
        this_thread::sleep_for(chrono::milliseconds(1000));
    }

    cout << KBLU "main thread: successfully exit !" RESET << endl;

    return EXIT_SUCCESS;
}