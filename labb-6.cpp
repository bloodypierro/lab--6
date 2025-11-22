#include <iostream>
#include <cstdlib>

using namespace std;

int main() {
    int add_rows, add_cols, C_value, D_value;

    cout << "Enter A: ";
    cin >> add_rows;
    while (add_rows < 0) {
        cout << "Error: ";
        cin >> add_rows;
    }

    cout << "Enter B: ";
    cin >> add_cols;
    while (add_cols < 0) {
        cout << "Error: ";
        cin >> add_cols;
    }

    cout << "Enter C: ";
    cin >> C_value;
    cout << "Enter D: ";
    cin >> D_value;

    int rows = 2;
    int cols = 2;
    int** matrix = (int**)malloc(rows * sizeof(int*));

    cout << "Enter 4 numbers: ";
    for (int i = 0; i < rows; i++) {
        matrix[i] = (int*)malloc(cols * sizeof(int));
        for (int j = 0; j < cols; j++) {
            cin >> matrix[i][j];
        }
    }

    int new_rows = rows + add_rows;
    int new_cols = cols + add_cols;

    matrix = (int**)realloc(matrix, new_rows * sizeof(int*));
    for (int i = rows; i < new_rows; i++) {
        matrix[i] = (int*)malloc(new_cols * sizeof(int));
    }

    for (int i = 0; i < new_rows; i++) {
        matrix[i] = (int*)realloc(matrix[i], new_cols * sizeof(int));
    }

    for (int i = 0; i < new_rows; i++) {
        for (int j = 0; j < new_cols; j++) {
            if (i >= rows || j >= cols) {
                matrix[i][j] = (i - 1) * C_value + (j - 1) * D_value;
            }
        }
    }

    cout << "Expanded matrix:\n";
    for (int i = 0; i < new_rows; i++) {
        for (int j = 0; j < new_cols; j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }

    int* zero_columns = (int*)malloc(new_cols * sizeof(int));
    int zero_count = 0;

    for (int j = 0; j < new_cols; j++) {
        for (int i = 0; i < new_rows; i++) {
            if (matrix[i][j] == 0) {
                zero_columns[zero_count] = j;
                zero_count++;
                break;
            }
        }
    }

    if (zero_count > 0) {
        int** new_matrix = (int**)malloc(new_rows * sizeof(int*));
        int new_columns_count = new_cols - zero_count;

        for (int i = 0; i < new_rows; i++) {
            new_matrix[i] = (int*)malloc(new_columns_count * sizeof(int));
            int new_col_index = 0;

            for (int j = 0; j < new_cols; j++) {
                bool skip_column = false;

                for (int k = 0; k < zero_count; k++) {
                    if (j == zero_columns[k]) {
                        skip_column = true;
                        break;
                    }
                }

                if (!skip_column) {
                    new_matrix[i][new_col_index] = matrix[i][j];
                    new_col_index++;
                }
            }
        }

        for (int i = 0; i < new_rows; i++) {
            free(matrix[i]);
        }
        free(matrix);

        matrix = new_matrix;
        new_cols = new_columns_count;
    }

    cout << "Final matrix:\n";
    for (int i = 0; i < new_rows; i++) {
        for (int j = 0; j < new_cols; j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }

    for (int i = 0; i < new_rows; i++) {
        free(matrix[i]);
    }
    free(matrix);
    free(zero_columns);

    return 0;
}