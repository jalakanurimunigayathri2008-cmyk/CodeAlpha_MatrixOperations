#include <stdio.h>
#include <math.h>

#define MAX_SIZE 10

void clearInputBuffer(void) {
    int character;

    while ((character = getchar()) != '\n' && character != EOF) {
    }
}

int readInteger(const char *prompt, int *value) {
    printf("%s", prompt);

    if (scanf("%d", value) != 1) {
        clearInputBuffer();
        if (feof(stdin)) {
            *value = 7;
            printf("Input ended. Returning to menu.\n");
            return -1;
        }
        printf("Invalid input. Please enter a whole number.\n");
        return 0;
    }

    clearInputBuffer();
    return 1;
}

int readFloat(const char *prompt, float *value) {
    printf("%s", prompt);

    if (scanf("%f", value) != 1) {
        clearInputBuffer();
        if (feof(stdin)) {
            *value = 0.0f;
            printf("Input ended. Matrix element set to zero.\n");
            return -1;
        }
        printf("Invalid input. Please enter a number.\n");
        return 0;
    }

    clearInputBuffer();
    return 1;
}

int readDimensions(const char *matrixName, int *rows, int *columns) {
    while (1) {
        if (!readInteger(matrixName, rows)) {
            continue;
        }
        break;
    }

    while (1) {
        if (!readInteger("Enter number of columns: ", columns)) {
            continue;
        }
        break;
    }

    if (*rows < 1 || *rows > MAX_SIZE ||
        *columns < 1 || *columns > MAX_SIZE) {
        printf("Dimensions must be between 1 and %d.\n", MAX_SIZE);
        return 0;
    }

    printf("Valid dimensions: %d x %d\n", *rows, *columns);
    return 1;
}

void readMatrix(float matrix[MAX_SIZE][MAX_SIZE], int rows, int columns) {
    int row;
    int column;

    for (row = 0; row < rows; row++) {
        for (column = 0; column < columns; column++) {
            char prompt[50];
            sprintf(prompt, "Enter element [%d][%d]: ", row + 1, column + 1);

            while (!readFloat(prompt, &matrix[row][column])) {
            }
        }
    }
}

void displayMatrix(float matrix[MAX_SIZE][MAX_SIZE], int rows, int columns) {
    int row;
    int column;

    for (row = 0; row < rows; row++) {
        for (column = 0; column < columns; column++) {
            printf("%8.2f", matrix[row][column]);
        }
        printf("\n");
    }
}

int addMatrices(float matrixA[MAX_SIZE][MAX_SIZE],
                float matrixB[MAX_SIZE][MAX_SIZE],
                float result[MAX_SIZE][MAX_SIZE],
                int rows, int columns) {
    int row;
    int column;

    for (row = 0; row < rows; row++) {
        for (column = 0; column < columns; column++) {
            result[row][column] =
                matrixA[row][column] + matrixB[row][column];
        }
    }
    return 1;
}

int subtractMatrices(float matrixA[MAX_SIZE][MAX_SIZE],
                     float matrixB[MAX_SIZE][MAX_SIZE],
                     float result[MAX_SIZE][MAX_SIZE],
                     int rows, int columns) {
    int row;
    int column;

    for (row = 0; row < rows; row++) {
        for (column = 0; column < columns; column++) {
            result[row][column] =
                matrixA[row][column] - matrixB[row][column];
        }
    }
    return 1;
}

int multiplyMatrices(float matrixA[MAX_SIZE][MAX_SIZE],
                     float matrixB[MAX_SIZE][MAX_SIZE],
                     float result[MAX_SIZE][MAX_SIZE],
                     int rowsA, int columnsA,
                     int rowsB, int columnsB) {
    int row;
    int column;
    int k;

    if (columnsA != rowsB) {
        return 0;
    }

    for (row = 0; row < rowsA; row++) {
        for (column = 0; column < columnsB; column++) {
            result[row][column] = 0.0f;

            for (k = 0; k < columnsA; k++) {
                result[row][column] +=
                    matrixA[row][k] * matrixB[k][column];
            }
        }
    }
    return 1;
}

void transposeMatrix(float matrix[MAX_SIZE][MAX_SIZE],
                     float result[MAX_SIZE][MAX_SIZE],
                     int rows, int columns) {
    int row;
    int column;

    for (row = 0; row < rows; row++) {
        for (column = 0; column < columns; column++) {
            result[column][row] = matrix[row][column];
        }
    }
}

