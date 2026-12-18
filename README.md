# CodeAlpha Matrix Operations System

## Project Overview

This is a menu-driven C application created for CodeAlpha C Programming Internship Task 2. It accepts matrices of configurable dimensions up to 10 x 10 and performs addition, subtraction, multiplication, transpose, elementary row operations, and matrix property checks.

## Objectives

- Work with dynamic matrix dimensions within a defined maximum array size.
- Apply matrix arithmetic and mathematical validation rules.
- Provide clear errors for incompatible dimensions and invalid inputs.
- Demonstrate modular C programming with functions and 2D arrays.

## Features

- Matrix addition for equal dimensions
- Matrix subtraction for equal dimensions
- Matrix multiplication with compatible inner dimensions
- Matrix transpose for rectangular and square matrices
- Row interchange, row scaling, and row replacement
- Square, identity, zero, determinant, and symmetry checks
- Invalid menu, dimension, row number, and numeric input handling

## Technologies Used

- C programming language
- GCC compiler
- C11 standard library

## Concepts Implemented

- 2D arrays
- Functions
- Nested `for` loops
- `switch-case`
- `if-else` validation
- Gaussian elimination for determinant calculation
- Input buffer handling
- Modular project structure

## Function Overview

- `clearInputBuffer()` removes invalid characters left after failed input.
- `readInteger()` and `readFloat()` validate numeric menu and matrix input.
- `readDimensions()` accepts and validates matrix row and column counts.
- `readMatrix()` accepts matrix elements using nested loops.
- `displayMatrix()` prints a matrix in a readable row-and-column format.
- `addMatrices()` adds matrices element by element.
- `subtractMatrices()` subtracts corresponding matrix elements.
- `multiplyMatrices()` checks compatibility and calculates the product matrix.
- `transposeMatrix()` converts rows into columns.
- `elementaryRowOperations()` provides the row interchange, scaling, and replacement menus.
- `isSquareMatrix()`, `isZeroMatrix()`, `isIdentityMatrix()`, and `isSymmetricMatrix()` check matrix properties.
- `calculateDeterminant()` uses Gaussian elimination to calculate a square matrix determinant.
- `matrixProperties()` provides the matrix property submenu.

## Compile and Run

Open PowerShell in the project directory and run:

```powershell
gcc matrix.c -Wall -Wextra -pedantic -std=c11 -o matrix.exe
.\matrix.exe
```

On Linux or macOS:

```bash
gcc matrix.c -Wall -Wextra -pedantic -std=c11 -o matrix
./matrix
```

## Sample: Matrix Addition

```text
--- Matrix Addition ---
Matrix A
Enter number of rows: 2
Enter number of columns: 2
Enter element [1][1]: 1
Enter element [1][2]: 2
Enter element [2][1]: 3
Enter element [2][2]: 4

Matrix B
Enter number of rows: 2
Enter number of columns: 2
Enter element [1][1]: 5
Enter element [1][2]: 6
Enter element [2][1]: 7
Enter element [2][2]: 8

Result matrix:
    6.00    8.00
   10.00   12.00
```

## Sample: Matrix Multiplication

For a `2 x 3` matrix multiplied by a `3 x 2` matrix:

```text
Result matrix (2 x 2):
   58.00   64.00
 139.00 154.00
```

## Sample: Transpose

A `2 x 3` matrix:

```text
1  2  3
4  5  6
```

becomes a `3 x 2` matrix:

```text
1  4
2  5
3  6
```

## Sample: Invalid Multiplication

```text
Multiplication is not possible: columns of A must equal rows of B.
```

## Sample: Division or Scale Warning

The determinant and row operations prevent a zero pivot from being divided by a zero value. Scaling can use any scalar, while invalid row numbers are rejected.

## Project Structure

```text
CodeAlpha_MatrixOperations/
|-- matrix.c
|-- README.md
|-- .gitignore
```

## Testing Checklist

- Addition with equal and unequal dimensions
- Subtraction with equal and unequal dimensions
- Multiplication with compatible and incompatible dimensions
- Transpose for a rectangular matrix
- All three elementary row operations
- Invalid menu choices and dimension values
- Identity, zero, square, symmetric, and determinant properties
- Invalid row numbers in elementary row operations
