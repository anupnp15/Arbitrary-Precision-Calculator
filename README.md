<img src="assets/banner.svg" alt="Arbitrary Precision Calculator in C by ANOOP N P, with a doubly linked list of digits" width="100%">

<p align="center">
<a href="https://github.com/your-username/APC">Source code</a> &bull;
<a href="#how-to-run">Compile and run</a> &bull;
<a href="#inside-the-operations">How it works</a> &bull;
<a href="https://github.com/your-username">Author</a>
</p>

<img src="assets/divider.svg" alt="" width="100%">

## Overview

The Arbitrary Precision Calculator (APC) is a command-line calculator written in C for numbers that exceed the limits of `int`, `long` and `long long`. It stores one digit per node in a doubly linked list, and supports addition, subtraction, multiplication, division, modulus and factorial with positive, negative and decimal operands.

<img src="assets/terminal.svg" alt="Terminal animation: 123 + 456 = 579, 1000 - 456 = 544, 123 x 12 = 1476, 10 / 3 = 3.3333, 10 % 3 = 1, 5 ! = 120, -500 + 200 = -300" width="100%">

<img src="assets/divider.svg" alt="" width="100%">

## Why This Project

<img src="assets/why.svg" alt="The problem: built-in types have fixed limits. Built to practise linked lists and memory. Applies to long operands and to learning." width="100%">


<img src="assets/divider.svg" alt="" width="100%">

## Core Logic

<details>
<summary><b>Simplified code: digit-by-digit addition</b></summary>

_Simplified excerpt:_

```c
while (temp1 != NULL || temp2 != NULL)
{
    sum = carry;

    if (temp1 != NULL)
    {
        sum += temp1->data;
        temp1 = temp1->prev;
    }

    if (temp2 != NULL)
    {
        sum += temp2->data;
        temp2 = temp2->prev;
    }

    digit = sum % 10;
    carry = sum / 10;

    insert_first(headR, tailR, digit);
}
```

After the loop, any remaining carry is inserted at the front of the result.

</details>


<img src="assets/divider.svg" alt="" width="100%">

## Features

<img src="assets/features.svg" alt="Addition, subtraction, multiplication, division, modulus, factorial, signed operands, decimal operands, input validation" width="100%">

<img src="assets/divider.svg" alt="" width="100%">

## Technologies

<img src="assets/technologies.svg" alt="C, GCC, doubly linked list, structures, pointers, dynamic memory allocation, modular programming, command-line arguments" width="100%">

| Technology / concept | Purpose |
|---|---|
| C programming | Implementing arithmetic operations |
| Doubly linked list | Storing large numbers |
| Pointers | Traversing and manipulating nodes |
| Dynamic memory allocation | Allocating memory for every digit |
| Structures | Maintaining digit and node connections |
| Modular programming | Separating arithmetic operations |
| Command-line arguments | Accepting operands and operators |

<img src="assets/divider.svg" alt="" width="100%">

## Rules and Validation

<img src="assets/rules.svg" alt="Operand format, factorial input, division by zero and memory allocation failure rules" width="100%">

<details>
<summary><b>Validation code</b></summary>

`validate_operand()` checks for valid digits, an optional sign, no more than one decimal point, at least one digit and no invalid characters.

Factorial:

_Simplified excerpt:_

```c
if (argv[1][0] == '-' ||
    strchr(argv[1], '.') != NULL)
{
    printf("Error: Factorial accepts only non-negative integers\n");
    return FAILURE;
}
```

Division by zero:

_Simplified excerpt:_

```c
if (divisorHead == NULL ||
   (divisorHead->data == 0 &&
    divisorHead->next == NULL))
{
    printf("Division by zero is not allowed\n");
    goto failure;
}
```

Memory allocation:

_Simplified excerpt:_

```c
node *new = malloc(sizeof(node));

if (new == NULL)
{
    return FAILURE;
}
```

</details>


<img src="assets/divider.svg" alt="" width="100%">

## Project Structure

<img src="assets/tree.svg" alt="APC folder: main.c, apc.h, apc.c, add.c, sub.c, mul.c, div.c, README.md" width="100%">

<img src="assets/divider.svg" alt="" width="100%">

## Architecture and Data Flow

<img src="assets/architecture.svg" alt="Command line to validation, list building, dispatch, arithmetic, printing and memory cleanup; invalid input exits with an error" width="100%">

<img src="assets/divider.svg" alt="" width="100%">

## Inside the Operations

### How a number is stored

<img src="assets/linked_list.svg" alt="Digits of 123.45 in a doubly linked list with decimal_count 2" width="100%">

Arithmetic starts from the least significant digit. A doubly linked list lets the program:

- traverse forward with `next` and backward with `prev`
- reach the least significant digit directly through `tail`
- add result digits at the front with `insert_first()`, so numbers never need reversing

