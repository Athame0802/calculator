#include <stdio.h>
#include <stdbool.h>
#include <string.h>

typedef struct ForCalculation {
    long long numbers[25];
    char operators[25];
    int numberCount;
    int operatorCount;
} ForCalculation;

enum PastChar {
    NUMBER = 1,
    OPERATOR
};

// 숫자랑 연산자 각각 저장해서
// 같은 인덱스면 서로 짝궁이게 해서
// 서로 계산
// 곱하기 나누기는 먼저 계산하고 합쳐버리기
// 괄호는 한 번 더 해서 숫자에 넣어버리기


ForCalculation SearchExpresion(char expression[50], bool* isSucceed);
long long calculate(ForCalculation required, bool* isSucceed);

ForCalculation PackFC(long long numbers[25], char operators[25], int numberCount, int operatorCount);
bool IsOperator(char c);
void printExpressionError();

bool IsAlreadyNoticed = false;



int main(void) {
    while (1) {
        IsAlreadyNoticed = false;

        char expression[50] = { 0 };

        printf("수식 입력 (50자 이내) > ");
        fgets(expression, sizeof(expression), stdin);

        expression[strcspn(expression, "\n")] = '\0';

        while (strcspn(expression, " ") != strlen(expression)) {
            int space_index = strcspn(expression, " ");

            for (int i = space_index; expression[i] != '\0'; i++) {
                expression[i] = expression[i + 1];
            }
        }

        bool isSucceed = false;
        bool* isSucceedPointer = &isSucceed;

        ForCalculation fc = SearchExpresion(expression, isSucceedPointer);

        if (!isSucceed) {
            printExpressionError();
            continue;
        }

        long long result = calculate(fc, isSucceedPointer);

        if (!isSucceed) {
            // 이미 내부에서 오류 문구 출력함 -> 따로 출력 X
            continue;
        }

        printf("결과 : %lld\n\n", result);
    }

    return 0;
}



ForCalculation SearchExpresion(char expression[50], bool* isSucceed) {
    ForCalculation error;
    *isSucceed = false;

    long long numbers[25];
    char operators[25];

    int numberCount = 0;
    int operatorCount = 0;
    int lastI = -1;
    int past = 0;
    int numberDigit = 0;

    for (int i = 0; expression[i] != '\0'; i++) {
        char c = expression[i];

        if (c >= '0' && c <= '9') { // 숫자
            numberDigit++;

            if (numberDigit > 9) {
                printf("숫자가 너무 크거나 너무 작습니다!\n\n");
                IsAlreadyNoticed = true;
                return error;
            }

            if (past == NUMBER) {
                numbers[numberCount - 1] *= 10;
                numbers[numberCount - 1] += c - '0';

                continue;
            }
            else if (i == 1 && past == OPERATOR) {
                numbers[numberCount++] = (c - '0') * -1;
                operatorCount--;

                past = NUMBER;

                continue;
            }

            numbers[numberCount++] = c - '0';

            past = NUMBER;
        }
        else if (IsOperator(c)) { // 연산자
            numberDigit = 0;

            if (past == OPERATOR || (i == 0 && c != '-')) {
                printExpressionError();
                return error;
            }

            operators[operatorCount++] = c;
            past = OPERATOR;
        }
        else if (c == '(') { // 괄호
            numberDigit = 0;

            char parenExpression[50];
            int lastJ = -1;
            int k = 0;
            int depth = 1; // 이미 첫 괄호는 넘은 거니 1
            for (int j = i + 1; expression[j] != '\0'; j++) {
                if (expression[j] == '(') {
                    depth++;
                }
                
                if (expression[j] == ')') {
                    depth--;
                    if (depth <= 0) {
                        break;
                    }
                }

                parenExpression[k++] = expression[j];
                lastJ = j;
            }

            if (lastJ == -1) {
                printExpressionError();
                return error;
            }

            parenExpression[k] = '\0'; // 이미 ++돼서 그냥 k

            bool isSucceed = false;
            bool* isSucceedPointer = &isSucceed;

            ForCalculation pfc = SearchExpresion(parenExpression, isSucceedPointer);

            if (!isSucceed) {
                printExpressionError();
                return error;
            }

            long long pResult = calculate(pfc, isSucceedPointer);

            if (!isSucceed) {
                // 이미 안에서 오류 문구 출력했음
                return error;
            }

            numbers[numberCount++] = pResult;
            past = NUMBER;

            i = lastJ + 1;
        }
        else {
            printExpressionError();
            return error;
        }

        lastI = i;
    }

    if (past == OPERATOR) {
        printExpressionError();
        return error;
    }

    if (lastI < 0) {
        printf("잘못된 입력입니다.\n\n");
        return error;
    }

    if (numberCount != operatorCount + 1) { // 2(1+3) 같은 거 방지
        printExpressionError();
        return error;
    }

    ForCalculation fc = PackFC(numbers, operators, numberCount, operatorCount);
    *isSucceed = true;
    return fc;
}

long long calculate(ForCalculation required, bool* isSucceed) {
    *isSucceed = true;
    
    for (int i = 0; i < required.operatorCount; i++) {
        if (required.operators[i] == '*' || required.operators[i] == '/') {
            long long mdResult;

            if (required.operators[i] == '*') {
                mdResult = required.numbers[i] * required.numbers[i + 1];
            } else {
                if (required.numbers[i + 1] == 0) {
                    printf("0으로 나눌 수 없습니다.\n\n");
                    *isSucceed = false;
                    return 0;
                }
                mdResult = required.numbers[i] / required.numbers[i + 1];
            }
            
            required.numbers[i] = mdResult; // 저장

            for (int j = i + 1; j < required.numberCount - 1; j++) { // 앞으로 한 칸 씩 땡기기
                required.numbers[j] = required.numbers[j + 1];
            }

            for (int j = i; j < required.operatorCount - 1; j++) {
                required.operators[j] = required.operators[j + 1];
            }

            required.numberCount--;
            required.operatorCount--;

            i--;
        }
    } // 곱셈 나눗셈 끝

    long long result = required.numbers[0];

    for (int i = 0; i < required.operatorCount; i++) {
        if (required.operators[i] == '+') {
            result += required.numbers[i + 1];
        } else if (required.operators[i] == '-') {
            result -= required.numbers[i + 1];
        }
    }

    return result;
}

ForCalculation PackFC(long long numbers[25], char operators[25], int numberCount, int operatorCount) {
    ForCalculation fc;

    for (int i = 0; i < 25; i++) {
        fc.numbers[i] = numbers[i];
        fc.operators[i] = operators[i];
    }

    fc.numberCount = numberCount;
    fc.operatorCount = operatorCount;

    return fc;
}

bool IsOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

void printExpressionError() {
    if (!IsAlreadyNoticed) {
        IsAlreadyNoticed = true;
        printf("잘못된 수식입니다.\n\n");
    }
}