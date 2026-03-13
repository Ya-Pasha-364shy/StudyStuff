#include <iostream>
#include <thread>
#include <queue>
#include <atomic>
#include <condition_variable>

#include "common.hpp"

/**
 * Очереди сообщений, как и именованные каналы, упорядовачуют данные
 * по принципу FIFO, однако при этом они также позволяют
 * записывать или читать сообщения многим задачам.
 * 
 * Очереди сообщений предоставляют мощные средства для того, чтобы ослабить
 * сцепление между задачами в системе, позволяя "производителям" и "потребителям"
 * взаимодействовать друг с другом через очередь, а не напрямую.
 */

/**
 * Отличия от (named) pipe:
 * 1. в pipe мы отправляем сырые данные, а в очереди сообщений данные имеют форму.
 * 2. каждое сообщение - это атомарная единица
 */

/**
 * Есть ещё один вариант обмена информацией между потоками в unix-системах - это
 * использование unix domain sockets, однако этот способ обходится "дорого", так как
 * он требует сериализации данных - то есть заставляет думать какие данные нужно передавать.
 * Зато сокеты обычно отличаются большей гибкостью, и при необходимости их можно расширять до сетевых
 * сокетов почти без изменений, что позволит масштабировать программу на несколько машин. 
 */

using namespace std;

#define N 100
#define MAX_THREADS 6

atomic_bool done = false;
condition_variable cv;
mutex m;

void producer(queue<int>* q) {
    cout << KRED "producer: adding values to queue..." RESET << endl;
    for (int i = 0; i < N; i++) {
        {
            lock_guard<mutex> lg(m);
            cout << KRED "producer: push(" << i+1 << ");" <<  RESET << endl;
            q->push(i+1);
        }
        cv.notify_one();
    }

    done.store(true, memory_order_release);
    cv.notify_all();

    cout << KRED "producer: values added" RESET << endl;
}

void consumer(queue<int>* q, int id) {
    cout << KBLU "consumer \"" << id << "\": get values from queue..." RESET << endl;
    int front_value = 0;
    while (true)
    {
        unique_lock ul(m);
        cv.wait(ul, [&]{ return !q->empty() || done.load(memory_order_acquire); });

        if (!q->empty()) {
            front_value = q->front();
            q->pop();
            ul.unlock();
            cout << KBLU "consumer \"" << id << "\": pop(" << front_value << ");" RESET << endl;
        } else if (done.load(memory_order_release)) {
            break;
        }
    }
    cout << KBLU "consumer \"" << id << "\": all items popped from queue" RESET << endl;
}

int main() {
    queue<int> q;

    cout << KGRN "start to produce messages in queue !" RESET << endl;
    thread producer_(producer, &q);

    cout << KGRN "start to consume messages in queue by several threads !" RESET << endl;    
    vector<thread> consumers;
    consumers.reserve(MAX_THREADS);
    for (int i = 0; i < MAX_THREADS; i++) {
        consumers.emplace_back(consumer, &q, i+1);
    }

    producer_.join();
    for (int i = 0; i < MAX_THREADS; i++) {
        consumers[i].join();
    }
    cout << KGRN "all threads finished, exiting." RESET << endl;

    return EXIT_SUCCESS;
}