<details>
<summary><b>Node structure and list layout</b></summary>

```c
typedef struct node
{
    int data;
    struct node *prev;
    struct node *next;
} node;
```

The number `12345`:

```text
NULL <- [1] <-> [2] <-> [3] <-> [4] <-> [5] -> NULL
         HEAD                            TAIL
```

</details>

<details>
<summary><b>Converting input into a linked list</b></summary>

Operands arrive as command-line strings, for example `./apc 12345 + 6789`.

_Simplified excerpt:_

```c
void create_list(char *operand, node **head,
                 node **tail, int *decimal_count)
{
    int i = 0;
    int after_decimal = 0;

    *decimal_count = 0;

    // Skip the optional sign
    if (operand[i] == '+' || operand[i] == '-')
        i++;

    while (operand[i] != '\0')
    {
        if (operand[i] == '.')
        {
            after_decimal = 1;
        }
        else
        {
            insert_last(head, tail, operand[i] - '0');

            if (after_decimal)
                (*decimal_count)++;
        }

        i++;
    }
}
```

1. Skip the positive or negative sign.
2. Read each character from the input string.
3. Do not store the decimal point.
4. Convert each character to a digit with `operand[i] - '0'`.
5. Insert each digit at the end of the list.
6. Count the digits after the decimal point.

</details>

### Addition (+)

<img src="assets/addition.svg" alt="123 + 456 added column by column from the right, giving 579" width="100%">

<details>
<summary><b>Steps and signed addition</b></summary>

1. Take the last digit of both operands.
2. Add them with the previous carry.
3. The result digit is `sum % 10`; the carry is `sum / 10`.
4. Insert the digit at the front of the result.
5. Continue until both operands are exhausted, handling different lengths.
6. Insert any remaining carry.

**Same signs:** add normally and keep the common sign.

_Simplified excerpt:_

```c
if (sign1 == sign2)
{
    // Perform normal addition
    result_sign = sign1;
}
```

| Expression | Result |
|---|---|
| `125 + 250` | `375` |
| `-125 + -250` | `-375` |
| `500 + -200` | `300` |
| `-500 + 200` | `-300` |

**Different signs:** magnitudes are compared with `compare_list()`. Equal magnitudes give zero. Otherwise the smaller is subtracted from the larger, and the result takes the sign of the larger. No separate negative-number addition algorithm is needed.

</details>

### Subtraction (-)

<img src="assets/subtraction.svg" alt="502 - 178 with borrowing, giving 324" width="100%">

<details>
<summary><b>Steps, code and borrow table</b></summary>

1. Start from the tail of both operands.
2. Subtract the second digit and the previous borrow from the first digit.
3. If the difference is negative, add 10 and set borrow to 1.
4. Insert the digit at the front.
5. Continue until all digits of the first operand are processed.
6. Remove unnecessary leading zeros.

_Simplified excerpt:_

```c
while (temp1 != NULL)
{
    diff = temp1->data - borrow;

    if (temp2 != NULL)
    {
        diff = diff - temp2->data;
        temp2 = temp2->prev;
    }

    borrow = 0;

    if (diff < 0)
    {
        diff = diff + 10;
        borrow = 1;
    }

    insert_first(headR, tailR, diff);

    temp1 = temp1->prev;
}
```

| Position | Calculation | Result | Borrow |
|---|---|---|---|
| Units | 2 - 8 | 4 | 1 |
| Tens | 0 - 7 - 1 | 2 | 1 |
| Hundreds | 5 - 1 - 1 | 3 | 0 |

The function assumes the first operand's magnitude is greater than or equal to the second's, so magnitudes are compared first whenever the order is not guaranteed.

</details>

### Multiplication (x)

<img src="assets/multiplication.svg" alt="123 x 12 as partial products 246 and 1230, summing to 1476" width="100%">

<details>
<summary><b>Steps and code</b></summary>

1. Traverse the second operand from right to left.
2. Multiply its digit with every digit of the first operand, carrying as needed.
3. Insert any remaining carry.
4. Append zeros according to the digit's position (units 0, tens 1, hundreds 2).
5. Add the partial product to the running result. The first one is stored directly.
6. Release the temporary lists.

_Simplified excerpt:_

```c
for (temp2 = tail2; temp2 != NULL;
     temp2 = temp2->prev)
{
    carry = 0;

    for (temp1 = tail1; temp1 != NULL;
         temp1 = temp1->prev)
    {
        product = (temp2->data * temp1->data)
                  + carry;

        digit = product % 10;
        carry = product / 10;

        insert_first(&headTemp, &tailTemp, digit);
    }

    if (carry != 0)
        insert_first(&headTemp, &tailTemp, carry);

    for (i = 0; i < count; i++)
        insert_last(&headTemp, &tailTemp, 0);

    // Add the partial product to the final result
    addition(*headR, *tailR,
             headTemp, tailTemp,
             1, 1, &headSum, &tailSum);

    count++;
}
```

