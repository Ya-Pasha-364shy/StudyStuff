#include <iostream>
#include <stdlib.h>
#include <string.h>
#include <new>

using namespace std;

/**
4,10
0,1
0,2
1,0
1,2
1,3
2,0
2,1
2,3
3,1
3,2
 */

int *visited_array = nullptr;

int dfs(int *matrix[], int n_v, int start_v, int finish_v)
{
    cout << "Visited: " << start_v << endl;
    visited_array[start_v] = 1;

    for (int i = 0; i < n_v; i++) {
        if (matrix[start_v][i] && !visited_array[i]) {
            visited_array[i] = 1;
            if (i != finish_v) {
                return dfs(matrix, n_v, i, finish_v);
            } else {
                cout << "Finish vertex is finded by the edge from " << i << " !" << endl;
                return 0;
            }
        }
    }

    return 1;
}

int main()
{
    int rc = EXIT_SUCCESS, v, e;
    cout << "Enter number of vertixes and edges in following format: \"v,e\": ";
    if (scanf("%d,%d", &v, &e) != 2) {
        return EXIT_FAILURE;
    }

    int *source_data = (int *)calloc(v*v, sizeof(int));
    int *matrix[v];
    for (int v_i = 0; v_i < v; v_i++) {
        matrix[v_i] = &source_data[v_i*v];
    }

    cout << "Enter edges in following format: \"from,to\": " << endl;
    
    for (int e_i = 0; e_i < e; e_i++) {
        int e_f = 0, e_t = 0;
        if (scanf("%d,%d", &e_f, &e_t) != 2) {
            cerr << "Failed to scanf, exiting with freeing !" << endl;
            rc = EXIT_FAILURE;
            goto free_and_ret;
        }
        matrix[e_f][e_t] = 1;
    }

    cout << "matrix = [" << endl; 
    for (int i = 0; i < v; i++) {
        for (int j = 0; j < v; j++) {
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }
    cout << "];" << endl;

    visited_array = new int[v]();
    if (!visited_array) {
        goto free_and_ret; 
    }

    if (dfs(matrix, v, 0, v-1) == 0) {
        cout << "Success !" << endl;
    } else {
        cout << "Failed !" << endl;
    }


    delete[] visited_array;
free_and_ret:
    free(source_data);
    return rc;
}