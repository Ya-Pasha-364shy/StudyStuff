#include <iostream>
#include <stdlib.h>
#include <string.h>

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

int bfs(int *matrix[], int n_v, int start_v, int finish_v)
{
    int q_i = 0, queue_c = 0, queue_size = n_v*2;
    int already_visited[n_v]; memset(already_visited, false, sizeof(int)*n_v);
    int queue[queue_size]; memset(queue, 0, sizeof(int)*queue_size);
    
    cout << "Visited: " << start_v << endl;
    for (int i = 0; i < n_v; i++) {
        if (matrix[start_v][i] == 1) {
            cout << "Add to queue: " << i << endl;
            queue[q_i++] = i;
        }
    }
    already_visited[start_v] = true;

    for (int i = 0; i < q_i; i++) {
        int to_check = queue[queue_c % queue_size];
        if (to_check == finish_v) {
            cout << finish_v << " is finded !" << endl; 
            return 0;
        } else if (already_visited[to_check] == false) {
            cout << "Visited: " << to_check << endl;
            for (int j = 0; j < n_v; j++) {
                if (matrix[to_check][j] == 1) {
                    cout << "Add to queue: " << j << endl;
                    queue[q_i++ % queue_size] = j;
                } 
            }
        }   
        already_visited[to_check] = true;
        queue_c++;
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
            goto free_and_fail;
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

    if (bfs(matrix, v, 0, v-1) == 0) {
        cout << "Success !" << endl;
    } else {
        cout << "Failed !" << endl;
    }

free_and_fail:
    free(source_data);
    return rc;
}