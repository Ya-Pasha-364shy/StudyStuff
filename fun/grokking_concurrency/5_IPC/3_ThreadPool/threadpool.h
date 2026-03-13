#pragma once

#include <queue>
#include <tuple>
#include <vector>
#include <thread>
#include <mutex>
#include <functional>
#include <atomic>
#include <any>

// TODO: было бы здорово научиться
// возвращать любой тип.

using Task = std::function<int()>;

template <typename F, typename... Args>
Task make_task(F&& f, Args&&... args) {
    return [=]() {
        return f(args...);
    };
}

class Worker
{
public:
    Worker(int _id, std::queue<Task> *_tasks, std::mutex *_mutex);

    Worker(int _id, std::queue<Task> *_tasks, std::mutex *_mutex,
           std::atomic_bool *condition_checker);

    // for std::vector::push_back/emplace_back
    Worker(Worker &&) = default;

    void execute();

    void execute_with_target_checking();

    void demonize();

    bool isDemonized();

    void join();

    void setStop();

    ~Worker();

private:
    int id;
    bool need_to_stop = false;
    std::thread internal_thread;
    std::queue<Task> *shared_tasks;
    std::mutex *shared_mutex;
    std::atomic_bool *condition_checker = nullptr;
};

class ThreadPool
{
public:
    ThreadPool(int _num_threads, bool need_cond_check=false, bool need_demonize=false);

    void submitTask(Task &task);

    void submitTask(Task task);

    bool anyTaskExists();

    bool threadsInProgress();

    ~ThreadPool();

private:
    int num_threads;
    std::vector<Worker> pool;
    std::queue<Task> tasks;
    std::mutex mutex;
    std::atomic_bool condition_checker = false;
};