int isValidRow(int row, int rows) {
    return row >= 1 && row <= rows;
}

void interchangeRows(float matrix[MAX_SIZE][MAX_SIZE],
                     int columns, int rowOne, int rowTwo) {
    int column;
    float temporary;

    for (column = 0; column < columns; column++) {
        temporary = matrix[rowOne - 1][column];
        matrix[rowOne - 1][column] = matrix[rowTwo - 1][column];
        matrix[rowTwo - 1][column] = temporary;
    }
}

void scaleRow(float matrix[MAX_SIZE][MAX_SIZE],
              int columns, int row, float scalar) {
    int column;

    for (column = 0; column < columns; column++) {
        matrix[row - 1][column] *= scalar;
    }
}

void replaceRow(float matrix[MAX_SIZE][MAX_SIZE],
                int columns, int targetRow, int sourceRow, float scalar) {
    int column;

    for (column = 0; column < columns; column++) {
        matrix[targetRow - 1][column] +=
            scalar * matrix[sourceRow - 1][column];
    }
}

void elementaryRowOperations(void) {
    float matrix[MAX_SIZE][MAX_SIZE] = {{0}};
    int rows;
    int columns;
    int operation;
    int rowOne;
    int rowTwo;
    float scalar;

    printf("\n--- Elementary Row Operations ---\n");
    if (!readDimensions("Enter number of rows: ", &rows, &columns)) {
        return;
    }
    readMatrix(matrix, rows, columns);

    while (1) {
        printf("\nCurrent matrix:\n");
        displayMatrix(matrix, rows, columns);
        printf("\n1. Row interchange (Ri <-> Rj)\n");
        printf("2. Row scaling (Ri -> kRi)\n");
        printf("3. Row replacement (Ri -> Ri + kRj)\n");
        printf("4. Finish row operations\n");

        while (!readInteger("Enter ERO choice: ", &operation)) {
        }

        if (operation == 4) {
            return;
        }

        if (operation == 1) {
            while (!readInteger("Enter first row number: ", &rowOne)) {
            }
            while (!readInteger("Enter second row number: ", &rowTwo)) {
            }

            if (!isValidRow(rowOne, rows) || !isValidRow(rowTwo, rows)) {
                printf("Invalid row number. Choose between 1 and %d.\n", rows);
                continue;
            }

            interchangeRows(matrix, columns, rowOne, rowTwo);
            printf("\nAfter row interchange:\n");
            displayMatrix(matrix, rows, columns);
        } else if (operation == 2) {
            while (!readInteger("Enter row number: ", &rowOne)) {
            }
            while (!readFloat("Enter scalar k: ", &scalar)) {
            }

            if (!isValidRow(rowOne, rows)) {
                printf("Invalid row number. Choose between 1 and %d.\n", rows);
                continue;
            }

            scaleRow(matrix, columns, rowOne, scalar);
            printf("\nAfter row scaling:\n");
            displayMatrix(matrix, rows, columns);
        } else if (operation == 3) {
            while (!readInteger("Enter target row Ri: ", &rowOne)) {
            }
            while (!readInteger("Enter source row Rj: ", &rowTwo)) {
            }
            while (!readFloat("Enter scalar k: ", &scalar)) {
            }

            if (!isValidRow(rowOne, rows) || !isValidRow(rowTwo, rows)) {
                printf("Invalid row number. Choose between 1 and %d.\n", rows);
                continue;
            }

            replaceRow(matrix, columns, rowOne, rowTwo, scalar);
            printf("\nAfter row replacement:\n");
            displayMatrix(matrix, rows, columns);
        } else {
            printf("Invalid ERO choice. Please enter 1 to 4.\n");
        }
    }
}

int isSquareMatrix(int rows, int columns) {
    return rows == columns;
}

int isZeroMatrix(float matrix[MAX_SIZE][MAX_SIZE],
                 int rows, int columns) {
    int row;
    int column;

    for (row = 0; row < rows; row++) {
        for (column = 0; column < columns; column++) {
            if (fabsf(matrix[row][column]) > 0.000001f) {
                return 0;
            }
        }
    }
    return 1;
}

int isIdentityMatrix(float matrix[MAX_SIZE][MAX_SIZE],
                     int rows, int columns) {
    int row;
    int column;
    float expected;

    if (!isSquareMatrix(rows, columns)) {
        return 0;
    }

    for (row = 0; row < rows; row++) {
        for (column = 0; column < columns; column++) {
            expected = (row == column) ? 1.0f : 0.0f;
            if (fabsf(matrix[row][column] - expected) > 0.000001f) {
                return 0;
            }
        }
    }
    return 1;
}