```text
    123
  x  12
  -----
    246    (123 x 2)
   1230    (123 x 10)
  -----
   1476
```

</details>

### Division (/) and Modulus (%)

<img src="assets/division.svg" alt="10 divided by 3 by repeated subtraction: quotient 3, remainder 1" width="100%">

<details>
<summary><b>Division: steps and code</b></summary>

1. Copy the dividend and divisor, preserving the originals.
2. Check for a zero divisor.
3. Align decimal positions.
4. Subtract the divisor while the dividend is not smaller than it.
5. Count each successful subtraction.
6. Convert the counter into a linked list (the quotient).
7. Keep what is left of the dividend as the remainder.

_Simplified excerpt:_

```c
while (compare_list(dividendHead,
                    divisorHead) != OPERAND2)
{
    if (count == INT_MAX)
        goto failure;

    if (subtraction(dividendTail,
                    divisorTail,
                    &tempHead,
                    &tempTail) == FAILURE)
        goto failure;

    delete_list(&dividendHead, &dividendTail);

    dividendHead = tempHead;
    dividendTail = tempTail;

    tempHead = NULL;
    tempTail = NULL;

    count++;
}
```

A common failure section releases allocated memory.

</details>

<details>
<summary><b>Decimal division</b></summary>

Zeros are appended to scale both operands. `decimal1` is the dividend's decimal places and `decimal2` the divisor's. Four extra zeros produce four decimal places in the quotient, so `10 / 3 = 3.3333`.

_Simplified excerpt:_

```c
append_zeros(&dividendHead, &dividendTail,
             decimal2 + 4);

append_zeros(&divisorHead, &divisorTail,
             decimal1);
```

</details>

<details>
<summary><b>Modulus</b></summary>

Modulus uses the same repeated subtraction but returns the remainder (`10 % 3 = 1`).

_Simplified excerpt:_

```c
*headRem = dividendHead;
*tailRem = dividendTail;

dividendHead = NULL;
dividendTail = NULL;
```

Decimal operands are first aligned to the same scale:

_Simplified excerpt:_

```c
max_decimal = (decimal1 > decimal2)
              ? decimal1 : decimal2;

append_zeros(&dividendHead, &dividendTail,
             max_decimal - decimal1);

append_zeros(&divisorHead, &divisorTail,
             max_decimal - decimal2);
```

</details>

> **Limitation:** repeated subtraction is easy to follow but slow for large quotients. The quotient counter is an `int`, so quotient capacity is limited even though operands are linked lists.

### Factorial (!)

<img src="assets/factorial.svg" alt="5 factorial built up as 1, 2, 6, 24, 120" width="100%">

<details>
<summary><b>Code</b></summary>

The result starts at 1 and is multiplied by every integer from 2 to n (`5! = 120`). Only non-negative integers are accepted.

_Simplified excerpt:_

```c
// Initialize the result with 1
insert_last(headR, tailR, 1);

for (i = 2; i <= n; i++)
{
    sprintf(str, "%d", i);

    create_list(str, &headNum,
                &tailNum, &decimal);

    multiplication(*tailR, tailNum,
                   &headTemp, &tailTemp);

    delete_list(headR, tailR);
    delete_list(&headNum, &tailNum);

    *headR = headTemp;
    *tailR = tailTemp;

    headTemp = NULL;
    tailTemp = NULL;
}
```

</details>

### Decimal numbers

The decimal point is never stored as a node. `123.45` is held as `1 2 3 4 5` with `decimal_count = 2`, and the point is reinserted when printing. `print_decimal_result()` also removes unnecessary trailing zeros (`12.5000` becomes `12.5`).

<details>
<summary><b>Decimal printing logic</b></summary>

_Simplified excerpt:_

```c
int len = list_len(head);
int position = len - decimal_count;

if (position <= 0)
{
    printf("0.");

    for (i = 0; i < -position; i++)
        printf("0");
}

while (head != NULL)
{
    if (position > 0 && i == position)
        printf(".");

    printf("%d", head->data);

    head = head->next;
    i++;
}
```

</details>

### Signed numbers

The sign is kept separately and the list holds only the magnitude: `-123` is sign `-1` with list `1 2 3`. Digit calculations therefore stay independent of the sign. In signed addition, the operand with the larger magnitude decides the result sign. Zero is always shown as positive.

### Utility functions

