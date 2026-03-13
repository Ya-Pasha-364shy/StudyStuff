#include <iostream>

#include "threadpool.h"
#include "../common.hpp"

using namespace std;

/////////////
// WORKER ///
/////////////

Worker::Worker(int _id, queue<Task> *_tasks, mutex *_mutex) {
    id = _id;
    shared_tasks = _tasks;
    shared_mutex = _mutex;

    internal_thread = thread(&Worker::execute, this);

    cout << KRED "Worker with id=" << id << " successfully constructed" << RESET << endl;
}

Worker::Worker(int _id, queue<Task> *_tasks, mutex *_mutex, atomic_bool *_condition_checker) {
    id = _id;
    shared_tasks = _tasks;
    shared_mutex = _mutex;
    condition_checker = _condition_checker;

    internal_thread = thread(&Worker::execute, this);

    cout << KRED "Worker with id=" << id << " successfully constructed" << RESET << endl;
}

void Worker::execute() {
    if (condition_checker) {
        return execute_with_target_checking();
    }

    while (!need_to_stop)
    {
        // i.e methods of std::queue aren't thread-safe.
        if (shared_mutex->try_lock()) {
            if (shared_tasks->empty()) {
                shared_mutex->unlock();
                continue;
            }

            auto func_with_some_params = shared_tasks->front();
            try {
                func_with_some_params();
                cout << KRED "[id:" << id << "] My task completed " RESET << endl;    
                shared_tasks->pop();
            } catch (const exception &ex) {
                cerr << KRED "[id:" << id << "] Task failed: " << ex.what() << RESET << endl;
            }
            shared_mutex->unlock();
        } else {
            this_thread::yield();
        }
    }
}

void Worker::execute_with_target_checking() {
    if (!condition_checker) {
        cout << KRED "[id:" << id << "] thread cannot access to condition_checker " RESET << endl;    
        return;
    }
    int result = 0;

    while (!need_to_stop && !*condition_checker /* finish early if the task is completed in one of the threads */)
    {
        // i.e methods of std::queue aren't thread-safe.
        if (shared_mutex->try_lock()) {
            if (shared_tasks->empty()) {
                shared_mutex->unlock();
                continue;
            }

            auto func_with_some_params = shared_tasks->front();
            try {
                result = func_with_some_params();
                func_with_some_params();
                cout << KRED "[id:" << id << "] My task completed " RESET << endl;    
                shared_tasks->pop();
                if (result) {
                    *condition_checker = true; 
                }
            } catch (const exception &ex) {
                cerr << KRED "[id:" << id << "] Task failed: " << ex.what() << RESET << endl;
            }
            shared_mutex->unlock();
        } else {
            if (*condition_checker) {
                break;
            }
            this_thread::yield();
        }
    }
}

void Worker::demonize()
{
    internal_thread.detach();
}

bool Worker::isDemonized()
{
    return !internal_thread.joinable(); 
}

void Worker::join()
{
    internal_thread.join();
}

void Worker::setStop()
{
    need_to_stop = true;
}

Worker::~Worker() {
    if (internal_thread.joinable()) {
        internal_thread.join();
    }
    cout << KRED "Worker with id=" << id << " successfully destructed" << RESET << endl;
}

////////////////
// ThreadPool //
////////////////

ThreadPool::ThreadPool(int _num_threads, bool need_cond_check, bool need_demonize) : num_threads(_num_threads)
{
    pool.reserve(num_threads);
    for (size_t i = 0; i < num_threads; i++)
    {
        if (!need_cond_check) {
            // You can't have detached threads using data that has already been freed,
            // so you need to store the threads in an array.
            pool.emplace_back(i+1, &tasks, &mutex);
        } else {
            pool.emplace_back(i+1, &tasks, &mutex, &condition_checker);
        }
        
        if (need_demonize) {
            // demonize will allow threads to run in the background.
            // The OS will kill them after the parent thread is terminated.
            pool.back().demonize();
        }
    }
    cout << KCYN "Thread pool: created with number of threads eq = " << num_threads << RESET << endl; 
}

void ThreadPool::submitTask(Task &task)
{
    tasks.push(task);
}

void ThreadPool::submitTask(Task task)
{
    tasks.push(task);
}

bool ThreadPool::anyTaskExists() {
    return !tasks.empty();
}

bool ThreadPool::threadsInProgress() {
    if (condition_checker) {
        cout << KCYN "Thread pool: condition_checker is true " RESET << endl; 
    }
    return !condition_checker;
}

ThreadPool::~ThreadPool() {
    for (int i = 0; i < pool.size(); i++) {
        auto thread_in_pool = &pool[i];

        thread_in_pool->setStop();
        if (!thread_in_pool->isDemonized()) {
            thread_in_pool->join();
        }
    }
}