int isSymmetricMatrix(float matrix[MAX_SIZE][MAX_SIZE],
                      int rows, int columns) {
    int row;
    int column;

    if (!isSquareMatrix(rows, columns)) {
        return 0;
    }

    for (row = 0; row < rows; row++) {
        for (column = 0; column < columns; column++) {
            if (fabsf(matrix[row][column] - matrix[column][row]) > 0.000001f) {
                return 0;
            }
        }
    }
    return 1;
}

float calculateDeterminant(float matrix[MAX_SIZE][MAX_SIZE], int size) {
    float copy[MAX_SIZE][MAX_SIZE];
    float determinant = 1.0f;
    float factor;
    float pivot;
    int row;
    int column;
    int k;
    int pivotRow;

    for (row = 0; row < size; row++) {
        for (column = 0; column < size; column++) {
            copy[row][column] = matrix[row][column];
        }
    }

    for (k = 0; k < size; k++) {
        pivotRow = k;

        for (row = k + 1; row < size; row++) {
            if (fabsf(copy[row][k]) > fabsf(copy[pivotRow][k])) {
                pivotRow = row;
            }
        }

        pivot = copy[pivotRow][k];
        if (fabsf(pivot) < 0.000001f) {
            return 0.0f;
        }

        if (pivotRow != k) {
            for (column = 0; column < size; column++) {
                float temporary = copy[k][column];
                copy[k][column] = copy[pivotRow][column];
                copy[pivotRow][column] = temporary;
            }
            determinant = -determinant;
        }

        pivot = copy[k][k];
        determinant *= pivot;

        for (row = k + 1; row < size; row++) {
            factor = copy[row][k] / pivot;
            for (column = k; column < size; column++) {
                copy[row][column] -= factor * copy[k][column];
            }
        }
    }

    return determinant;
}

void matrixProperties(void) {
    float matrix[MAX_SIZE][MAX_SIZE] = {{0}};
    int rows;
    int columns;
    int choice;

    printf("\n--- Matrix Properties ---\n");
    if (!readDimensions("Enter number of rows: ", &rows, &columns)) {
        return;
    }
    readMatrix(matrix, rows, columns);

    while (1) {
        printf("\n1. Check square matrix\n");
        printf("2. Check identity matrix\n");
        printf("3. Check zero matrix\n");
        printf("4. Calculate determinant\n");
        printf("5. Check symmetric matrix\n");
        printf("6. Return to main menu\n");

        while (!readInteger("Enter property choice: ", &choice)) {
        }

        if (choice == 1) {
            printf("Square matrix: %s\n",
                   isSquareMatrix(rows, columns) ? "YES" : "NO");
        } else if (choice == 2) {
            printf("Identity matrix: %s\n",
                   isIdentityMatrix(matrix, rows, columns) ? "YES" : "NO");
        } else if (choice == 3) {
            printf("Zero matrix: %s\n",
                   isZeroMatrix(matrix, rows, columns) ? "YES" : "NO");
        } else if (choice == 4) {
            if (!isSquareMatrix(rows, columns)) {
                printf("Determinant cannot be calculated: matrix is not square.\n");
            } else {
                printf("Determinant = %.2f\n",
                       calculateDeterminant(matrix, rows));
            }
        } else if (choice == 5) {
            if (!isSquareMatrix(rows, columns)) {
                printf("Symmetry cannot be checked: matrix is not square.\n");
            } else {
                printf("Symmetric matrix: %s\n",
                       isSymmetricMatrix(matrix, rows, columns) ? "YES" : "NO");
            }
        } else if (choice == 6) {
            return;
        } else {
            printf("Invalid property choice. Please enter 1 to 6.\n");
        }
    }
}

void matrixAddition(void) {
    float matrixA[MAX_SIZE][MAX_SIZE] = {{0}};
    float matrixB[MAX_SIZE][MAX_SIZE] = {{0}};
    float result[MAX_SIZE][MAX_SIZE] = {{0}};
    int rowsA;
    int columnsA;
    int rowsB;
    int columnsB;

    printf("\n--- Matrix Addition ---\n");
    printf("Matrix A\n");
    if (!readDimensions("Enter number of rows: ", &rowsA, &columnsA)) {
        return;
    }
    readMatrix(matrixA, rowsA, columnsA);

    printf("\nMatrix B\n");
    if (!readDimensions("Enter number of rows: ", &rowsB, &columnsB)) {
        return;
    }
    readMatrix(matrixB, rowsB, columnsB);

    if (rowsA != rowsB || columnsA != columnsB) {
        printf("Addition is not possible: matrices must have equal dimensions.\n");
        return;
    }

    addMatrices(matrixA, matrixB, result, rowsA, columnsA);
    printf("\nResult matrix:\n");
    displayMatrix(result, rowsA, columnsA);
}

