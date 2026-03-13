#include <iostream>
#include <vector>
#include <string>
#include <math.h>
#include <chrono>
#include <atomic>
#include <openssl/sha.h>

#include "3_ThreadPool/threadpool.h"

using namespace std;

#define MAX_PASSWORD_LENGTH 8

void get_combinations(vector<string> *out_combinations, int min_number,
                      int max_number, int max_length)
{
    string tmp;
    size_t sz_tmp;
    
    if (min_number > 0) {
        max_number -= min_number;
    }
    // dumb method to determine number of doubles (with/without forwarding zeros)
    // TODO: exclude upper numbers !
    out_combinations->reserve((max_number-min_number)*2);

    for (int i = min_number; i < max_number; i++) {
        tmp = to_string(i);

        out_combinations->push_back(tmp);
        sz_tmp = tmp.size();
        if (sz_tmp < max_length) {
            int num_zeros = max_length - sz_tmp;
            string zeros = string(num_zeros, '0');
            out_combinations->push_back(zeros+tmp);
        }
    }
}

string get_crypto_hash(const string &password) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, password.c_str(), password.size());
    SHA256_Final(hash, &sha256);
    
    char hashed_password[SHA256_DIGEST_LENGTH*2+1];
    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        sprintf(hashed_password+i*2, "%02x", hash[i]);
    }
    hashed_password[SHA256_DIGEST_LENGTH*2] = 0;

    return string(hashed_password);
}

inline bool check_password(const string &inputed_hash, const string &expected_hash) {
    return inputed_hash == expected_hash;
}

int crack_chunk(string hashed_password, int start_range, int end_range, int max_length) {
    int rc = 0;
    vector<string> combinations_of_chunk;
    string hashed_combination;
    get_combinations(&combinations_of_chunk, start_range, end_range, max_length);

    for (const auto &combination : combinations_of_chunk) {
        hashed_combination = get_crypto_hash(combination);
        if (check_password(hashed_combination, hashed_password)) {
            rc = true;
            cout << "password is: \"" << combination << "\" !" << endl;
            break;
        }
    }

    return rc;
}

int main(void) {
    string hashed_password = "03ac674216f3e15c761ee1a5e255f067953623c8b388b4459e13f978d7c846f4";
    uint32_t num_cpu = thread::hardware_concurrency();
    int max_number = pow(10, MAX_PASSWORD_LENGTH) - 1;
    int range_iter = max_number / num_cpu;
    int remainder = max_number % num_cpu;
    int task_remainder = remainder * num_cpu;
    int start_range = 0;
    int end_range = range_iter;

    auto start = chrono::high_resolution_clock::now();
    ThreadPool thrpool(num_cpu, true);

    for (int i = 0; i < num_cpu-1; i++) {
        thrpool.submitTask(make_task(crack_chunk, hashed_password, start_range, end_range, MAX_PASSWORD_LENGTH));
        start_range = end_range;
        end_range += range_iter;
    }
    thrpool.submitTask(make_task(crack_chunk, hashed_password, start_range, end_range+task_remainder+1, MAX_PASSWORD_LENGTH));

    // wait until tasks exist or until threads stop executing
    while (thrpool.anyTaskExists() && thrpool.threadsInProgress()) {
        this_thread::sleep_for(chrono::milliseconds(300));
    }
    auto end = chrono::high_resolution_clock::now();

    auto diff = end - start;
    cout << "Execution of crack_password estimate: " <<
        chrono::duration_cast<chrono::milliseconds>(diff).count() << " ms" << endl;

    return EXIT_SUCCESS;
}