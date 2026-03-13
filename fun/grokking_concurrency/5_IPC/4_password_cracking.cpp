#include <iostream>
#include <vector>
#include <string>
#include <math.h>
#include <chrono>

#include <openssl/sha.h>

using namespace std;

void get_combinations(vector<string> *out_combinations, int max_length, int min_number) {
    string tmp;
    size_t sz_tmp;
    int max_number = pow(10, max_length) - 1;
    int dubles = max_number / 10;
    
    if (min_number > 0) {
        max_number -= min_number;
    }
    out_combinations->reserve(max_number+dubles);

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

bool crack_password(string hashed_password, int max_length, int min_number) {
    bool rc = false;
    vector<string> combinations;
    get_combinations(&combinations, max_length, min_number);
    if (combinations.size() == 0) {
        cerr << "Cannot create combinations !" << endl;
        return 1;
    }

    for (const auto &combination : combinations) {
        const string &hash_to_check = get_crypto_hash(combination);
        if (check_password(hash_to_check, hashed_password)) {
            rc = true;
            cout << "password is: \"" << combination << "\" !" << endl;
            break;
        }
    }
    return rc;
}

int main(void) {
    // 1234
    string hashed_password = "03ac674216f3e15c761ee1a5e255f067953623c8b388b4459e13f978d7c846f4";

    auto start = chrono::high_resolution_clock::now();
    bool result = crack_password(hashed_password, 8, 0);
    auto end = chrono::high_resolution_clock::now();
    
    auto diff = end - start;
    cout << "Execution of crack_password estimate: " <<
        chrono::duration_cast<chrono::milliseconds>(diff).count() << " ms" << endl;

    if (!result) {
        cout << "cannot find password by this hash !" << endl;
    }


    return (int)result;
}