void matrixSubtraction(void) {
    float matrixA[MAX_SIZE][MAX_SIZE] = {{0}};
    float matrixB[MAX_SIZE][MAX_SIZE] = {{0}};
    float result[MAX_SIZE][MAX_SIZE] = {{0}};
    int rowsA;
    int columnsA;
    int rowsB;
    int columnsB;

    printf("\n--- Matrix Subtraction ---\n");
    printf("Matrix A\n");
    if (!readDimensions("Enter number of rows: ", &rowsA, &columnsA)) {
        return;
    }
    readMatrix(matrixA, rowsA, columnsA);

    printf("\nMatrix B\n");
    if (!readDimensions("Enter number of rows: ", &rowsB, &columnsB)) {
        return;
    }
    readMatrix(matrixB, rowsB, columnsB);

    if (rowsA != rowsB || columnsA != columnsB) {
        printf("Subtraction is not possible: matrices must have equal dimensions.\n");
        return;
    }

    subtractMatrices(matrixA, matrixB, result, rowsA, columnsA);
    printf("\nResult matrix:\n");
    displayMatrix(result, rowsA, columnsA);
}

void matrixMultiplication(void) {
    float matrixA[MAX_SIZE][MAX_SIZE] = {{0}};
    float matrixB[MAX_SIZE][MAX_SIZE] = {{0}};
    float result[MAX_SIZE][MAX_SIZE] = {{0}};
    int rowsA;
    int columnsA;
    int rowsB;
    int columnsB;

    printf("\n--- Matrix Multiplication ---\n");
    printf("Matrix A\n");
    if (!readDimensions("Enter number of rows: ", &rowsA, &columnsA)) {
        return;
    }
    readMatrix(matrixA, rowsA, columnsA);

    printf("\nMatrix B\n");
    if (!readDimensions("Enter number of rows: ", &rowsB, &columnsB)) {
        return;
    }
    readMatrix(matrixB, rowsB, columnsB);

    if (!multiplyMatrices(matrixA, matrixB, result,
                          rowsA, columnsA, rowsB, columnsB)) {
        printf("Multiplication is not possible: columns of A must equal rows of B.\n");
        return;
    }

    printf("\nResult matrix (%d x %d):\n", rowsA, columnsB);
    displayMatrix(result, rowsA, columnsB);
}

void matrixTranspose(void) {
    float matrix[MAX_SIZE][MAX_SIZE] = {{0}};
    float result[MAX_SIZE][MAX_SIZE] = {{0}};
    int rows;
    int columns;

    printf("\n--- Matrix Transpose ---\n");
    if (!readDimensions("Enter number of rows: ", &rows, &columns)) {
        return;
    }
    readMatrix(matrix, rows, columns);

    transposeMatrix(matrix, result, rows, columns);
    printf("\nTransposed matrix (%d x %d):\n", columns, rows);
    displayMatrix(result, columns, rows);
}

int main(void) {
    int choice;

    printf("===== MATRIX OPERATIONS SYSTEM =====\n");

    while (1) {
        printf("\n1. Matrix Addition\n");
        printf("2. Matrix Subtraction\n");
        printf("3. Matrix Multiplication\n");
        printf("4. Matrix Transpose\n");
        printf("5. Elementary Row Operations\n");
        printf("6. Matrix Properties\n");
        printf("7. Exit\n");

        while (!readInteger("Enter your choice: ", &choice)) {
        }

        switch (choice) {
            case 1:
                matrixAddition();
                break;
            case 2:
                matrixSubtraction();
                break;
            case 3:
                matrixMultiplication();
                break;
            case 4:
                matrixTranspose();
                break;
            case 5:
                elementaryRowOperations();
                break;
            case 6:
                matrixProperties();
                break;
            case 7:
                printf("Thank you for using Matrix Operations System.\n");
                return 0;
            default:
                printf("Invalid menu choice. Please enter 1 to 7.\n");
        }
    }
}