| Function | Responsibility |
|---|---|
| `insert_first()` | Insert a digit at the beginning |
| `insert_last()` | Insert a digit at the end |
| `delete_list()` | Release all allocated nodes |
| `create_list()` | Convert an input string into a linked list |
| `compare_list()` | Compare two magnitudes |
| `list_len()` | Count the nodes |
| `remove_pre_zeros()` | Remove unnecessary leading zeros |
| `append_zeros()` | Append zeros for positional alignment |
| `align_decimal()` | Append zeros for decimal alignment |
| `print_decimal_result()` | Print a number with its decimal position |
| `validate_operand()` | Validate numeric input |
| `cla_validation()` | Validate command-line arguments |

<details>
<summary><b>Comparing two numbers</b></summary>

Lengths are compared first; equal lengths are compared digit by digit from the left. Subtraction, signed addition and division all rely on this.

_Simplified excerpt:_

```c
if (len1 > len2)
    return OPERAND1;

if (len1 < len2)
    return OPERAND2;

while (head1 != NULL && head2 != NULL)
{
    if (head1->data > head2->data)
        return OPERAND1;

    if (head1->data < head2->data)
        return OPERAND2;

    head1 = head1->next;
    head2 = head2->next;
}

return SAME;
```

</details>

<details>
<summary><b>Memory management</b></summary>

Every digit is a dynamically allocated node.

_Simplified excerpt:_

```c
node *temp = *head;

while (temp != NULL)
{
    node *next = temp->next;

    free(temp);

    temp = next;
}

*head = NULL;
*tail = NULL;
```

- Check that `malloc()` succeeds.
- Delete temporary lists after each operation.
- Release intermediate multiplication results and the operand copies used in division.
- Reset pointers after transferring ownership of a list, so it is never freed twice.
- Clean up through common failure handling.

</details>

<details>
<summary><b>Implementation challenges</b></summary>

| Challenge | Logic used |
|---|---|
| Numbers larger than built-in types | One linked-list node per digit |
| Different operand lengths in addition | Continue while either operand has digits |
| Carry propagation | Keep a carry variable |
| Borrow handling | Add 10 when the difference is negative |
| Negative operands | Keep signs separately and compare magnitudes |
| Different magnitudes | Call `compare_list()` before subtraction |
| Multiplication place values | Append zeros to partial products |
| Combining partial products | Reuse the addition function |
| Decimal representation | Separate decimal counter |
| Decimal division | Scale operands by appending zeros |
| Division and modulus | Repeated subtraction |
| Division by zero | Validate the divisor first |
| Memory leaks | Free temporary and intermediate lists |
| Leading zeros | Remove them before display |
| Allocation failures | Check the return value of `malloc()` |

</details>

<details>
<summary><b>Common mistakes to avoid</b></summary>

1. **Wrong direction:** addition and subtraction must start at the least significant digit (`tail`).
2. **Lost carry:** the carry must feed into the next digit.
3. **Stale borrow:** reset it before checking the current difference.
4. **Unchecked subtraction:** the first operand must be the larger magnitude.
5. **Missing positional zeros:** shift every partial product.
6. **Decimal misalignment:** compare and divide at compatible scales.
7. **Lost pointers:** transfer ownership carefully, free old lists and reset temporaries.
8. **Unfreed nodes:** release every intermediate list.

</details>


<img src="assets/divider.svg" alt="" width="100%">

## How to Run

Compile:

```bash
gcc main.c apc.c add.c sub.c mul.c div.c -o apc
```

Run:

```bash
./apc 123456789123456789 + 987654321987654321
./apc 1000 - 456
./apc 12345 x 6789
./apc 10 / 3
./apc 100 % 7
./apc 10 !
```

### Sample inputs and outputs

| Operation | Input | Expected output |
|---|---|---|
| Addition | `123 + 456` | `579` |
| Subtraction | `1000 - 456` | `544` |
| Multiplication | `123 x 12` | `1476` |
| Division | `10 / 3` | `3.3333` |
| Modulus | `10 % 3` | `1` |
| Factorial | `5 !` | `120` |
| Negative addition | `-500 + 200` | `-300` |

<img src="assets/divider.svg" alt="" width="100%">

## Learning Outcomes

<img src="assets/learning.svg" alt="Learning outcomes: large-number arithmetic, linked lists, memory management, carry and borrow, signs, decimals, reusable functions, memory ownership, validation, debugging" width="100%">

## Future Improvements

- Replace repeated-subtraction division with long division.
- Support a linked-list quotient without the `int` counter limit.
- Improve decimal precision and rounding.
- Add automated tests for arithmetic edge cases.
- Improve error reporting and input handling.

## Author

**ANOOP N P**<br>
Project: Arbitrary Precision Calculator (APC) · Language: C · Core data structure: doubly linked list

<img src="assets/footer.svg" alt="ANOOP N P, Arbitrary Precision Calculator" width="100%">
