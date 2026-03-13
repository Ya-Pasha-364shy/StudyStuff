#include <iostream>
#include <vector>
#include <thread>
#include <unistd.h> // для pipe
#include <atomic> // для атомиков

#include "common.hpp"

/**
 * Канал (pipe) -  это простой синхронизированный способ передавать
 * информацию из одной задачи в другую. Канал определяет односторонее
 * движение данных между двумя задачами - данные записываются на одном
 * конце и заканчиваются на другом. Если нужна передача в двух направлениях,
 * то нужно использовать уже два канала.
 *
 * Канал можно сравнить с водопроводной трубой. Если запустить уточку в канал,
 * то стороной записи будет то место, откуда мы запускаем её, а сторона чтения оттуда,
 * где она выплывает.
 * 
 * Здесь создаётся безымянный канал с двумя потоками.
 * Записывающий поток записывает в канал сообщение для
 * читающего потока, а читающий читает это сообщение и выводит на экран.
 */

/**
 * Именнанные каналы (named pipe) позволяют передавать информацию по принципу
 * First In, First Out - первым зашёл, первым вышел - "очередь".
 * 
 * В отличие от безымянных каналов, именованные каналы - это не временные
 * объекты. Они входят в файловую систему и могут свободно использовать
 * посторонние задачи, если у них есть необходимые права доступа.
 * В остальном они работют точно также.
 * 
 * Здесь приведена реализация только безымянных каналов.
 */

/**
 * Каналы - это эффективный способ организовать синхронную передачу сообщений
 * между процессами типа "производитель-потребитель". Именнованные каналы предоставляют простой
 * интерфейс передачи данных между двумя процессами на одном компьютере или по сети.
 */

#define N 5

using namespace std;

int pipe_[2];
atomic_int barrier = 1; 

void writer() {
    int num_bytes = 0;
    char mes[MAX_MESSAGE_SIZE];

    cout << KRED "writer: writing in pipe...." RESET << endl; 

    for (int i = 0; i < N; i++) {
        num_bytes = snprintf(mes, MAX_MESSAGE_SIZE-1, "hello from writer #%d", i+1); 
        while (barrier % 2) {
            usleep(100);
        }
        // запись не блокируется
        write(pipe_[1], mes, num_bytes);
        cout << KRED "writer: message \"" << mes << "\" is sended !" RESET << endl;
        barrier++; // is odd now
    }
    
    cout << KRED "writer: all " << N << " messages are transmitted by pipe !" RESET << endl;
}

void reader() {
    char received_mes[MAX_MESSAGE_SIZE] = {0};
    
    cout << KBLU "reader: read from pipe...." RESET << endl;
    for (int i = 0; i < N; i++) {
        barrier++; // is even now
        // чтение блокируется.
        read(pipe_[0], received_mes, MAX_MESSAGE_SIZE);
        cout << KBLU "reader: recved message is \"" << received_mes << "\" !" RESET << endl;
    }

}

int main() {
    if (pipe(pipe_) < 0) {
        cerr << "failed to create pipe" << endl;
        return EXIT_FAILURE;
    }

    vector<thread> v;
    cout << KGRN "start all threads now !" RESET << endl;

    v.push_back(thread(writer));
    v.push_back(thread(reader));

    for (int i = 0; i < v.size(); i++) {
        cout << KGRN "waiting " << i+1 << " thread..." RESET << endl; 
        v[i].join();
        cout << KGRN "thread " << i+1 << " finished !" RESET << endl; 
    }

    cout << KGRN "all threads finished, exiting." RESET << endl;

    return EXIT_SUCCESS;
}