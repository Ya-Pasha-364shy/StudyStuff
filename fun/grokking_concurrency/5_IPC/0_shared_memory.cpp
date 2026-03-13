#include <iostream>
#include <thread>
#include <unistd.h>

#include "common.hpp"

/**
 * Простейший способ обмениваться информацией - это использовать
 * общую память.
 * 
 * Механизм использования общей памяти применяется, когда потокам и процессам нужно
 * эффективно обмениваться большими объёмами данных, но им трудно синхронизировать доступ
 * к данным.
 */

#define SIZE 10
int shared_memory[SIZE] = { 0 };

using namespace std;

void producer() {
    cout << KRED "producer: started" RESET << endl;
    for (int i = 0; i < SIZE; i++) {
        cout << KRED "producer: write data in shared memory by index = \"" << i << "\"" RESET << endl; 
        shared_memory[i] = 1;
    }
    cout << KRED "producer: finished" RESET << endl;
}

void consumer() {
    cout << KBLU "consumer: started" RESET << endl;
    for (int i = 0; i < SIZE; i++) {
        while (!shared_memory[i]) {
            cout << KBLU "consumer: waiting data at index = \"" << i << "\"" RESET << endl;
            sleep(1);
        }
        cout << KBLU "consumer: read data at index = \"" << i << "\" !" RESET << endl;
    }
    cout << KBLU "consumer: finished" RESET << endl;
}

int main() {
    cout << KGRN "start threads !" RESET << endl;
    
    thread consumer_(consumer);
    thread producer_(producer);

    cout << KGRN "waiting for consumer thread finished !" RESET << endl;
    consumer_.join();
    cout << KGRN "waiting for producer thread finished !" RESET << endl;
    producer_.join();
    cout << KGRN "all threads finished, exiting with 0 !" RESET << endl;


    return EXIT_SUCCESS;
}