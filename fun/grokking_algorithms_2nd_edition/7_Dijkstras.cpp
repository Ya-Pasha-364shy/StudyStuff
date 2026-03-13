#include <iostream>
#include <stdlib.h>
#include <string.h>
#include <new>
#include <limits.h>

using namespace std;

/**
4,5
0,1,5
0,2,2
1,2,4
1,3,1
2,3,10
 */

int *visited_array = nullptr;
int *costs_array = nullptr;

int dijkstra(int *matrix[], int n_v, int start_v, int finish_v, int curr_cost)
{
    // получаем соседа, до которого можем добраться с минимальной стоимостью
    int min_neighbor_cost_path = INT_MAX;
    int vertex_to_trasmit = start_v;
    int curr_cost_tmp = curr_cost;
    bool is_running = false;
    bool reset_flag = false;

    cout << "Visit vertex #" << start_v << endl;

    for (int i = 0; i < n_v; i++) {
        if (visited_array[i] || !matrix[start_v][i]) {
            continue;
        }
        is_running = true;

        int path_to_i = matrix[start_v][i] + curr_cost_tmp;
        if (path_to_i < min_neighbor_cost_path) {
            min_neighbor_cost_path = path_to_i;
            vertex_to_trasmit = i;
            reset_flag = false;
        }
        if (path_to_i > costs_array[i]) {
            min_neighbor_cost_path = costs_array[i]; // пойдём через другую вершину
            vertex_to_trasmit = i;
            reset_flag = true;
        } else {
            costs_array[i] = path_to_i; // попутно обновляем стоимости соседей вершины `i`
        }
    }
    if (!is_running) {
        // все были обойдены.
        return costs_array[finish_v];
    }
    visited_array[start_v] = 1;

    cout << "Go to vertex #" << vertex_to_trasmit << " with cost = " << matrix[start_v][vertex_to_trasmit] << " !" << endl;
    if (reset_flag) {
        curr_cost_tmp = min_neighbor_cost_path;
    } else {
        curr_cost_tmp += min_neighbor_cost_path;
    }
    curr_cost = curr_cost_tmp;
    cout << "Current path's cost: " << min_neighbor_cost_path << endl;

    return dijkstra(matrix, n_v, vertex_to_trasmit, finish_v, curr_cost);
}

int dijkstra1(int *matrix[], int n_v, int start_v, int curr_cost)
{
    // получаем соседа, до которого можем добраться с минимальной стоимостью
    int min_cost_global = INT_MAX;
    int vertex_to_trasmit = -1;
    int curr_cost_tmp = curr_cost;
    bool reset_flag = false;

    cout << "Visit vertex #" << start_v << endl;

    for (int i = 0; i < n_v; i++) {
        if (costs_array[i] < min_cost_global && visited_array[i] == 0) {
            min_cost_global = costs_array[i];
            vertex_to_trasmit = i;
        }
        if (matrix[start_v][i] != 0 && costs_array[i] > matrix[start_v][i]) {
            costs_array[i] = matrix[start_v][i] + curr_cost;
            cout << "costs[" << i << "] updated by " << "mtx[" << start_v << "][" << i << "] = " << matrix[start_v][i] << endl;
        }
    }
    if (vertex_to_trasmit == -1) {
        return curr_cost;
    }
    if (visited_array[start_v]) {
        return curr_cost;
    }
    visited_array[vertex_to_trasmit] = 1;
    curr_cost_tmp += min_cost_global;

    return dijkstra1(matrix, n_v, vertex_to_trasmit, curr_cost_tmp);
}

int main()
{
    int rc = EXIT_SUCCESS, v, e;
    int shortest_path_weight = 0;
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
        int e_f = 0, e_t = 0, e_w = 0;
        if (scanf("%d,%d,%d", &e_f, &e_t, &e_w) != 3) {
            cerr << "Failed to scanf, exiting with freeing !" << endl;
            rc = EXIT_FAILURE;
            goto free_and_ret2;
        }
        matrix[e_f][e_t] = e_w;
        matrix[e_t][e_f] = e_w;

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
        goto free_and_ret2;
    }
    costs_array = new int[v];
    if (!costs_array) {
        goto free_and_ret1; 
    }
    for (int i = 0; i < v; i++) {
        costs_array[i] = INT_MAX;
    }
    costs_array[0] = 0;

    shortest_path_weight = dijkstra1(matrix, v, 0, 0);
    if (shortest_path_weight >= 0) {
        cout << "Shortest path weight: " << shortest_path_weight << endl;
    } else {
        cout << "Any path cannot be finded from " << 0 << " to " << v-1 << " !" << endl;
        rc = 1;
    }
    
    delete[] costs_array;
free_and_ret1:
    delete[] visited_array;
free_and_ret2:
    free(source_data);

    return rc;
}